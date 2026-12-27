package org.pragmatica.pspec.reading;

import org.junit.jupiter.api.Test;
import org.pragmatica.lang.Cause;
import org.pragmatica.lang.Option;
import org.pragmatica.lang.Result;
import org.pragmatica.pspec.model.Spec;
import org.pragmatica.pspec.refusal.Fault;
import org.pragmatica.pspec.refusal.Refused;
import org.pragmatica.pspec.tree.Tree;

import java.io.IOException;
import java.nio.file.Files;
import java.nio.file.Path;
import java.util.Map;

import static org.assertj.core.api.Assertions.assertThat;

/// What the steps of a `For each` may use up, and what is undone then. Every case is a change of `book-group.ps.md`, which
/// holds a seat for each passenger, takes the payment, and confirms each hold.
class RepetitionTest {
    private static final Language LANGUAGE = Language.language().unwrap();
    private static final Path CORPUS = Path.of("..", "language", "corpus");
    private static final String GROUP = file("book-group.ps.md").unwrap();

    /// All seats are held by one call.
    private static final String HELD_AT_ONCE = GROUP.replace("- takes: FlightId, Passenger\n- gives: SeatHold\n", "- takes: FlightId, Passengers\n- gives: SeatHolds\n")
                                                    .replace("- takes: SeatHold\n- can fail with: none\n", "- takes: SeatHolds\n- can fail with: none\n")
                                                    .replace("### For each Passenger of Passengers, collected as SeatHolds\n\n#### holdSeat\n", "### holdSeats\n");

    /// The same steps as `confirmSeat`, in a specification of their own.
    private static final String CONFIRM_ALL = """
        ---
        ps: 1.0-pre.1
        kind: use case
        state: final
        origin: authored
        ---
        # Confirm all
        ## Input
        - fact: SeatHolds
        ## Output
        - fact: Seats
        - all: Seats
        ## Failures
        - SeatNotConfirmed
        ## Steps
        ### For each SeatHold of SeatHolds, collected as Seats
        #### confirmSeat
        - does: Airline.confirm
        ## Undo
        - inverse: cannot be undone
        ## Facts
        - SeatHolds: list of SeatHold
        - SeatHold: reference, what it is
        - Seats: list of Seat
        - Seat: record of number SeatNumber
        - SeatNumber: value text
        ## Contract
        - reconciliation: Log.record
        ### Adapter Airline
        #### confirm
        - takes: SeatHold
        - gives: Seat
        - can fail with: SeatNotConfirmed
        - effect: changes something
        - inverse: cancel
        - replaces: SeatHold
        #### cancel
        - takes: Seat
        - can fail with: none
        - effect: changes which seats are sold
        ### Adapter Log
        #### record
        - takes: Unfinished
        - can fail with: none
        - effect: changes something
        """;

    /// Every hold comes back when its seat is cancelled.
    private static final String CONFIRM_ALL_RESTORING = CONFIRM_ALL.replace("- takes: Seat\n- can fail with: none\n- effect: changes which seats are sold\n", "- takes: Seat\n- can fail with: none\n- effect: changes which seats are sold\n- restores: SeatHold\n");

    /// Confirms one seat and prints its tag. The hold comes back when the confirmation is cancelled, which may fail.
    private static final String CONFIRM_ONE = CONFIRM_ALL.replace("# Confirm all", "# Confirm one")
                                                         .replace("- fact: SeatHolds\n", "- fact: SeatHold\n")
                                                         .replace("- fact: Seats\n- all: Seats\n", "- fact: Seat\n")
                                                         .replace("- SeatHolds: list of SeatHold\n", "")
                                                         .replace("- Seats: list of Seat\n", "- Tag: reference, what it is\n")
                                                         .replace("- takes: Seat\n- can fail with: none\n- effect: changes which seats are sold\n",
                                                                  "- takes: Seat\n- can fail with: NotCancelled\n- effect: changes something\n- restores: SeatHold\n#### print\n- takes: Seat\n- gives: Tag\n- can fail with: SeatNotConfirmed\n- effect: none\n")
                                                         .replace("### For each SeatHold of SeatHolds, collected as Seats\n#### confirmSeat\n- does: Airline.confirm\n",
                                                                  "### confirmSeat\n- does: Airline.confirm\n### printTag\n- does: Airline.print\n");

    private static String confirmingAll(String text) {
        return text.replace("### For each SeatHold of SeatHolds, collected as Seats\n\n#### confirmSeat\n- does: Airline.confirm\n", "### confirmSeats\n- does: confirm-all\n");
    }

    @Test
    void read_refuses_whenEachItemUsesUpWhatAllShare() {
        assertThat(check(GROUP.replace("#### confirm\n- takes: SeatHold\n", "#### confirm\n- takes: SeatHold, Payment\n").replace("- replaces: SeatHold\n", "- replaces: Payment\n"))).isEqualTo("PS119 step confirmSeat replaces Payment, which all items share; only the item itself, or what was given for it, can be used up inside `For each`");
    }

    @Test
    void read_refuses_whenTheItemsWereGivenByOneChange() {
        assertThat(check(HELD_AT_ONCE)).startsWith("PS120 step confirmSeat uses up the items of SeatHolds one after another");
    }

    @Test
    void tree_undoesTheOneChange_whenEachItemIsPutBackFirst() {
        var restoring = HELD_AT_ONCE.replace("- takes: Seat\n- can fail with: none\n- effect: changes which seats are sold\n", "- takes: Seat\n- can fail with: none\n- effect: changes which seats are sold\n- restores: SeatHold\n");

        assertThat(check(restoring)).isEmpty();
        assertThat(tree(restoring)).contains("undo in this order: for each seat hold from the last (confirm seat if done), take payment (may fail: RefundRejected), hold seats");
    }

    /// What is done for one item cannot be undone, so once it is done, everything is left to a person.
    @Test
    void read_allows_whenTheStepThatUsesUpTheItemCannotBeUndone() {
        var forGood = HELD_AT_ONCE.replace("- inverse: cancel\n", "- inverse: cannot be undone\n").replace("#### cancel\n- takes: Seat\n- can fail with: none\n- effect: changes which seats are sold\n", "");

        assertThat(check(forGood)).isEmpty();
        assertThat(tree(forGood)).contains("when it fails, if confirm seat is already done, nothing is undone; otherwise undo in this order: take payment (may fail: RefundRejected), hold seats");
    }

    /// Printing takes the seat, so the first passenger's hold cannot come back when printing fails for the second one, and the
    /// holds can only be released together.
    private static final String PRINTED = HELD_AT_ONCE.replace("- takes: Seat\n- can fail with: none\n- effect: changes which seats are sold\n",
                                                               "- takes: Seat\n- can fail with: none\n- effect: changes which seats are sold\n- restores: SeatHold\n#### print\n- takes: Seat\n- gives: Tag\n- can fail with: SeatNotConfirmed\n- effect: changes something\n- inverse: tear\n- replaces: Seat\n#### tear\n- takes: Tag\n- can fail with: none\n- effect: changes something\n")
                                                      .replace("- TicketsSent: reference, the tickets are on their way to the group\n", "- TicketsSent: reference, the tickets are on their way to the group\n- Tag: reference, what it is\n")
                                                      .replace("- does: Airline.confirm\n- needs: Payment\n", "- does: Airline.confirm\n- needs: Payment\n\n#### printTag\n- does: Airline.print\n");

    @Test
    void read_refuses_whenALaterStepTakesAwayWhatWouldBringTheItemBack() {
        assertThat(check(PRINTED)).isEqualTo("PS120 step confirmSeat uses up the items of SeatHolds one after another, and the change that gave them can only be undone as a whole; "
                                             + "but step printTag uses up what it gives in turn, and then the item cannot come back; let the inverse of that restore it");
        assertThat(check(PRINTED.replace("- takes: Tag\n- can fail with: none\n- effect: changes something\n", "- takes: Tag\n- can fail with: none\n- effect: changes something\n- restores: Seat\n"))).isEmpty();
    }

    @Test
    void read_refuses_whenItemsBecameThoseOfAnotherListOnTheWay() {
        var merged = GROUP.replace("- TicketsSent: reference, the tickets are on their way to the group\n", "- TicketsSent: reference, the tickets are on their way to the group\n- Places: list of Place\n- Place: reference, what it is\n")
                          .replace("#### confirm\n- takes: SeatHold\n", "#### merge\n- takes: SeatHolds\n- gives: Places\n- can fail with: FlightFull\n- effect: changes something\n- inverse: split\n- replaces: SeatHolds\n#### split\n- takes: Places\n- can fail with: none\n- effect: changes something\n- restores: SeatHolds\n#### confirm\n- takes: Place\n")
                          .replace("- inverse: cancel\n- replaces: SeatHold\n", "- inverse: cancel\n- replaces: Place\n")
                          .replace("- takes: Seat\n- can fail with: none\n- effect: changes which seats are sold\n", "- takes: Seat\n- can fail with: none\n- effect: changes which seats are sold\n- restores: Place\n")
                          .replace("### For each SeatHold of SeatHolds", "### mergeHolds\n- does: Airline.merge\n\n### For each Place of Places");

        assertThat(check(merged)).startsWith("PS120 step mergeHolds uses up what a `For each` gave, and step confirmSeat uses up the items of what it gives one after another");
    }

    @Test
    void read_refuses_whenARuleMayHaveLeftOutSomeItems() {
        var chosen = GROUP.replace("- Seats: list of Seat\n", "- Seats: list of Seat\n- GoodHolds: list of SeatHold\n")
                          .replace("## Contract\n", "## Rules\n\n### Choice\n- kind: formulas\n- from: nobody\n- GoodHolds: `SeatHolds`, exact\n\n## Contract\n")
                          .replace("### For each SeatHold of SeatHolds", "### choose\n- does: Choice\n\n### For each SeatHold of GoodHolds");

        assertThat(check(chosen)).contains("PS120 step confirmSeat uses up GoodHolds, which a rule works out from what a change gave");

        var restoring = chosen.replace("- takes: Seat\n- can fail with: none\n- effect: changes which seats are sold\n", "- takes: Seat\n- can fail with: none\n- effect: changes which seats are sold\n- restores: SeatHold\n");

        assertThat(check(restoring)).isEmpty();
        assertThat(check(restoring.replace("- takes: Seat\n- can fail with: none\n", "- takes: Seat\n- can fail with: SeatKept\n"))).contains("PS120 step confirmSeat uses up GoodHolds");
    }

    @Test
    void read_refuses_whenATransactionIsBothInsideAndOutside() {
        var split = GROUP.replace("- inverse: release\n", "").replace("- inverse: cannot be undone\n", "")
                         .replace("### Adapter Mail\n", "### Transaction Everything\n- of: Airline.hold, Mail.sendTickets\n- inverse: Airline.release\n\n### Adapter Mail\n");

        assertThat(check(split)).contains("PS121 step sendTickets belongs to the transaction Everything, whose other calls are not in the same `For each`");
    }

    @Test
    void tree_undoesAcrossBoth_whenAnotherSpecificationHasTheRepetition() {
        assertThat(check(confirmingAll(GROUP))).isEmpty();
        assertThat(tree(confirmingAll(GROUP))).contains("""
            when it fails, undo in this order: for each seat hold from the last (confirm seat if done), take payment (may fail: RefundRejected),
            for each passenger from the last (hold seat unless confirm seat is done)""".replace("\n", " "));
    }

    @Test
    void read_refuses_whenAnotherSpecificationUsesUpTheItemsOfOneChange() {
        assertThat(check(confirmingAll(HELD_AT_ONCE))).contains("PS120 step confirmSeats uses up the items of SeatHolds one after another");
    }

    /// Each group holds its seats at once, and confirms them one by one in a specification of its own.
    private static final String GROUPS = """
        ---
        ps: 1.0-pre.1
        kind: use case
        state: final
        origin: authored
        ---
        # Book groups
        ## Input
        - fact: Groups
        ## Output
        - fact: Trips
        ## Failures
        - FlightFull
        - SeatNotConfirmed
        - NotPrinted
        ## Steps
        ### For each Group of Groups, collected as Trips
        #### holdSeats
        - does: Airline.holdAll
        #### confirmSeats
        - does: confirm-all
        #### printTrip
        - does: Airline.print
        ## Facts
        - Groups: list of Group
        - Group: value text
        - SeatHolds: list of SeatHold
        - SeatHold: reference, what it is
        - Seats: list of Seat
        - Seat: record of number SeatNumber
        - SeatNumber: value text
        - Trips: list of Trip
        - Trip: reference, what it is
        ## Contract
        ### Adapter Airline
        #### holdAll
        - takes: Group
        - gives: SeatHolds
        - can fail with: FlightFull
        - effect: changes something
        - inverse: releaseAll
        #### releaseAll
        - takes: SeatHolds
        - can fail with: none
        - effect: changes something
        #### print
        - takes: Seats
        - gives: Trip
        - can fail with: NotPrinted
        - effect: none
        """;

    @Test
    void read_refuses_whenEachItemHasAListWhoseItemsDoNotComeBack() {
        assertThat(check(GROUPS)).contains("PS120 step confirmSeats uses up the items of SeatHolds one after another");
        assertThat(check(GROUPS.replace("confirm-all", "confirm-all-restoring"))).isEmpty();
    }

    /// Of the group whose seat fails, the seats confirmed so far are cancelled one by one. Confirming all cannot be undone once it is
    /// done, so for any other group that has come so far everything is left to a person.
    @Test
    void tree_undoesItemsOfItems() {
        assertThat(tree(GROUPS.replace("confirm-all", "confirm-all-restoring")))
            .contains("if confirm seats is already done, nothing is undone; otherwise undo for each group from the last (for each seat hold from the last (confirm seat of this group if done), hold seats if done)");
    }

    /// Without passengers no hold is used up, and then it does not matter that a seat cannot be given back.
    @Test
    void tree_saysThatItemsWereUsedUp_becauseAListMayBeEmpty() {
        var seated = HELD_AT_ONCE.replace("- takes: Seat\n- can fail with: none\n- effect: changes which seats are sold\n",
                                          "- takes: Seat\n- can fail with: none\n- effect: changes which seats are sold\n- restores: SeatHold\n#### seat\n- takes: Seats\n- gives: Plan\n- can fail with: SeatNotConfirmed\n- effect: changes something\n- replaces: Seats\n- inverse: unseat\n"
                                          + "#### unseat\n- takes: Plan\n- can fail with: PlanKept\n- effect: changes something\n- restores: Seats\n")
                                 .replace("- TicketsSent: reference, the tickets are on their way to the group\n", "- TicketsSent: reference, the tickets are on their way to the group\n- Plan: reference, what it is\n")
                                 .replace("### sendTickets\n- does", "### seatAll\n- does: Airline.seat\n\n### sendTickets\n- does")
                                 .replace("- takes: TravellerId, Seats\n", "- takes: TravellerId, Plan\n");

        assertThat(check(seated)).isEmpty();
        assertThat(tree(seated)).contains("hold seats (not when confirm seat is done and undoing seat all fails)");
    }

    @Test
    void read_saysHowToWriteIt_whenAnInvariantUsesAnItemOutsideItsForEach() {
        var wrong = (GROUP + "\n## Invariants\n\n### Held\n- must hold: SeatHold is present\n- else: fails with SeatNotConfirmed\n")
                         .replace("- needs: SeatHolds\n", "- needs: SeatHolds, Held\n");

        assertThat(check(wrong)).contains(" uses SeatHold for Held, which nothing gives: no input, trigger, named value or step; there is a list of them, so write `SeatHolds.<field>`");
    }

    @Test
    void read_saysWhatStandsAfterWhere() {
        var wrong = GROUP + "\n## Invariants\n\n### Held\n- must hold: `count of (SeatHolds where row is first) = 1`\n";

        assertThat(check(wrong)).contains("PS001").contains("After `where` stands only `<field> is over <value>`");
    }

    /// Checks a tag, which can fail.
    private static final String CHECK_TAG = """
        ---
        ps: 1.0-pre.1
        kind: use case
        state: final
        origin: authored
        ---
        # Check tag
        ## Input
        - fact: Tag
        ## Output
        - fact: Checked
        ## Failures
        - TagUnreadable
        ## Steps
        ### check
        - does: Desk.check
        ## Facts
        - Tag: reference, what it is
        - Checked: reference, what it is
        ## Contract
        ### Adapter Desk
        #### check
        - takes: Tag
        - gives: Checked
        - can fail with: TagUnreadable
        - effect: none
        """;

    /// When the tag of one passenger cannot be read, the hold and the seat were certainly used up for that one, and each of the two
    /// follows from the other. One of them must still be said, because it is not certain for the others.
    @Test
    void tree_saysOneOfTwo_whenEachFollowsFromTheOther() {
        var tagged = GROUP.replace("- takes: Seat\n- can fail with: none\n- effect: changes which seats are sold\n",
                                   "- takes: Seat\n- can fail with: none\n- effect: changes which seats are sold\n- restores: SeatHold\n#### print\n- takes: Seat\n- gives: Tag\n- can fail with: SeatNotConfirmed\n- effect: changes something\n- inverse: tear\n- replaces: Seat\n#### tear\n- takes: Tag\n- can fail with: none\n- effect: changes something\n")
                          .replace("- TicketsSent: reference, the tickets are on their way to the group\n", "- TicketsSent: reference, the tickets are on their way to the group\n- Tag: reference, what it is\n- Checked: reference, what it is\n")
                          .replace("- TicketsNotSent\n", "- TicketsNotSent\n- TagUnreadable\n")
                          .replace("- does: Airline.confirm\n- needs: Payment\n", "- does: Airline.confirm\n- needs: Payment\n\n#### printTag\n- does: Airline.print\n\n#### checkTag\n- does: check-tag\n");

        assertThat(check(tagged)).isEmpty();
        assertThat(tree(tagged)).doesNotContain("unless are").contains("✗ TagUnreadable").containsPattern("TagUnreadable when it fails, undo in this order: [^✗]*hold seat unless print tag is done");
    }

    @Test
    void read_refuses_whenTwoForEachUseUpTheSameItems() {
        var twice = GROUP.replace("- Seats: list of Seat\n", "- Seats: list of Seat\n- Labels: list of Label\n- Label: reference, what it is\n")
                         .replace("#### cancel\n", "#### label\n- takes: SeatHold\n- gives: Label\n- can fail with: SeatNotConfirmed\n- effect: changes something\n- inverse: peel\n#### peel\n- takes: Label\n- can fail with: none\n- effect: changes something\n#### cancel\n")
                         .replace("### sendTickets\n- does", "### For each SeatHold of SeatHolds, collected as Labels\n#### labelHold\n- does: Airline.label\n\n### sendTickets\n- does");

        assertThat(check(twice)).isEmpty();
        assertThat(check(twice.replace("- inverse: peel\n", "- inverse: peel\n- replaces: SeatHold\n"))).contains("PS128").contains("uses up SeatHolds, and so does step");
    }

    @Test
    void read_refuses_whenStepsForTheSameItemsHaveOneName() throws IOException {
        var text = Files.readString(CORPUS.resolve("invite-guests.ps.md"));

        assertThat(check(text.replace("#### printBadge", "#### reserveRoom"))).contains("PS206 there is already a step named reserveRoom");
        assertThat(check(text.replace("collected as Badges", "collected as Rooms"))).contains("PS206 there is already a step named for each Guest collected as Rooms");
    }

    @Test
    void read_refusesACollectedList_thatNothingFills() throws IOException {
        var text = Files.readString(CORPUS.resolve("invite-guests.ps.md"));

        assertThat(check(text.replace("- Badges: list of Badge\n", ""))).contains("PS114 Badges is collected here and declared nowhere");
        assertThat(check(text.replace("- Badges: list of Badge\n", "- Badges: value text\n"))).contains("PS144 Badges is collected here, so it is a list; it is declared as `value text`");
        assertThat(check(text.replace("- Badges: list of Badge\n", "- Badges: list of Guest\n"))).contains("PS144 Badges is a list of Guest, and no step here gives one");
    }

    @Test
    void read_takesOnesThatCollectNothing() throws IOException {
        var text = Files.readString(CORPUS.resolve("invite-guests.ps.md")).replaceAll(", collected as \\w+", "").replace("- rooms: Rooms\n", "").replace("- needs: Rooms\n", "").replace("- fact: Badges\n", "- fact: Guests\n");

        assertThat(check(text)).isEmpty();
        assertThat(check(text.replace("- inverse: shred\n", "- inverse: cannot be undone\n"))).contains("PS137 step printBadge cannot be undone, and may be done before it is known whether step reserveRoom fails; collect what is given for each item there (`, collected as <Name>`), and let this one wait with `- needs: <Name>`");
    }

    @Test
    void read_refuses_whenAStepGivesWhatItUsesUp() {
        assertThat(check(GROUP.replace("- takes: TravellerId, Seats\n- gives: TicketsSent\n", "- takes: TravellerId, SeatHolds\n- gives: SeatHolds\n- replaces: SeatHolds\n"))).contains("PS207 step sendTickets uses SeatHolds, which it gives itself");
        assertThat(check(GROUP.replace("collected as SeatHolds", "collected as Passengers"))).contains("PS207 this `For each` goes over Passengers, which it collects itself");
    }

    /// The seats are held at once only for a flight that is not confirmed here.
    @Test
    void read_accepts_whenTheOneChangeAndTheItemsNeverMeet() {
        var given = GROUP.replace("- FlightId: value text\n", "- FlightId: value text\n- Time: choice of now, later\n")
                         .replace("## Input\n", "## Input\n- fact: Time\n")
                         .replace("#### release\n", "#### holdAll\n- takes: FlightId, Passengers\n- gives: SeatHolds\n- can fail with: FlightFull\n- effect: changes something\n- inverse: releaseAll\n#### releaseAll\n- takes: SeatHolds\n- can fail with: none\n- effect: changes something\n"
                                                     + "#### find\n- takes: FlightId, Passengers\n- gives: SeatHolds\n- can fail with: FlightFull\n- effect: none\n#### release\n")
                         .replace("### For each Passenger of Passengers, collected as SeatHolds\n\n#### holdSeat\n- does: Airline.hold\n",
                                  "### holdAll\n- does: Airline.holdAll\n- runs when: Time is later\n### findHolds\n- does: Airline.find\n- runs when: Time is now\n");
        var confirmed = confirmingAll(given.replace("- needs: Payment\n", "")).replace("- does: confirm-all\n", "- does: confirm-all\n- runs when: Time is now\n");

        assertThat(check(confirmed)).doesNotContain("PS120").contains("PS133");
    }

    @Test
    void read_refuses_whenAStepUsesUpTheListWhoseItemsAreUsedUp() {
        var again = GROUP.replace("- takes: TravellerId, Seats\n", "- takes: TravellerId, Seats, SeatHolds\n- replaces: SeatHolds\n");
        var message = "PS128 step sendTickets uses up SeatHolds, and so does step %s; both can run, and there is only one";

        assertThat(check(again)).isEqualTo(message.formatted("for each SeatHold"));
        assertThat(check(confirmingAll(again))).isEqualTo(message.formatted("confirmSeats"));
    }

    /// Confirming and the meal are one transaction for each seat. It uses up the hold, and nothing gives that back.
    @Test
    void tree_namesTheTransactionOnce_whenEachItemHasOne() {
        var meals = GROUP.replace("- inverse: cancel\n- replaces: SeatHold\n#### cancel\n- takes: Seat\n",
                                  "- replaces: SeatHold\n#### addMeal\n- takes: SeatHold\n- gives: Meal\n- can fail with: SeatNotConfirmed\n- effect: changes something\n"
                                  + "#### printTag\n- takes: Seat, Meal\n- gives: Tag\n- can fail with: SeatNotConfirmed\n- effect: none\n#### cancel\n- takes: Seat, Meal\n")
                         .replace("### Adapter Mail\n", "### Transaction SeatWithMeal\n- of: Airline.confirm, Airline.addMeal\n- inverse: Airline.cancel\n### Adapter Mail\n")
                         .replace("- does: Airline.confirm\n- needs: Payment\n",
                                  "- does: Airline.confirm\n- needs: Payment\n#### orderMeal\n- does: Airline.addMeal\n#### printTag\n- does: Airline.printTag\n")
                         .replace("- SeatHold: reference, the seat, kept for this customer\n", "- SeatHold: reference, the seat, kept for this customer\n- Meal: reference, what it is\n- Tag: reference, what it is\n");

        assertThat(check(meals)).isEmpty();
        assertThat(tree(meals)).contains("hold seat unless seat with meal is done").doesNotContain("@", "or seat with meal");
    }

    /// For the passenger whose tag fails, the confirmation stands there by itself, and it may be what keeps the hold from being undone.
    @Test
    void tree_saysWhatHoldsOnlyForTheItemThatFails() {
        var each = GROUP.replace("### For each SeatHold of SeatHolds, collected as Seats\n\n#### confirmSeat\n- does: Airline.confirm\n- needs: Payment\n", "")
                        .replace("collected as SeatHolds\n\n#### holdSeat\n- does: Airline.hold\n",
                                 "collected as Seats\n\n#### holdSeat\n- does: Airline.hold\n#### confirmSeat\n- does: confirm-one\n")
                        .replace("- needs: SeatHolds\n", "- needs: Seats\n");

        assertThat(check(each)).isEmpty();
        assertThat(tree(each)).contains("confirm seat of this passenger (may fail: NotCancelled), hold seat if done (not when undoing confirm seat of this passenger fails)");
    }

    @Test
    void read_saysHowToWriteIt_whenOneForEachStandsInAnother() {
        assertThat(check(GROUP.replace("#### holdSeat\n", "#### For each SeatHold of SeatHolds, collected as Seats\n#### holdSeat\n")))
            .contains("PS004 a `For each` starts with `### For each` and cannot stand inside another one; put the inner one into a specification of its own");
    }

    /// The fallback runs only where `confirmSeat` was to run, so it never runs together with `sendTickets` either.
    @Test
    void read_accepts_whenTheStepForEachItemNeverRunsWithTheOther() {
        var choice = GROUP.replace("- FlightId: value text\n", "- FlightId: value text\n- Time: choice of now, later\n")
                          .replace("## Input\n", "## Input\n- fact: Time\n")
                          .replace("- takes: TravellerId, Seats\n", "- takes: TravellerId, SeatHolds\n- replaces: SeatHolds\n")
                          .replace("- does: Mail.sendTickets\n", "- does: Mail.sendTickets\n- runs when: Time is later\n");
        var never = choice.replace("- does: Airline.confirm\n",
                                   "- does: Airline.confirm\n- runs when: Time is now\n- if it fails: try confirmAgain\n#### confirmAgain\n- does: Airline.confirm\n- runs when: as fallback\n");

        assertThat(check(choice)).contains("PS128 step sendTickets uses up SeatHolds");
        assertThat(check(never)).doesNotContain("PS128").doesNotContain("PS0");
        assertThat(check(never.replace("Time is now", "Time is later"))).contains("PS128 step sendTickets uses up SeatHolds");
    }

    @Test
    void tree_saysWhichItemIsMeant_whenAStepForItRunsAnotherSpecification() {
        var each = GROUP.replace("### For each Passenger of Passengers, collected as SeatHolds\n\n#### holdSeat\n- does: Airline.hold\n\n### takePayment\n- does: take-payment\n- needs: SeatHolds\n",
                                 "### For each Passenger of Passengers, collected as SeatHolds\n\n#### holdSeat\n- does: Airline.hold\n\n#### takePayment\n- does: take-payment\n- needs: SeatHold\n")
                        .replace("- needs: Payment\n", "").replace("- receipt: Payment.receipt\n", "");

        assertThat(check(each)).isEmpty();
        assertThat(tree(each)).contains("undo for each passenger from the last (hold funds of this passenger, take payment if done (may fail: RefundRejected), hold seat if done)");
    }

    @Test
    void tree_undoesNothing_onceAnyItemHasAChangeThatCannotBeUndone() {
        assertThat(tree(GROUP.replace("- inverse: cancel\n", "- inverse: cannot be undone\n"))).contains("if confirm seat is already done, nothing is undone; otherwise undo in this order: take payment");
    }

    @Test
    void read_refuses_whenAStepWaitsForTheListItIsPartOf() {
        assertThat(check(GROUP.replace("### sendTickets\n- does", "#### sendTickets\n- does"))).contains("PS207 step sendTickets uses Seats, which is complete only after the last item");
    }

    private static Option<String> file(String name) {
        return Result.lift(() -> Files.readString(CORPUS.resolve(name))).option();
    }

    private static Option<String> sibling(String name) {
        return Option.option(Map.of("check-tag.ps.md", CHECK_TAG, "confirm-all.ps.md", CONFIRM_ALL, "confirm-all-restoring.ps.md", CONFIRM_ALL_RESTORING, "confirm-one.ps.md", CONFIRM_ONE).get(name)).orElse(() -> file(name));
    }

    /// Without the name of the file and the line. Each case is read as a draft, which may also do too early what cannot be
    /// undone (PS137): what is undone then must be right too.
    private static String check(String text) {
        return read(text).fold(Cause::message, spec -> Refused.refused(spec.questions().stream().filter(question -> question.fault() != Fault.TOO_EARLY).toList()).message())
                         .replaceAll("(?m)^group.ps.md:\\d+: ", "");
    }

    private static Result<Spec> read(String text) {
        return LANGUAGE.read("group.ps.md", text.replace("state: final", "state: draft"), RepetitionTest::sibling);
    }

    /// Without the lines that draw it.
    private static String tree(String text) {
        return read(text).flatMap(Tree::tree).fold(Cause::message, tree -> tree).replaceAll("[│├└─\\s]+", " ");
    }
}

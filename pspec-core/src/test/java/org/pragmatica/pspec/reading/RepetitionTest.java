package org.pragmatica.pspec.reading;

import org.junit.jupiter.api.Test;
import org.pragmatica.lang.Cause;
import org.pragmatica.lang.Option;
import org.pragmatica.lang.Result;
import org.pragmatica.pspec.tree.Tree;

import java.nio.file.Files;
import java.nio.file.Path;
import java.util.Map;

import static org.assertj.core.api.Assertions.assertThat;

/// What the steps of a `For each` may use up, and what is undone then. Every case is a change of `book-group.md`, which
/// holds a seat for each passenger, takes the payment, and confirms each hold.
class RepetitionTest {
    private static final Language LANGUAGE = Language.language().unwrap();
    private static final Path CORPUS = Path.of("..", "language", "corpus");
    private static final String GROUP = file("book-group.md").unwrap();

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

        ## Facts
        - SeatHolds: list of SeatHold
        - SeatHold: handle
        - Seats: list of Seat
        - Seat: record of number SeatNumber
        - SeatNumber: value text

        ## Contract
        ### Adapter Airline
        #### confirm
        - takes: SeatHold
        - gives: Seat
        - can fail with: SeatNotConfirmed
        - effect: changes
        - inverse: cancel
        - replaces: SeatHold
        #### cancel
        - takes: Seat
        - can fail with: none
        - effect: changes

        ## Steps
        ### For each SeatHold of SeatHolds, collected as Seats
        #### confirmSeat
        - does: Airline.confirm

        ## Undo
        - inverse: cannot be undone
        """;

    /// Confirms one seat and prints its tag. The hold comes back when the confirmation is cancelled, which may fail.
    private static final String CONFIRM_ONE = CONFIRM_ALL.replace("# Confirm all", "# Confirm one")
                                                         .replace("- fact: SeatHolds\n", "- fact: SeatHold\n")
                                                         .replace("- fact: Seats\n- all: Seats\n", "- fact: Seat\n")
                                                         .replace("- SeatHolds: list of SeatHold\n", "")
                                                         .replace("- Seats: list of Seat\n", "- Tag: handle\n")
                                                         .replace("- takes: Seat\n- can fail with: none\n- effect: changes\n",
                                                                  "- takes: Seat\n- can fail with: NotCancelled\n- effect: changes\n- restores: SeatHold\n#### print\n- takes: Seat\n- gives: Tag\n- can fail with: SeatNotConfirmed\n- effect: none\n")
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
        var restoring = HELD_AT_ONCE.replace("- takes: Seat\n- can fail with: none\n- effect: changes\n", "- takes: Seat\n- can fail with: none\n- effect: changes\n- restores: SeatHold\n");

        assertThat(check(restoring)).isEmpty();
        assertThat(tree(restoring)).contains("undo in this order: for each seat hold from the last (confirm seat if done), take payment (may fail: RefundRejected), hold seats");
    }

    @Test
    void read_refuses_whenARuleMayHaveLeftOutSomeItems() {
        var chosen = GROUP.replace("- Seats: list of Seat\n", "- Seats: list of Seat\n- GoodHolds: list of SeatHold\n")
                          .replace("## Contract\n", "## Rules\n\n### Choice\n- kind: formulas\n- from: nobody\n- GoodHolds: `SeatHolds`, exact\n\n## Contract\n")
                          .replace("### For each SeatHold of SeatHolds", "### choose\n- does: Choice\n\n### For each SeatHold of GoodHolds");

        assertThat(check(chosen)).contains("PS120 step confirmSeat uses up the items of GoodHolds");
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
                                  "- replaces: SeatHold\n#### addMeal\n- takes: SeatHold\n- gives: Meal\n- can fail with: SeatNotConfirmed\n- effect: changes\n"
                                  + "#### printTag\n- takes: Seat, Meal\n- gives: Tag\n- can fail with: SeatNotConfirmed\n- effect: none\n#### cancel\n- takes: Seat, Meal\n")
                         .replace("### Adapter Mail\n", "### Transaction SeatWithMeal\n- of: Airline.confirm, Airline.addMeal\n- inverse: Airline.cancel\n### Adapter Mail\n")
                         .replace("- does: Airline.confirm\n- needs: Payment\n",
                                  "- does: Airline.confirm\n- needs: Payment\n#### orderMeal\n- does: Airline.addMeal\n#### printTag\n- does: Airline.printTag\n")
                         .replace("- SeatHold: handle\n", "- SeatHold: handle\n- Meal: handle\n- Tag: handle\n");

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
        return Option.option(Map.of("confirm-all.md", CONFIRM_ALL, "confirm-one.md", CONFIRM_ONE).get(name)).orElse(() -> file(name));
    }

    /// Without the name of the file and the line.
    private static String check(String text) {
        return LANGUAGE.read("group.md", text, RepetitionTest::sibling).fold(Cause::message, _ -> "").replaceAll("(?m)^group.md:\\d+: ", "");
    }

    /// Without the lines that draw it.
    private static String tree(String text) {
        return LANGUAGE.read("group.md", text, RepetitionTest::sibling).flatMap(Tree::tree).fold(Cause::message, tree -> tree).replaceAll("[│├└─\\s]+", " ");
    }
}

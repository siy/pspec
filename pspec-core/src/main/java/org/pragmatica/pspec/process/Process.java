package org.pragmatica.pspec.process;

import java.util.Map;
import java.util.Set;

import org.pragmatica.lang.Option;
import org.pragmatica.pspec.model.Call;
import org.pragmatica.pspec.model.Request;


/// The steps in their order, and what surrounds them. `output` holds the facts the result is made of.
public record Process(Request request,
                      Order order,
                      Map<String, Call> calls,
                      Set<String> output,
                      Option<String> result) {
    public static Process process(Request request,
                                  Order order,
                                  Map<String, Call> calls,
                                  Set<String> output,
                                  Option<String> result) {
        return new Process(request, order, calls, output, result);
    }
}

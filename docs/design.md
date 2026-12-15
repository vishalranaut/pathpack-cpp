# Transit

## Goal

Trade arrival time against transfer count.

## Decision

Search a timetable one boarding at a time. Each round reads only the preceding round’s arrival labels, then closes walking transfers by a multi-source shortest-path pass. Emit a Pareto point only when another boarding strictly improves arrival.

## Constraints

One connection represents one boarding. Times are nonnegative integer minutes. Ride-through service must be represented by a single connection. The planner evaluates fixed schedules and caller-supplied delay offsets.

## Verification

Compare a direct connection with a faster trip requiring a transfer. Change arrival times to test connection feasibility. Run [the checks](../checks.cpp) with `bash verify.sh`. The optional `bash benchmark.sh` measures the full verification cycle, including tool startup and compilation where applicable.

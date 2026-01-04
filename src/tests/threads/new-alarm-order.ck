# -*- perl -*-
use strict;
use warnings;
use tests::tests;
check_expected ([<<'EOF']);
(new-alarm-order) begin
(new-alarm-order) Thread thread 1 sleeping for 20 ticks
(new-alarm-order) Thread thread 2 sleeping for 40 ticks
(new-alarm-order) Thread thread 3 sleeping for 60 ticks
(new-alarm-order) Thread thread 4 sleeping for 80 ticks
(new-alarm-order) Thread thread 5 sleeping for 100 ticks
(new-alarm-order) Thread thread 1 woke up
(new-alarm-order) Thread thread 2 woke up
(new-alarm-order) Thread thread 3 woke up
(new-alarm-order) Thread thread 4 woke up
(new-alarm-order) Thread thread 5 woke up
(new-alarm-order) end
EOF
pass;

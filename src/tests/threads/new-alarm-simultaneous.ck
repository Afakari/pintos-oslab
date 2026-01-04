# -*- perl -*-
use strict;
use warnings;
use tests::tests;
check_expected ([<<'EOF']);
(new-alarm-simultaneous) begin
(new-alarm-simultaneous) Thread thread 1 sleeping for 30 ticks
(new-alarm-simultaneous) Thread thread 2 sleeping for 30 ticks
(new-alarm-simultaneous) Thread thread 3 sleeping for 30 ticks
(new-alarm-simultaneous) Thread thread 1 woke up
(new-alarm-simultaneous) Thread thread 2 woke up
(new-alarm-simultaneous) Thread thread 3 woke up
(new-alarm-simultaneous) end
EOF
pass;

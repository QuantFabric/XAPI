#!/bin/bash
/usr/local/bin/exanic-config exanic0:0 up
/usr/local/bin/exanic-config exanic0:1 up
/usr/local/bin/exanic-config exanic0:0 promisc on
/usr/local/bin/exanic-config exanic0:1 promisc on
/usr/local/bin/exanic-config exanic0:0 bypass-only on
/usr/local/bin/exanic-config exanic0:1 bypass-only on
/usr/local/bin/exanic-config exanic0:0 speed 10000
/usr/local/bin/exanic-config exanic0:1 speed 10000

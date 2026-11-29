#line 9 "client/cmds.Y"
{ "quit", "", "Quit the client", 1 },
#line 10 "client/cmds.Y"
{ "exit", "", "Exit the client", 1 },
#line 11 "client/cmds.Y"
{ "help", "", "Description of the help system", 1 },
#line 611 "nest/config.Y"
{ "show", "...", "Show status information", 0 },
#line 613 "nest/config.Y"
{ "show status", "", "Show router status", 1 },
#line 616 "nest/config.Y"
{ "show memory", "", "Show memory usage", 1 },
#line 619 "nest/config.Y"
{ "show protocols", "[<protocol> | \"<pattern>\"]", "Show routing protocols", 1 },
#line 622 "nest/config.Y"
{ "show protocols all", "[<protocol> | \"<pattern>\"]", "Show routing protocol details", 1 },
#line 630 "nest/config.Y"
{ "show interfaces", "", "Show network interfaces", 1 },
#line 633 "nest/config.Y"
{ "show interfaces summary", "", "Show summary of network interfaces", 1 },
#line 636 "nest/config.Y"
{ "show route", "...", "Show routing table", 0 },
#line 637 "nest/config.Y"
{ "show route", "[<prefix>|for <prefix>|for <ip>|in <prefix>] [table <t>] [(import|export) table <p>.<c>] [filter <f>|where <cond>] [all] [primary] [filtered] [(export|preexport|noexport) <p>] [protocol <p>] [stats|count]", "Show routing table", 1 },
#line 640 "nest/config.Y"
{ "show route for", "<ip>|<prefix>", "", 1, .is_option = 1 },
#line 641 "nest/config.Y"
{ "show route in", "<prefix>", "", 1, .is_option = 1 },
#line 642 "nest/config.Y"
{ "show route table", "<t>", "", 1, .is_option = 1 },
#line 643 "nest/config.Y"
{ "show route filter", "<f>", "", 1, .is_option = 1 },
#line 644 "nest/config.Y"
{ "show route where", "<cond>", "", 1, .is_option = 1 },
#line 645 "nest/config.Y"
{ "show route all", "", "", 1, .is_option = 1 },
#line 646 "nest/config.Y"
{ "show route primary", "", "", 1, .is_option = 1 },
#line 647 "nest/config.Y"
{ "show route filtered", "", "", 1, .is_option = 1 },
#line 648 "nest/config.Y"
{ "show route import", "<p>[.<c>]", "", 1, .is_option = 1 },
#line 649 "nest/config.Y"
{ "show route export", "<p>[.<c>]", "", 1, .is_option = 1 },
#line 650 "nest/config.Y"
{ "show route exported", "<p>[.<c>]", "", 1, .is_option = 1 },
#line 651 "nest/config.Y"
{ "show route preexport", "<p>[.<c>]", "", 1, .is_option = 1 },
#line 652 "nest/config.Y"
{ "show route noexport", "<p>[.<c>]", "", 1, .is_option = 1 },
#line 653 "nest/config.Y"
{ "show route protocol", "<p>", "", 1, .is_option = 1 },
#line 654 "nest/config.Y"
{ "show route stats", "", "", 1, .is_option = 1 },
#line 655 "nest/config.Y"
{ "show route count", "", "", 1, .is_option = 1 },
#line 845 "nest/config.Y"
{ "show symbols", "...", "Show all known symbolic names", 0 },
#line 846 "nest/config.Y"
{ "show symbols", "[table|filter|function|protocol|template|<symbol>]", "Show all known symbolic names", 1 },
#line 849 "nest/config.Y"
{ "show symbols table", "", "", 1, .is_option = 1 },
#line 850 "nest/config.Y"
{ "show symbols filter", "", "", 1, .is_option = 1 },
#line 851 "nest/config.Y"
{ "show symbols function", "", "", 1, .is_option = 1 },
#line 852 "nest/config.Y"
{ "show symbols protocol", "", "", 1, .is_option = 1 },
#line 853 "nest/config.Y"
{ "show symbols template", "", "", 1, .is_option = 1 },
#line 867 "nest/config.Y"
{ "dump", "...", "Dump debugging information to the given file", 0 },
#line 868 "nest/config.Y"
{ "dump resources", "", "Dump all allocated resource", 1 },
#line 870 "nest/config.Y"
{ "dump sockets", "", "Dump open sockets", 1 },
#line 872 "nest/config.Y"
{ "dump ao keys", "", "Dump TCP-AO keys on sockets ", 1 },
#line 874 "nest/config.Y"
{ "dump events", "", "Dump event log", 1 },
#line 876 "nest/config.Y"
{ "dump interfaces", "", "Dump interface information", 1 },
#line 878 "nest/config.Y"
{ "dump neighbors", "", "Dump neighbor cache", 1 },
#line 880 "nest/config.Y"
{ "dump attributes", "", "Dump attribute cache", 1 },
#line 882 "nest/config.Y"
{ "dump routes", "", "Dump routing table", 1 },
#line 884 "nest/config.Y"
{ "dump protocols", "", "Dump protocol information", 1 },
#line 886 "nest/config.Y"
{ "dump filter all", "", "Dump all filters in linearized form", 1 },
#line 889 "nest/config.Y"
{ "eval", "<expr>", "Evaluate an expression", 1 },
#line 892 "nest/config.Y"
{ "echo", "...", "Control echoing of log messages", 0 },
#line 893 "nest/config.Y"
{ "echo", "(all | off | { debug|trace|info|remote|warning|error|auth [, ...] }) [<buffer-size>]", "Control echoing of log messages", 1 },
#line 912 "nest/config.Y"
{ "disable", "(<protocol> | \"<pattern>\" | all) [message]", "Disable protocol", 1 },
#line 914 "nest/config.Y"
{ "enable", "(<protocol> | \"<pattern>\" | all) [message]", "Enable protocol", 1 },
#line 916 "nest/config.Y"
{ "restart", "(<protocol> | \"<pattern>\" | all) [message]", "Restart protocol", 1 },
#line 918 "nest/config.Y"
{ "reload", "<protocol> | \"<pattern>\" | all", "Reload protocol", 1 },
#line 920 "nest/config.Y"
{ "reload in", "<protocol> | \"<pattern>\" | all", "Reload protocol (just imported routes)", 1 },
#line 922 "nest/config.Y"
{ "reload out", "<protocol> | \"<pattern>\" | all", "Reload protocol (just exported routes)", 1 },
#line 925 "nest/config.Y"
{ "debug", "...", "Control protocol debugging via BIRD logs", 0 },
#line 926 "nest/config.Y"
{ "debug", "(<protocol> | <channel> | \"<pattern>\" | all) (all | off | { states|routes|filters|interfaces|events|packets [, ...] })", "Control protocol debugging via BIRD logs", 1 },
#line 929 "nest/config.Y"
{ "debug all", "", "", 1, .is_option = 1 },
#line 930 "nest/config.Y"
{ "debug off", "", "", 1, .is_option = 1 },
#line 931 "nest/config.Y"
{ "debug states", "", "", 1, .is_option = 1 },
#line 932 "nest/config.Y"
{ "debug routes", "", "", 1, .is_option = 1 },
#line 933 "nest/config.Y"
{ "debug filters", "", "", 1, .is_option = 1 },
#line 934 "nest/config.Y"
{ "debug interfaces", "", "", 1, .is_option = 1 },
#line 935 "nest/config.Y"
{ "debug events", "", "", 1, .is_option = 1 },
#line 936 "nest/config.Y"
{ "debug packets", "", "", 1, .is_option = 1 },
#line 943 "nest/config.Y"
{ "mrtdump", "...", "Control protocol debugging via MRTdump files", 0 },
#line 944 "nest/config.Y"
{ "mrtdump", "(<protocol> | \"<pattern>\" | all) (all | off | { states|messages [, ...] })", "Control protocol debugging via MRTdump format", 1 },
#line 947 "nest/config.Y"
{ "restrict", "", "Restrict current CLI session to safe commands", 1 },
#line 950 "nest/config.Y"
{ "timeformat", "...", "Set time format for this CLI session", 0 },
#line 951 "nest/config.Y"
{ "timeformat", "\"<format1>\" [limit \"format2\"] | iso (short | long) [ ms | us ]", "Set time format for this CLI session", 1 },
#line 954 "nest/config.Y"
{ "timeformat iso", "", "", 1, .is_option = 1 },
#line 955 "nest/config.Y"
{ "timeformat short", "", "", 1, .is_option = 1 },
#line 956 "nest/config.Y"
{ "timeformat long", "", "", 1, .is_option = 1 },
#line 957 "nest/config.Y"
{ "timeformat ms", "", "", 1, .is_option = 1 },
#line 958 "nest/config.Y"
{ "timeformat us", "", "", 1, .is_option = 1 },
#line 194 "nest/mpls.Y"
{ "show mpls ranges", "[<MPLS domain> | <MPLS range>]", "Show MPLS ranges", 1 },
#line 233 "proto/bfd/config.Y"
{ "show bfd", "...", "Show information about BFD protocol", 0 },
#line 235 "proto/bfd/config.Y"
{ "show bfd sessions", "...", "Show information about BFD sessions", 0 },
#line 236 "proto/bfd/config.Y"
{ "show bfd sessions", "[<name>] [address <ip|prefix>] [(interface|dev) \"<name>\"] [ipv4|ipv6] [direct|multihop] [all]", "Show information about BFD sessions", 1 },
#line 239 "proto/bfd/config.Y"
{ "show bfd sessions address", "<ip>|<prefix>", "", 1, .is_option = 1 },
#line 240 "proto/bfd/config.Y"
{ "show bfd sessions interface", "\"<name>\"", "", 1, .is_option = 1 },
#line 241 "proto/bfd/config.Y"
{ "show bfd sessions dev", "\"<name>\"", "", 1, .is_option = 1 },
#line 242 "proto/bfd/config.Y"
{ "show bfd sessions all", "", "", 1, .is_option = 1 },
#line 243 "proto/bfd/config.Y"
{ "show bfd sessions ipv4", "", "", 1, .is_option = 1 },
#line 244 "proto/bfd/config.Y"
{ "show bfd sessions ipv6", "", "", 1, .is_option = 1 },
#line 245 "proto/bfd/config.Y"
{ "show bfd sessions direct", "", "", 1, .is_option = 1 },
#line 246 "proto/bfd/config.Y"
{ "show bfd sessions multihop", "", "", 1, .is_option = 1 },
#line 192 "proto/babel/config.Y"
{ "show babel", "...", "Show information about Babel protocol", 0 },
#line 194 "proto/babel/config.Y"
{ "show babel interfaces", "[<name>] [\"<interface>\"]", "Show information about Babel interfaces", 1 },
#line 197 "proto/babel/config.Y"
{ "show babel neighbors", "[<name>] [\"<interface>\"]", "Show information about Babel neighbors", 1 },
#line 200 "proto/babel/config.Y"
{ "show babel entries", "[<name>]", "Show information about Babel prefix entries", 1 },
#line 203 "proto/babel/config.Y"
{ "show babel routes", "[<name>]", "Show information about Babel route entries", 1 },
#line 52 "proto/mrt/config.Y"
{ "mrt dump", "[table <name>|\"<pattern>\"] [to \"<file>\"] [filter <filter>|where <where filter>] ", "Save MRT Table Dump into a file", 0 },
#line 53 "proto/mrt/config.Y"
{ "mrt dump", "[table <name>|\"<pattern>\"] [to \"<file>\"] [filter <filter>|where <where filter>]", "Save mrt table dump v2 of table name <t> right now", 1 },
#line 56 "proto/mrt/config.Y"
{ "mrt dump table", "<name>|\"<pattern>\"", "", 1, .is_option = 1 },
#line 57 "proto/mrt/config.Y"
{ "mrt dump to", "\"<file>\"", "", 1, .is_option = 1 },
#line 58 "proto/mrt/config.Y"
{ "mrt dump filter", "<filter>", "", 1, .is_option = 1 },
#line 59 "proto/mrt/config.Y"
{ "mrt dump where", "<where filter>", "", 1, .is_option = 1 },
#line 514 "proto/ospf/config.Y"
{ "show ospf", "...", "Show information about OSPF protocol", 0 },
#line 515 "proto/ospf/config.Y"
{ "show ospf", "[<name>]", "Show information about OSPF protocol", 1 },
#line 518 "proto/ospf/config.Y"
{ "show ospf neighbors", "[<name>] [\"<interface>\"]", "Show information about OSPF neighbors", 1 },
#line 521 "proto/ospf/config.Y"
{ "show ospf interface", "[<name>] [\"<interface>\"]", "Show information about interface", 1 },
#line 524 "proto/ospf/config.Y"
{ "show ospf topology", "[all] [<name>]", "Show information about OSPF network topology", 0 },
#line 526 "proto/ospf/config.Y"
{ "show ospf topology", "[<name>]", "Show information about reachable OSPF network topology", 1 },
#line 529 "proto/ospf/config.Y"
{ "show ospf topology all", "[<name>]", "Show information about all OSPF network topology", 1 },
#line 532 "proto/ospf/config.Y"
{ "show ospf state", "[all] [<name>]", "Show information about OSPF network state", 0 },
#line 534 "proto/ospf/config.Y"
{ "show ospf state", "[<name>]", "Show information about reachable OSPF network state", 1 },
#line 537 "proto/ospf/config.Y"
{ "show ospf state all", "[<name>]", "Show information about all OSPF network state", 1 },
#line 540 "proto/ospf/config.Y"
{ "show ospf lsadb", "...", "Show content of OSPF LSA database", 0 },
#line 541 "proto/ospf/config.Y"
{ "show ospf lsadb", "[global | area <id> | link] [type <num>] [lsid <id>] [self | router <id>] [<proto>]", "Show content of OSPF LSA database", 1 },
#line 549 "proto/ospf/config.Y"
{ "show ospf lsadb global", "", "", 1, .is_option = 1 },
#line 550 "proto/ospf/config.Y"
{ "show ospf lsadb area", "<id>", "", 1, .is_option = 1 },
#line 551 "proto/ospf/config.Y"
{ "show ospf lsadb link", "", "", 1, .is_option = 1 },
#line 552 "proto/ospf/config.Y"
{ "show ospf lsadb type", "<num>", "", 1, .is_option = 1 },
#line 553 "proto/ospf/config.Y"
{ "show ospf lsadb lsid", "<id>", "", 1, .is_option = 1 },
#line 554 "proto/ospf/config.Y"
{ "show ospf lsadb self", "", "", 1, .is_option = 1 },
#line 555 "proto/ospf/config.Y"
{ "show ospf lsadb router", "<id>", "", 1, .is_option = 1 },
#line 197 "proto/rip/config.Y"
{ "show rip", "...", "Show information about RIP protocol", 0 },
#line 199 "proto/rip/config.Y"
{ "show rip interfaces", "[<name>] [\"<interface>\"]", "Show information about RIP interfaces", 1 },
#line 202 "proto/rip/config.Y"
{ "show rip neighbors", "[<name>] [\"<interface>\"]", "Show information about RIP neighbors", 1 },
#line 203 "proto/static/config.Y"
{ "show static", "[<name>]", "Show details of static protocol", 1 },
#line 161 "sysdep/unix/config.Y"
{ "configure", "...", "Reload configuration", 0 },
#line 163 "sysdep/unix/config.Y"
{ "configure", "[\"<file>\"] [timeout [<sec>]]", "Reload configuration", 1 },
#line 166 "sysdep/unix/config.Y"
{ "configure soft", "[\"<file>\"] [timeout [<sec>]]", "Reload configuration and ignore changes in filters", 1 },
#line 170 "sysdep/unix/config.Y"
{ "configure timeout", "[<sec>]", "Reload configuration with undo timeout", 1 },
#line 171 "sysdep/unix/config.Y"
{ "configure soft timeout", "[<sec>]", "Reload configuration with undo timeout", 1 },
#line 173 "sysdep/unix/config.Y"
{ "configure confirm", "", "Confirm last configuration change - deactivate undo timeout", 1 },
#line 176 "sysdep/unix/config.Y"
{ "configure undo", "", "Undo last configuration change", 1 },
#line 179 "sysdep/unix/config.Y"
{ "configure status", "", "Show configuration status", 1 },
#line 182 "sysdep/unix/config.Y"
{ "configure check", "[\"<file>\"]", "Parse configuration and check its validity", 1 },
#line 185 "sysdep/unix/config.Y"
{ "down", "", "Shut the daemon down", 1 },
#line 188 "sysdep/unix/config.Y"
{ "graceful", "restart", "Shut the daemon down for graceful restart", 0 },
#line 190 "sysdep/unix/config.Y"
{ "graceful restart", "", "Shut the daemon down for graceful restart", 1 },

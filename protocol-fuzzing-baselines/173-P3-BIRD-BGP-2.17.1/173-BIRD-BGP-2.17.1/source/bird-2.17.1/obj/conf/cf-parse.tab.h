/* A Bison parser, made by GNU Bison 3.8.2.  */

/* Bison interface for Yacc-like parsers in C

   Copyright (C) 1984, 1989-1990, 2000-2015, 2018-2021 Free Software Foundation,
   Inc.

   This program is free software: you can redistribute it and/or modify
   it under the terms of the GNU General Public License as published by
   the Free Software Foundation, either version 3 of the License, or
   (at your option) any later version.

   This program is distributed in the hope that it will be useful,
   but WITHOUT ANY WARRANTY; without even the implied warranty of
   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
   GNU General Public License for more details.

   You should have received a copy of the GNU General Public License
   along with this program.  If not, see <https://www.gnu.org/licenses/>.  */

/* As a special exception, you may create a larger work that contains
   part or all of the Bison parser skeleton and distribute that work
   under terms of your choice, so long as that work isn't itself a
   parser generator using the skeleton or a modified version thereof
   as a parser skeleton.  Alternatively, if you modify or redistribute
   the parser skeleton itself, you may (at your option) remove this
   special exception, which will cause the skeleton and the resulting
   Bison output files to be licensed under the GNU General Public
   License without this special exception.

   This special exception was added by the Free Software Foundation in
   version 2.2 of Bison.  */

/* DO NOT RELY ON FEATURES THAT ARE NOT DOCUMENTED in the manual,
   especially those whose name start with YY_ or yy_.  They are
   private implementation details that can be changed or removed.  */

#ifndef YY_CF_OBJ_CONF_CF_PARSE_TAB_H_INCLUDED
# define YY_CF_OBJ_CONF_CF_PARSE_TAB_H_INCLUDED
/* Debug traces.  */
#ifndef YYDEBUG
# define YYDEBUG 0
#endif
#if YYDEBUG
extern int cf_debug;
#endif

/* Token kinds.  */
#ifndef YYTOKENTYPE
# define YYTOKENTYPE
  enum yytokentype
  {
    YYEMPTY = -2,
    YYEOF = 0,                     /* "end of file"  */
    YYerror = 256,                 /* error  */
    YYUNDEF = 257,                 /* "invalid token"  */
    QUIT = 258,                    /* QUIT  */
    EXIT = 259,                    /* EXIT  */
    HELP = 260,                    /* HELP  */
    END = 261,                     /* END  */
    CLI_MARKER = 262,              /* CLI_MARKER  */
    INVALID_TOKEN = 263,           /* INVALID_TOKEN  */
    ELSECOL = 264,                 /* ELSECOL  */
    DDOT = 265,                    /* DDOT  */
    GEQ = 266,                     /* GEQ  */
    LEQ = 267,                     /* LEQ  */
    NEQ = 268,                     /* NEQ  */
    AND = 269,                     /* AND  */
    OR = 270,                      /* OR  */
    IMP = 271,                     /* IMP  */
    PO = 272,                      /* PO  */
    PC = 273,                      /* PC  */
    NUM = 274,                     /* NUM  */
    ENUM_TOKEN = 275,              /* ENUM_TOKEN  */
    IP4 = 276,                     /* IP4  */
    IP6 = 277,                     /* IP6  */
    VPN_RD = 278,                  /* VPN_RD  */
    CF_SYM_KNOWN = 279,            /* CF_SYM_KNOWN  */
    CF_SYM_UNDEFINED = 280,        /* CF_SYM_UNDEFINED  */
    CF_SYM_METHOD_BARE = 281,      /* CF_SYM_METHOD_BARE  */
    CF_SYM_METHOD_ARGS = 282,      /* CF_SYM_METHOD_ARGS  */
    TEXT = 283,                    /* TEXT  */
    BYTETEXT = 284,                /* BYTETEXT  */
    PREFIX_DUMMY = 285,            /* PREFIX_DUMMY  */
    NMA = 286,                     /* NMA  */
    DEFINE = 287,                  /* DEFINE  */
    ON = 288,                      /* ON  */
    OFF = 289,                     /* OFF  */
    YES = 290,                     /* YES  */
    NO = 291,                      /* NO  */
    S = 292,                       /* S  */
    MS = 293,                      /* MS  */
    US = 294,                      /* US  */
    PORT = 295,                    /* PORT  */
    VPN = 296,                     /* VPN  */
    MPLS = 297,                    /* MPLS  */
    FROM = 298,                    /* FROM  */
    MAX = 299,                     /* MAX  */
    AS = 300,                      /* AS  */
    FLOW4 = 301,                   /* FLOW4  */
    FLOW6 = 302,                   /* FLOW6  */
    DST = 303,                     /* DST  */
    SRC = 304,                     /* SRC  */
    PROTO = 305,                   /* PROTO  */
    NEXT = 306,                    /* NEXT  */
    HEADER = 307,                  /* HEADER  */
    DPORT = 308,                   /* DPORT  */
    SPORT = 309,                   /* SPORT  */
    ICMP = 310,                    /* ICMP  */
    TYPE = 311,                    /* TYPE  */
    CODE = 312,                    /* CODE  */
    TCP = 313,                     /* TCP  */
    FLAGS = 314,                   /* FLAGS  */
    LENGTH = 315,                  /* LENGTH  */
    DSCP = 316,                    /* DSCP  */
    DONT_FRAGMENT = 317,           /* DONT_FRAGMENT  */
    IS_FRAGMENT = 318,             /* IS_FRAGMENT  */
    FIRST_FRAGMENT = 319,          /* FIRST_FRAGMENT  */
    LAST_FRAGMENT = 320,           /* LAST_FRAGMENT  */
    FRAGMENT = 321,                /* FRAGMENT  */
    LABEL = 322,                   /* LABEL  */
    OFFSET = 323,                  /* OFFSET  */
    IN = 324,                      /* IN  */
    FUNCTION = 325,                /* FUNCTION  */
    PRINT = 326,                   /* PRINT  */
    PRINTN = 327,                  /* PRINTN  */
    UNSET = 328,                   /* UNSET  */
    RETURN = 329,                  /* RETURN  */
    ACCEPT = 330,                  /* ACCEPT  */
    REJECT = 331,                  /* REJECT  */
    ERROR = 332,                   /* ERROR  */
    INT = 333,                     /* INT  */
    BOOL = 334,                    /* BOOL  */
    IP = 335,                      /* IP  */
    PREFIX = 336,                  /* PREFIX  */
    RD = 337,                      /* RD  */
    PAIR = 338,                    /* PAIR  */
    QUAD = 339,                    /* QUAD  */
    EC = 340,                      /* EC  */
    LC = 341,                      /* LC  */
    ENUM = 342,                    /* ENUM  */
    SET = 343,                     /* SET  */
    STRING = 344,                  /* STRING  */
    BYTESTRING = 345,              /* BYTESTRING  */
    BGPMASK = 346,                 /* BGPMASK  */
    BGPPATH = 347,                 /* BGPPATH  */
    CLIST = 348,                   /* CLIST  */
    ECLIST = 349,                  /* ECLIST  */
    LCLIST = 350,                  /* LCLIST  */
    IF = 351,                      /* IF  */
    THEN = 352,                    /* THEN  */
    ELSE = 353,                    /* ELSE  */
    CASE = 354,                    /* CASE  */
    FOR = 355,                     /* FOR  */
    DO = 356,                      /* DO  */
    TRUE = 357,                    /* TRUE  */
    FALSE = 358,                   /* FALSE  */
    RT = 359,                      /* RT  */
    RO = 360,                      /* RO  */
    UNKNOWN = 361,                 /* UNKNOWN  */
    GENERIC = 362,                 /* GENERIC  */
    GW = 363,                      /* GW  */
    NET = 364,                     /* NET  */
    SOURCE = 365,                  /* SOURCE  */
    SCOPE = 366,                   /* SCOPE  */
    DEST = 367,                    /* DEST  */
    IFNAME = 368,                  /* IFNAME  */
    IFINDEX = 369,                 /* IFINDEX  */
    WEIGHT = 370,                  /* WEIGHT  */
    GW_MPLS = 371,                 /* GW_MPLS  */
    GW_MPLS_STACK = 372,           /* GW_MPLS_STACK  */
    ONLINK = 373,                  /* ONLINK  */
    PREFERENCE = 374,              /* PREFERENCE  */
    ROA_CHECK = 375,               /* ROA_CHECK  */
    ASPA_CHECK = 376,              /* ASPA_CHECK  */
    DEFINED = 377,                 /* DEFINED  */
    ADD = 378,                     /* ADD  */
    DELETE = 379,                  /* DELETE  */
    RESET = 380,                   /* RESET  */
    PREPEND = 381,                 /* PREPEND  */
    EMPTY = 382,                   /* EMPTY  */
    FILTER = 383,                  /* FILTER  */
    WHERE = 384,                   /* WHERE  */
    EVAL = 385,                    /* EVAL  */
    ATTRIBUTE = 386,               /* ATTRIBUTE  */
    FROM_HEX = 387,                /* FROM_HEX  */
    BT_ASSERT = 388,               /* BT_ASSERT  */
    BT_TEST_SUITE = 389,           /* BT_TEST_SUITE  */
    BT_CHECK_ASSIGN = 390,         /* BT_CHECK_ASSIGN  */
    BT_TEST_SAME = 391,            /* BT_TEST_SAME  */
    FORMAT = 392,                  /* FORMAT  */
    ROUTER = 393,                  /* ROUTER  */
    ID = 394,                      /* ID  */
    HOSTNAME = 395,                /* HOSTNAME  */
    PROTOCOL = 396,                /* PROTOCOL  */
    TEMPLATE = 397,                /* TEMPLATE  */
    DISABLED = 398,                /* DISABLED  */
    DEBUG = 399,                   /* DEBUG  */
    ALL = 400,                     /* ALL  */
    DIRECT = 401,                  /* DIRECT  */
    INTERFACE = 402,               /* INTERFACE  */
    IMPORT = 403,                  /* IMPORT  */
    EXPORT = 404,                  /* EXPORT  */
    NONE = 405,                    /* NONE  */
    VRF = 406,                     /* VRF  */
    DEFAULT = 407,                 /* DEFAULT  */
    TABLE = 408,                   /* TABLE  */
    TABLES = 409,                  /* TABLES  */
    STATES = 410,                  /* STATES  */
    ROUTES = 411,                  /* ROUTES  */
    FILTERS = 412,                 /* FILTERS  */
    IPV4 = 413,                    /* IPV4  */
    IPV6 = 414,                    /* IPV6  */
    VPN4 = 415,                    /* VPN4  */
    VPN6 = 416,                    /* VPN6  */
    ROA4 = 417,                    /* ROA4  */
    ROA6 = 418,                    /* ROA6  */
    SADR = 419,                    /* SADR  */
    ASPA = 420,                    /* ASPA  */
    RECEIVE = 421,                 /* RECEIVE  */
    LIMIT = 422,                   /* LIMIT  */
    ACTION = 423,                  /* ACTION  */
    WARN = 424,                    /* WARN  */
    BLOCK = 425,                   /* BLOCK  */
    RESTART = 426,                 /* RESTART  */
    DISABLE = 427,                 /* DISABLE  */
    KEEP = 428,                    /* KEEP  */
    FILTERED = 429,                /* FILTERED  */
    RPKI = 430,                    /* RPKI  */
    PASSWORD = 431,                /* PASSWORD  */
    KEY = 432,                     /* KEY  */
    PASSIVE = 433,                 /* PASSIVE  */
    TO = 434,                      /* TO  */
    EVENTS = 435,                  /* EVENTS  */
    PACKETS = 436,                 /* PACKETS  */
    PROTOCOLS = 437,               /* PROTOCOLS  */
    CHANNELS = 438,                /* CHANNELS  */
    INTERFACES = 439,              /* INTERFACES  */
    ALGORITHM = 440,               /* ALGORITHM  */
    KEYED = 441,                   /* KEYED  */
    HMAC = 442,                    /* HMAC  */
    MD5 = 443,                     /* MD5  */
    SHA1 = 444,                    /* SHA1  */
    SHA256 = 445,                  /* SHA256  */
    SHA384 = 446,                  /* SHA384  */
    SHA512 = 447,                  /* SHA512  */
    BLAKE2S128 = 448,              /* BLAKE2S128  */
    BLAKE2S256 = 449,              /* BLAKE2S256  */
    BLAKE2B256 = 450,              /* BLAKE2B256  */
    BLAKE2B512 = 451,              /* BLAKE2B512  */
    PRIMARY = 452,                 /* PRIMARY  */
    STATS = 453,                   /* STATS  */
    COUNT = 454,                   /* COUNT  */
    COMMANDS = 455,                /* COMMANDS  */
    PREEXPORT = 456,               /* PREEXPORT  */
    NOEXPORT = 457,                /* NOEXPORT  */
    EXPORTED = 458,                /* EXPORTED  */
    GENERATE = 459,                /* GENERATE  */
    BGP = 460,                     /* BGP  */
    PASSWORDS = 461,               /* PASSWORDS  */
    DESCRIPTION = 462,             /* DESCRIPTION  */
    RELOAD = 463,                  /* RELOAD  */
    OUT = 464,                     /* OUT  */
    MRTDUMP = 465,                 /* MRTDUMP  */
    MESSAGES = 466,                /* MESSAGES  */
    RESTRICT = 467,                /* RESTRICT  */
    MEMORY = 468,                  /* MEMORY  */
    IGP_METRIC = 469,              /* IGP_METRIC  */
    CLASS = 470,                   /* CLASS  */
    TIMEFORMAT = 471,              /* TIMEFORMAT  */
    ISO = 472,                     /* ISO  */
    SHORT = 473,                   /* SHORT  */
    LONG = 474,                    /* LONG  */
    ROUTE = 475,                   /* ROUTE  */
    BASE = 476,                    /* BASE  */
    LOG = 477,                     /* LOG  */
    GRACEFUL = 478,                /* GRACEFUL  */
    WAIT = 479,                    /* WAIT  */
    CHECK = 480,                   /* CHECK  */
    LINK = 481,                    /* LINK  */
    SORTED = 482,                  /* SORTED  */
    TRIE = 483,                    /* TRIE  */
    MIN = 484,                     /* MIN  */
    SETTLE = 485,                  /* SETTLE  */
    TIME = 486,                    /* TIME  */
    GC = 487,                      /* GC  */
    THRESHOLD = 488,               /* THRESHOLD  */
    PERIOD = 489,                  /* PERIOD  */
    MPLS_LABEL = 490,              /* MPLS_LABEL  */
    MPLS_POLICY = 491,             /* MPLS_POLICY  */
    MPLS_CLASS = 492,              /* MPLS_CLASS  */
    ASPA_PROVIDERS = 493,          /* ASPA_PROVIDERS  */
    IPV4_MC = 494,                 /* IPV4_MC  */
    IPV4_MPLS = 495,               /* IPV4_MPLS  */
    IPV6_MC = 496,                 /* IPV6_MC  */
    IPV6_MPLS = 497,               /* IPV6_MPLS  */
    IPV6_SADR = 498,               /* IPV6_SADR  */
    VPN4_MC = 499,                 /* VPN4_MC  */
    VPN4_MPLS = 500,               /* VPN4_MPLS  */
    VPN6_MC = 501,                 /* VPN6_MC  */
    VPN6_MPLS = 502,               /* VPN6_MPLS  */
    PRI = 503,                     /* PRI  */
    SEC = 504,                     /* SEC  */
    NET_TYPE = 505,                /* NET_TYPE  */
    RTS = 506,                     /* RTS  */
    RTD = 507,                     /* RTD  */
    ROA = 508,                     /* ROA  */
    AF = 509,                      /* AF  */
    SHOW = 510,                    /* SHOW  */
    STATUS = 511,                  /* STATUS  */
    SUMMARY = 512,                 /* SUMMARY  */
    SYMBOLS = 513,                 /* SYMBOLS  */
    DUMP = 514,                    /* DUMP  */
    RESOURCES = 515,               /* RESOURCES  */
    SOCKETS = 516,                 /* SOCKETS  */
    AO = 517,                      /* AO  */
    KEYS = 518,                    /* KEYS  */
    NEIGHBORS = 519,               /* NEIGHBORS  */
    ATTRIBUTES = 520,              /* ATTRIBUTES  */
    ECHO = 521,                    /* ECHO  */
    ENABLE = 522,                  /* ENABLE  */
    DOMAIN = 523,                  /* DOMAIN  */
    RANGE = 524,                   /* RANGE  */
    STATIC = 525,                  /* STATIC  */
    DYNAMIC = 526,                 /* DYNAMIC  */
    START = 527,                   /* START  */
    POLICY = 528,                  /* POLICY  */
    AGGREGATE = 529,               /* AGGREGATE  */
    RANGES = 530,                  /* RANGES  */
    AGGREGATOR = 531,              /* AGGREGATOR  */
    PEER = 532,                    /* PEER  */
    MERGE = 533,                   /* MERGE  */
    BY = 534,                      /* BY  */
    BABEL = 535,                   /* BABEL  */
    METRIC = 536,                  /* METRIC  */
    RXCOST = 537,                  /* RXCOST  */
    HELLO = 538,                   /* HELLO  */
    UPDATE = 539,                  /* UPDATE  */
    WIRED = 540,                   /* WIRED  */
    WIRELESS = 541,                /* WIRELESS  */
    BUFFER = 542,                  /* BUFFER  */
    PRIORITY = 543,                /* PRIORITY  */
    HOP = 544,                     /* HOP  */
    BABEL_METRIC = 545,            /* BABEL_METRIC  */
    ENTRIES = 546,                 /* ENTRIES  */
    RANDOMIZE = 547,               /* RANDOMIZE  */
    MAC = 548,                     /* MAC  */
    PERMISSIVE = 549,              /* PERMISSIVE  */
    EXTENDED = 550,                /* EXTENDED  */
    TUNNEL = 551,                  /* TUNNEL  */
    RTT = 552,                     /* RTT  */
    DECAY = 553,                   /* DECAY  */
    SEND = 554,                    /* SEND  */
    TIMESTAMPS = 555,              /* TIMESTAMPS  */
    COST = 556,                    /* COST  */
    DELAY = 557,                   /* DELAY  */
    PREFER = 558,                  /* PREFER  */
    NATIVE = 559,                  /* NATIVE  */
    BFD = 560,                     /* BFD  */
    IDLE = 561,                    /* IDLE  */
    RX = 562,                      /* RX  */
    TX = 563,                      /* TX  */
    INTERVAL = 564,                /* INTERVAL  */
    MULTIPLIER = 565,              /* MULTIPLIER  */
    ADDRESS = 566,                 /* ADDRESS  */
    MULTIHOP = 567,                /* MULTIHOP  */
    NEIGHBOR = 568,                /* NEIGHBOR  */
    DEV = 569,                     /* DEV  */
    LOCAL = 570,                   /* LOCAL  */
    AUTHENTICATION = 571,          /* AUTHENTICATION  */
    SIMPLE = 572,                  /* SIMPLE  */
    METICULOUS = 573,              /* METICULOUS  */
    STRICT = 574,                  /* STRICT  */
    BIND = 575,                    /* BIND  */
    ZERO = 576,                    /* ZERO  */
    UDP6 = 577,                    /* UDP6  */
    CHECKSUM = 578,                /* CHECKSUM  */
    SESSIONS = 579,                /* SESSIONS  */
    HOLD = 580,                    /* HOLD  */
    CONNECT = 581,                 /* CONNECT  */
    RETRY = 582,                   /* RETRY  */
    KEEPALIVE = 583,               /* KEEPALIVE  */
    STARTUP = 584,                 /* STARTUP  */
    VIA = 585,                     /* VIA  */
    SELF = 586,                    /* SELF  */
    PATH = 587,                    /* PATH  */
    FORGET = 588,                  /* FORGET  */
    AFTER = 589,                   /* AFTER  */
    BGP_PATH = 590,                /* BGP_PATH  */
    BGP_LOCAL_PREF = 591,          /* BGP_LOCAL_PREF  */
    BGP_MED = 592,                 /* BGP_MED  */
    BGP_ORIGIN = 593,              /* BGP_ORIGIN  */
    BGP_NEXT_HOP = 594,            /* BGP_NEXT_HOP  */
    BGP_ATOMIC_AGGR = 595,         /* BGP_ATOMIC_AGGR  */
    BGP_AGGREGATOR = 596,          /* BGP_AGGREGATOR  */
    BGP_COMMUNITY = 597,           /* BGP_COMMUNITY  */
    BGP_EXT_COMMUNITY = 598,       /* BGP_EXT_COMMUNITY  */
    BGP_LARGE_COMMUNITY = 599,     /* BGP_LARGE_COMMUNITY  */
    RR = 600,                      /* RR  */
    RS = 601,                      /* RS  */
    CLIENT = 602,                  /* CLIENT  */
    CLUSTER = 603,                 /* CLUSTER  */
    AS4 = 604,                     /* AS4  */
    ADVERTISE = 605,               /* ADVERTISE  */
    CAPABILITIES = 606,            /* CAPABILITIES  */
    OLDER = 607,                   /* OLDER  */
    MISSING = 608,                 /* MISSING  */
    LLADDR = 609,                  /* LLADDR  */
    DROP = 610,                    /* DROP  */
    IGNORE = 611,                  /* IGNORE  */
    ENHANCED = 612,                /* ENHANCED  */
    REFRESH = 613,                 /* REFRESH  */
    INTERPRET = 614,               /* INTERPRET  */
    COMMUNITIES = 615,             /* COMMUNITIES  */
    BGP_ORIGINATOR_ID = 616,       /* BGP_ORIGINATOR_ID  */
    BGP_CLUSTER_LIST = 617,        /* BGP_CLUSTER_LIST  */
    IGP = 618,                     /* IGP  */
    GATEWAY = 619,                 /* GATEWAY  */
    RECURSIVE = 620,               /* RECURSIVE  */
    MED = 621,                     /* MED  */
    TTL = 622,                     /* TTL  */
    SECURITY = 623,                /* SECURITY  */
    DETERMINISTIC = 624,           /* DETERMINISTIC  */
    SECONDARY = 625,               /* SECONDARY  */
    ALLOW = 626,                   /* ALLOW  */
    PATHS = 627,                   /* PATHS  */
    AWARE = 628,                   /* AWARE  */
    SETKEY = 629,                  /* SETKEY  */
    CONFEDERATION = 630,           /* CONFEDERATION  */
    MEMBER = 631,                  /* MEMBER  */
    MULTICAST = 632,               /* MULTICAST  */
    LIVED = 633,                   /* LIVED  */
    STALE = 634,                   /* STALE  */
    IBGP = 635,                    /* IBGP  */
    EBGP = 636,                    /* EBGP  */
    MANDATORY = 637,               /* MANDATORY  */
    INTERNAL = 638,                /* INTERNAL  */
    EXTERNAL = 639,                /* EXTERNAL  */
    SETS = 640,                    /* SETS  */
    NAME = 641,                    /* NAME  */
    DIGITS = 642,                  /* DIGITS  */
    BGP_AIGP = 643,                /* BGP_AIGP  */
    AIGP = 644,                    /* AIGP  */
    ORIGINATE = 645,               /* ORIGINATE  */
    ENFORCE = 646,                 /* ENFORCE  */
    FIRST = 647,                   /* FIRST  */
    FREE = 648,                    /* FREE  */
    VALIDATE = 649,                /* VALIDATE  */
    ROLE = 650,                    /* ROLE  */
    ROLES = 651,                   /* ROLES  */
    PROVIDER = 652,                /* PROVIDER  */
    CUSTOMER = 653,                /* CUSTOMER  */
    RS_SERVER = 654,               /* RS_SERVER  */
    RS_CLIENT = 655,               /* RS_CLIENT  */
    REQUIRE = 656,                 /* REQUIRE  */
    BGP_OTC = 657,                 /* BGP_OTC  */
    GLOBAL = 658,                  /* GLOBAL  */
    RECV = 659,                    /* RECV  */
    SINGLE = 660,                  /* SINGLE  */
    DOUBLE = 661,                  /* DOUBLE  */
    SECRET = 662,                  /* SECRET  */
    DEPRECATED = 663,              /* DEPRECATED  */
    PREFERRED = 664,               /* PREFERRED  */
    CMAC = 665,                    /* CMAC  */
    AES128 = 666,                  /* AES128  */
    CEASE = 667,                   /* CEASE  */
    HIT = 668,                     /* HIT  */
    ADMINISTRATIVE = 669,          /* ADMINISTRATIVE  */
    SHUTDOWN = 670,                /* SHUTDOWN  */
    CONFIGURATION = 671,           /* CONFIGURATION  */
    CHANGE = 672,                  /* CHANGE  */
    DECONFIGURED = 673,            /* DECONFIGURED  */
    CONNECTION = 674,              /* CONNECTION  */
    REJECTED = 675,                /* REJECTED  */
    COLLISION = 676,               /* COLLISION  */
    OF = 677,                      /* OF  */
    ASPA_CHECK_UPSTREAM = 678,     /* ASPA_CHECK_UPSTREAM  */
    ASPA_CHECK_DOWNSTREAM = 679,   /* ASPA_CHECK_DOWNSTREAM  */
    L3VPN = 680,                   /* L3VPN  */
    TARGET = 681,                  /* TARGET  */
    DISTINGUISHER = 682,           /* DISTINGUISHER  */
    MRT = 683,                     /* MRT  */
    FILENAME = 684,                /* FILENAME  */
    ALWAYS = 685,                  /* ALWAYS  */
    V2 = 686,                      /* V2  */
    V3 = 687,                      /* V3  */
    OSPF = 688,                    /* OSPF  */
    OSPF_METRIC1 = 689,            /* OSPF_METRIC1  */
    OSPF_METRIC2 = 690,            /* OSPF_METRIC2  */
    OSPF_TAG = 691,                /* OSPF_TAG  */
    OSPF_ROUTER_ID = 692,          /* OSPF_ROUTER_ID  */
    AREA = 693,                    /* AREA  */
    RFC1583COMPAT = 694,           /* RFC1583COMPAT  */
    STUB = 695,                    /* STUB  */
    TICK = 696,                    /* TICK  */
    COST2 = 697,                   /* COST2  */
    RETRANSMIT = 698,              /* RETRANSMIT  */
    TRANSMIT = 699,                /* TRANSMIT  */
    DEAD = 700,                    /* DEAD  */
    BROADCAST = 701,               /* BROADCAST  */
    BCAST = 702,                   /* BCAST  */
    NONBROADCAST = 703,            /* NONBROADCAST  */
    NBMA = 704,                    /* NBMA  */
    POINTOPOINT = 705,             /* POINTOPOINT  */
    PTP = 706,                     /* PTP  */
    POINTOMULTIPOINT = 707,        /* POINTOMULTIPOINT  */
    PTMP = 708,                    /* PTMP  */
    CRYPTOGRAPHIC = 709,           /* CRYPTOGRAPHIC  */
    ELIGIBLE = 710,                /* ELIGIBLE  */
    POLL = 711,                    /* POLL  */
    NETWORKS = 712,                /* NETWORKS  */
    HIDDEN = 713,                  /* HIDDEN  */
    VIRTUAL = 714,                 /* VIRTUAL  */
    ONLY = 715,                    /* ONLY  */
    LARGE = 716,                   /* LARGE  */
    NORMAL = 717,                  /* NORMAL  */
    STUBNET = 718,                 /* STUBNET  */
    TAG = 719,                     /* TAG  */
    LSADB = 720,                   /* LSADB  */
    ECMP = 721,                    /* ECMP  */
    NSSA = 722,                    /* NSSA  */
    TRANSLATOR = 723,              /* TRANSLATOR  */
    STABILITY = 724,               /* STABILITY  */
    LSID = 725,                    /* LSID  */
    INSTANCE = 726,                /* INSTANCE  */
    REAL = 727,                    /* REAL  */
    NETMASK = 728,                 /* NETMASK  */
    LSA = 729,                     /* LSA  */
    SUPPRESSION = 730,             /* SUPPRESSION  */
    RFC5838 = 731,                 /* RFC5838  */
    PE = 732,                      /* PE  */
    TOPOLOGY = 733,                /* TOPOLOGY  */
    STATE = 734,                   /* STATE  */
    PERF = 735,                    /* PERF  */
    EXP = 736,                     /* EXP  */
    REPEAT = 737,                  /* REPEAT  */
    MODE = 738,                    /* MODE  */
    PIPE = 739,                    /* PIPE  */
    RADV = 740,                    /* RADV  */
    RA = 741,                      /* RA  */
    SOLICITED = 742,               /* SOLICITED  */
    UNICAST = 743,                 /* UNICAST  */
    MANAGED = 744,                 /* MANAGED  */
    OTHER = 745,                   /* OTHER  */
    CONFIG = 746,                  /* CONFIG  */
    LINGER = 747,                  /* LINGER  */
    MTU = 748,                     /* MTU  */
    REACHABLE = 749,               /* REACHABLE  */
    RETRANS = 750,                 /* RETRANS  */
    TIMER = 751,                   /* TIMER  */
    CURRENT = 752,                 /* CURRENT  */
    VALID = 753,                   /* VALID  */
    MULT = 754,                    /* MULT  */
    LIFETIME = 755,                /* LIFETIME  */
    SKIP = 756,                    /* SKIP  */
    AUTONOMOUS = 757,              /* AUTONOMOUS  */
    RDNSS = 758,                   /* RDNSS  */
    DNSSL = 759,                   /* DNSSL  */
    NS = 760,                      /* NS  */
    TRIGGER = 761,                 /* TRIGGER  */
    SENSITIVE = 762,               /* SENSITIVE  */
    LOW = 763,                     /* LOW  */
    MEDIUM = 764,                  /* MEDIUM  */
    HIGH = 765,                    /* HIGH  */
    PROPAGATE = 766,               /* PROPAGATE  */
    RA_PREFERENCE = 767,           /* RA_PREFERENCE  */
    RA_LIFETIME = 768,             /* RA_LIFETIME  */
    CUSTOM = 769,                  /* CUSTOM  */
    OPTION = 770,                  /* OPTION  */
    VALUE = 771,                   /* VALUE  */
    NG = 772,                      /* NG  */
    RIP = 773,                     /* RIP  */
    INFINITY = 774,                /* INFINITY  */
    TIMEOUT = 775,                 /* TIMEOUT  */
    GARBAGE = 776,                 /* GARBAGE  */
    VERSION = 777,                 /* VERSION  */
    SPLIT = 778,                   /* SPLIT  */
    HORIZON = 779,                 /* HORIZON  */
    POISON = 780,                  /* POISON  */
    REVERSE = 781,                 /* REVERSE  */
    PLAINTEXT = 782,               /* PLAINTEXT  */
    DEMAND = 783,                  /* DEMAND  */
    CIRCUIT = 784,                 /* CIRCUIT  */
    RIP_METRIC = 785,              /* RIP_METRIC  */
    RIP_TAG = 786,                 /* RIP_TAG  */
    REMOTE = 787,                  /* REMOTE  */
    BIRD = 788,                    /* BIRD  */
    PRIVATE = 789,                 /* PRIVATE  */
    PUBLIC = 790,                  /* PUBLIC  */
    SSH = 791,                     /* SSH  */
    TRANSPORT = 792,               /* TRANSPORT  */
    USER = 793,                    /* USER  */
    EXPIRE = 794,                  /* EXPIRE  */
    PROHIBIT = 795,                /* PROHIBIT  */
    BLACKHOLE = 796,               /* BLACKHOLE  */
    UNREACHABLE = 797,             /* UNREACHABLE  */
    TRANSIT = 798,                 /* TRANSIT  */
    PROVIDERS = 799,               /* PROVIDERS  */
    KERNEL = 800,                  /* KERNEL  */
    NETLINK = 801,                 /* NETLINK  */
    KRT_PREFSRC = 802,             /* KRT_PREFSRC  */
    KRT_REALM = 803,               /* KRT_REALM  */
    KRT_SCOPE = 804,               /* KRT_SCOPE  */
    KRT_MTU = 805,                 /* KRT_MTU  */
    KRT_WINDOW = 806,              /* KRT_WINDOW  */
    KRT_RTT = 807,                 /* KRT_RTT  */
    KRT_RTTVAR = 808,              /* KRT_RTTVAR  */
    KRT_SSTHRESH = 809,            /* KRT_SSTHRESH  */
    KRT_CWND = 810,                /* KRT_CWND  */
    KRT_ADVMSS = 811,              /* KRT_ADVMSS  */
    KRT_REORDERING = 812,          /* KRT_REORDERING  */
    KRT_HOPLIMIT = 813,            /* KRT_HOPLIMIT  */
    KRT_INITCWND = 814,            /* KRT_INITCWND  */
    KRT_RTO_MIN = 815,             /* KRT_RTO_MIN  */
    KRT_INITRWND = 816,            /* KRT_INITRWND  */
    KRT_QUICKACK = 817,            /* KRT_QUICKACK  */
    KRT_CONGCTL = 818,             /* KRT_CONGCTL  */
    KRT_FASTOPEN_NO_COOKIE = 819,  /* KRT_FASTOPEN_NO_COOKIE  */
    KRT_LOCK_MTU = 820,            /* KRT_LOCK_MTU  */
    KRT_LOCK_WINDOW = 821,         /* KRT_LOCK_WINDOW  */
    KRT_LOCK_RTT = 822,            /* KRT_LOCK_RTT  */
    KRT_LOCK_RTTVAR = 823,         /* KRT_LOCK_RTTVAR  */
    KRT_LOCK_SSTHRESH = 824,       /* KRT_LOCK_SSTHRESH  */
    KRT_LOCK_CWND = 825,           /* KRT_LOCK_CWND  */
    KRT_LOCK_ADVMSS = 826,         /* KRT_LOCK_ADVMSS  */
    KRT_LOCK_REORDERING = 827,     /* KRT_LOCK_REORDERING  */
    KRT_LOCK_HOPLIMIT = 828,       /* KRT_LOCK_HOPLIMIT  */
    KRT_LOCK_INITCWND = 829,       /* KRT_LOCK_INITCWND  */
    KRT_LOCK_RTO_MIN = 830,        /* KRT_LOCK_RTO_MIN  */
    KRT_LOCK_INITRWND = 831,       /* KRT_LOCK_INITRWND  */
    KRT_LOCK_QUICKACK = 832,       /* KRT_LOCK_QUICKACK  */
    KRT_LOCK_CONGCTL = 833,        /* KRT_LOCK_CONGCTL  */
    KRT_LOCK_FASTOPEN_NO_COOKIE = 834, /* KRT_LOCK_FASTOPEN_NO_COOKIE  */
    KRT_FEATURE_ECN = 835,         /* KRT_FEATURE_ECN  */
    KRT_FEATURE_ALLFRAG = 836,     /* KRT_FEATURE_ALLFRAG  */
    KRT_SSTRESH = 837,             /* KRT_SSTRESH  */
    KRT_LOCK_SSTRESH = 838,        /* KRT_LOCK_SSTRESH  */
    SYSLOG = 839,                  /* SYSLOG  */
    STDERR = 840,                  /* STDERR  */
    UDP = 841,                     /* UDP  */
    CLI = 842,                     /* CLI  */
    TRACE = 843,                   /* TRACE  */
    INFO = 844,                    /* INFO  */
    WARNING = 845,                 /* WARNING  */
    AUTH = 846,                    /* AUTH  */
    FATAL = 847,                   /* FATAL  */
    BUG = 848,                     /* BUG  */
    LATENCY = 849,                 /* LATENCY  */
    WATCHDOG = 850,                /* WATCHDOG  */
    THREADS = 851,                 /* THREADS  */
    CONFIGURE = 852,               /* CONFIGURE  */
    SOFT = 853,                    /* SOFT  */
    CONFIRM = 854,                 /* CONFIRM  */
    UNDO = 855,                    /* UNDO  */
    DOWN = 856,                    /* DOWN  */
    PERSIST = 857,                 /* PERSIST  */
    SCAN = 858,                    /* SCAN  */
    LEARN = 859,                   /* LEARN  */
    DEVICE = 860,                  /* DEVICE  */
    KRT_SOURCE = 861,              /* KRT_SOURCE  */
    KRT_METRIC = 862               /* KRT_METRIC  */
  };
  typedef enum yytokentype yytoken_kind_t;
#endif

/* Value type.  */
#if ! defined YYSTYPE && ! defined YYSTYPE_IS_DECLARED
union YYSTYPE
{
#line 56 "conf/confbase.Y"

  uint i;
  u32 i32;
  u64 i64;
  vpn_rd rd;
  ip_addr a;
  ip4_addr ip4;
  ip6_addr ip6;
  net_addr net;
  net_addr *net_ptr;
  struct symbol *s;
  struct keyword *kw;
  const char *t;
  struct rtable_config *r;
  struct channel_config *cc;
  struct channel *c;
  struct f_inst *x;
  struct {
    struct f_inst *begin, *end;
  } xp;
  enum filter_return fret;
  enum ec_subtype ecs;
  struct f_dynamic_attr fda;
  struct f_static_attr fsa;
  struct f_lval flv;
  struct f_line *fl;
  struct f_arg *fa;
  const struct filter *f;
  struct f_tree *e;
  struct f_trie *trie;
  struct f_val v;
  struct password_item *p;
  struct rt_show_data *ra;
  struct sym_show_data *sd;
  struct lsadb_show_data *ld;
  struct mrt_dump_data *md;
  struct mpls_show_ranges_cmd *msrc;
  struct bfd_show_sessions_cmd *bssc;
  struct iface *iface;
  void *g;
  btime time;
  struct f_prefix px;
  struct proto_spec ps;
  struct channel_limit cl;
  struct timeformat tf;
  struct timeformat *tfp;
  mpls_label_stack *mls;
  const struct adata *bs;
  struct aggr_item_node *ai;

#line 722 "obj/conf/cf-parse.tab.h"

};
typedef union YYSTYPE YYSTYPE;
# define YYSTYPE_IS_TRIVIAL 1
# define YYSTYPE_IS_DECLARED 1
#endif


extern YYSTYPE cf_lval;


int cf_parse (void);


#endif /* !YY_CF_OBJ_CONF_CF_PARSE_TAB_H_INCLUDED  */

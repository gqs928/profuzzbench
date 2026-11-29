#line 779 "filter/decl.m4"

/* Filter instruction codes */
enum f_instruction_code {
#line 291 "filter/f-inst.c"
 /* Code enum for FI_ADD */
#line 291
  FI_ADD,
#line 296 "filter/f-inst.c"
 /* Code enum for FI_SUBTRACT */
#line 296
  FI_SUBTRACT,
#line 301 "filter/f-inst.c"
 /* Code enum for FI_MULTIPLY */
#line 301
  FI_MULTIPLY,
#line 307 "filter/f-inst.c"
 /* Code enum for FI_DIVIDE */
#line 307
  FI_DIVIDE,
#line 317 "filter/f-inst.c"
 /* Code enum for FI_AND */
#line 317
  FI_AND,
#line 328 "filter/f-inst.c"
 /* Code enum for FI_OR */
#line 328
  FI_OR,
#line 338 "filter/f-inst.c"
 /* Code enum for FI_PAIR_CONSTRUCT */
#line 338
  FI_PAIR_CONSTRUCT,
#line 378 "filter/f-inst.c"
 /* Code enum for FI_EC_CONSTRUCT */
#line 378
  FI_EC_CONSTRUCT,
#line 385 "filter/f-inst.c"
 /* Code enum for FI_LC_CONSTRUCT */
#line 385
  FI_LC_CONSTRUCT,
#line 435 "filter/f-inst.c"
 /* Code enum for FI_PATHMASK_CONSTRUCT */
#line 435
  FI_PATHMASK_CONSTRUCT,
#line 442 "filter/f-inst.c"
 /* Code enum for FI_NEQ */
#line 442
  FI_NEQ,
#line 449 "filter/f-inst.c"
 /* Code enum for FI_EQ */
#line 449
  FI_EQ,
#line 460 "filter/f-inst.c"
 /* Code enum for FI_LT */
#line 460
  FI_LT,
#line 471 "filter/f-inst.c"
 /* Code enum for FI_LTE */
#line 471
  FI_LTE,
#line 476 "filter/f-inst.c"
 /* Code enum for FI_NOT */
#line 476
  FI_NOT,
#line 485 "filter/f-inst.c"
 /* Code enum for FI_MATCH */
#line 485
  FI_MATCH,
#line 494 "filter/f-inst.c"
 /* Code enum for FI_NOT_MATCH */
#line 494
  FI_NOT_MATCH,
#line 499 "filter/f-inst.c"
 /* Code enum for FI_DEFINED */
#line 499
  FI_DEFINED,
#line 500 "filter/f-inst.c"
 /* Code enum for FI_METHOD__T_NET__type */
#line 500
  FI_METHOD__T_NET__type,
#line 503 "filter/f-inst.c"
 /* Code enum for FI_METHOD__T_IP__is_v4 */
#line 503
  FI_METHOD__T_IP__is_v4,
#line 516 "filter/f-inst.c"
 /* Code enum for FI_VAR_INIT */
#line 516
  FI_VAR_INIT,
#line 527 "filter/f-inst.c"
 /* Code enum for FI_VAR_INIT0 */
#line 527
  FI_VAR_INIT0,
#line 536 "filter/f-inst.c"
 /* Code enum for FI_VAR_SET */
#line 536
  FI_VAR_SET,
#line 543 "filter/f-inst.c"
 /* Code enum for FI_VAR_GET */
#line 543
  FI_VAR_GET,
#line 556 "filter/f-inst.c"
 /* Code enum for FI_CONSTANT */
#line 556
  FI_CONSTANT,
#line 557 "filter/f-inst.c"
 /* Code enum for FI_METHOD__T_PATH__empty */
#line 557
  FI_METHOD__T_PATH__empty,
#line 558 "filter/f-inst.c"
 /* Code enum for FI_METHOD__T_CLIST__empty */
#line 558
  FI_METHOD__T_CLIST__empty,
#line 559 "filter/f-inst.c"
 /* Code enum for FI_METHOD__T_ECLIST__empty */
#line 559
  FI_METHOD__T_ECLIST__empty,
#line 562 "filter/f-inst.c"
 /* Code enum for FI_METHOD__T_LCLIST__empty */
#line 562
  FI_METHOD__T_LCLIST__empty,
#line 584 "filter/f-inst.c"
 /* Code enum for FI_FOR_LOOP_START */
#line 584
  FI_FOR_LOOP_START,
#line 593 "filter/f-inst.c"
 /* Code enum for FI_PATH_FOR_NEXT */
#line 593
  FI_PATH_FOR_NEXT,
#line 602 "filter/f-inst.c"
 /* Code enum for FI_CLIST_FOR_NEXT */
#line 602
  FI_CLIST_FOR_NEXT,
#line 611 "filter/f-inst.c"
 /* Code enum for FI_ECLIST_FOR_NEXT */
#line 611
  FI_ECLIST_FOR_NEXT,
#line 620 "filter/f-inst.c"
 /* Code enum for FI_LCLIST_FOR_NEXT */
#line 620
  FI_LCLIST_FOR_NEXT,
#line 636 "filter/f-inst.c"
 /* Code enum for FI_ROUTES_BLOCK_FOR_NEXT */
#line 636
  FI_ROUTES_BLOCK_FOR_NEXT,
#line 644 "filter/f-inst.c"
 /* Code enum for FI_CONDITION */
#line 644
  FI_CONDITION,
#line 652 "filter/f-inst.c"
 /* Code enum for FI_PRINT */
#line 652
  FI_PRINT,
#line 659 "filter/f-inst.c"
 /* Code enum for FI_FLUSH */
#line 659
  FI_FLUSH,
#line 673 "filter/f-inst.c"
 /* Code enum for FI_DIE */
#line 673
  FI_DIE,
#line 713 "filter/f-inst.c"
 /* Code enum for FI_RTA_GET */
#line 713
  FI_RTA_GET,
#line 858 "filter/f-inst.c"
 /* Code enum for FI_RTA_SET */
#line 858
  FI_RTA_SET,
#line 913 "filter/f-inst.c"
 /* Code enum for FI_EA_GET */
#line 913
  FI_EA_GET,
#line 989 "filter/f-inst.c"
 /* Code enum for FI_EA_SET */
#line 989
  FI_EA_SET,
#line 999 "filter/f-inst.c"
 /* Code enum for FI_EA_UNSET */
#line 999
  FI_EA_UNSET,
#line 1000 "filter/f-inst.c"
 /* Code enum for FI_METHOD__T_NET__len */
#line 1000
  FI_METHOD__T_NET__len,
#line 1001 "filter/f-inst.c"
 /* Code enum for FI_METHOD__T_PATH__len */
#line 1001
  FI_METHOD__T_PATH__len,
#line 1002 "filter/f-inst.c"
 /* Code enum for FI_METHOD__T_CLIST__len */
#line 1002
  FI_METHOD__T_CLIST__len,
#line 1003 "filter/f-inst.c"
 /* Code enum for FI_METHOD__T_ECLIST__len */
#line 1003
  FI_METHOD__T_ECLIST__len,
#line 1005 "filter/f-inst.c"
 /* Code enum for FI_METHOD__T_LCLIST__len */
#line 1005
  FI_METHOD__T_LCLIST__len,
#line 1041 "filter/f-inst.c"
 /* Code enum for FI_NET_SRC */
#line 1041
  FI_NET_SRC,
#line 1078 "filter/f-inst.c"
 /* Code enum for FI_NET_DST */
#line 1078
  FI_NET_DST,
#line 1088 "filter/f-inst.c"
 /* Code enum for FI_METHOD__T_NET__maxlen */
#line 1088
  FI_METHOD__T_NET__maxlen,
#line 1098 "filter/f-inst.c"
 /* Code enum for FI_METHOD__T_NET__asn */
#line 1098
  FI_METHOD__T_NET__asn,
#line 1100 "filter/f-inst.c"
 /* Code enum for FI_METHOD__T_NET__ip */
#line 1100
  FI_METHOD__T_NET__ip,
#line 1109 "filter/f-inst.c"
 /* Code enum for FI_ROUTE_DISTINGUISHER */
#line 1109
  FI_ROUTE_DISTINGUISHER,
#line 1112 "filter/f-inst.c"
 /* Code enum for FI_METHOD__T_PATH__first */
#line 1112
  FI_METHOD__T_PATH__first,
#line 1115 "filter/f-inst.c"
 /* Code enum for FI_METHOD__T_PATH__last */
#line 1115
  FI_METHOD__T_PATH__last,
#line 1118 "filter/f-inst.c"
 /* Code enum for FI_METHOD__T_PATH__last_nonaggregated */
#line 1118
  FI_METHOD__T_PATH__last_nonaggregated,
#line 1121 "filter/f-inst.c"
 /* Code enum for FI_METHOD__T_PAIR__asn */
#line 1121
  FI_METHOD__T_PAIR__asn,
#line 1124 "filter/f-inst.c"
 /* Code enum for FI_METHOD__T_PAIR__data */
#line 1124
  FI_METHOD__T_PAIR__data,
#line 1127 "filter/f-inst.c"
 /* Code enum for FI_METHOD__T_LC__asn */
#line 1127
  FI_METHOD__T_LC__asn,
#line 1130 "filter/f-inst.c"
 /* Code enum for FI_METHOD__T_LC__data1 */
#line 1130
  FI_METHOD__T_LC__data1,
#line 1133 "filter/f-inst.c"
 /* Code enum for FI_METHOD__T_LC__data2 */
#line 1133
  FI_METHOD__T_LC__data2,
#line 1136 "filter/f-inst.c"
 /* Code enum for FI_METHOD__T_CLIST__min */
#line 1136
  FI_METHOD__T_CLIST__min,
#line 1139 "filter/f-inst.c"
 /* Code enum for FI_METHOD__T_CLIST__max */
#line 1139
  FI_METHOD__T_CLIST__max,
#line 1142 "filter/f-inst.c"
 /* Code enum for FI_METHOD__T_ECLIST__min */
#line 1142
  FI_METHOD__T_ECLIST__min,
#line 1145 "filter/f-inst.c"
 /* Code enum for FI_METHOD__T_ECLIST__max */
#line 1145
  FI_METHOD__T_ECLIST__max,
#line 1148 "filter/f-inst.c"
 /* Code enum for FI_METHOD__T_LCLIST__min */
#line 1148
  FI_METHOD__T_LCLIST__min,
#line 1150 "filter/f-inst.c"
 /* Code enum for FI_METHOD__T_LCLIST__max */
#line 1150
  FI_METHOD__T_LCLIST__max,
#line 1176 "filter/f-inst.c"
 /* Code enum for FI_RETURN */
#line 1176
  FI_RETURN,
#line 1235 "filter/f-inst.c"
 /* Code enum for FI_CALL */
#line 1235
  FI_CALL,
#line 1240 "filter/f-inst.c"
 /* Code enum for FI_DROP_RESULT */
#line 1240
  FI_DROP_RESULT,
#line 1281 "filter/f-inst.c"
 /* Code enum for FI_SWITCH */
#line 1281
  FI_SWITCH,
#line 1290 "filter/f-inst.c"
 /* Code enum for FI_IP_MASK */
#line 1290
  FI_IP_MASK,
#line 1298 "filter/f-inst.c"
 /* Code enum for FI_PATH_PREPEND */
#line 1298
  FI_PATH_PREPEND,
#line 1306 "filter/f-inst.c"
 /* Code enum for FI_CLIST_ADD_PAIR */
#line 1306
  FI_CLIST_ADD_PAIR,
#line 1313 "filter/f-inst.c"
 /* Code enum for FI_CLIST_ADD_INT */
#line 1313
  FI_CLIST_ADD_INT,
#line 1327 "filter/f-inst.c"
 /* Code enum for FI_CLIST_ADD_IP */
#line 1327
  FI_CLIST_ADD_IP,
#line 1334 "filter/f-inst.c"
 /* Code enum for FI_CLIST_ADD_QUAD */
#line 1334
  FI_CLIST_ADD_QUAD,
#line 1341 "filter/f-inst.c"
 /* Code enum for FI_CLIST_ADD_CLIST */
#line 1341
  FI_CLIST_ADD_CLIST,
#line 1348 "filter/f-inst.c"
 /* Code enum for FI_ECLIST_ADD_EC */
#line 1348
  FI_ECLIST_ADD_EC,
#line 1355 "filter/f-inst.c"
 /* Code enum for FI_ECLIST_ADD_ECLIST */
#line 1355
  FI_ECLIST_ADD_ECLIST,
#line 1362 "filter/f-inst.c"
 /* Code enum for FI_LCLIST_ADD_LC */
#line 1362
  FI_LCLIST_ADD_LC,
#line 1369 "filter/f-inst.c"
 /* Code enum for FI_LCLIST_ADD_LCLIST */
#line 1369
  FI_LCLIST_ADD_LCLIST,
#line 1376 "filter/f-inst.c"
 /* Code enum for FI_PATH_DELETE_INT */
#line 1376
  FI_PATH_DELETE_INT,
#line 1388 "filter/f-inst.c"
 /* Code enum for FI_PATH_DELETE_SET */
#line 1388
  FI_PATH_DELETE_SET,
#line 1396 "filter/f-inst.c"
 /* Code enum for FI_CLIST_DELETE_PAIR */
#line 1396
  FI_CLIST_DELETE_PAIR,
#line 1403 "filter/f-inst.c"
 /* Code enum for FI_CLIST_DELETE_INT */
#line 1403
  FI_CLIST_DELETE_INT,
#line 1417 "filter/f-inst.c"
 /* Code enum for FI_CLIST_DELETE_IP */
#line 1417
  FI_CLIST_DELETE_IP,
#line 1424 "filter/f-inst.c"
 /* Code enum for FI_CLIST_DELETE_QUAD */
#line 1424
  FI_CLIST_DELETE_QUAD,
#line 1431 "filter/f-inst.c"
 /* Code enum for FI_CLIST_DELETE_CLIST */
#line 1431
  FI_CLIST_DELETE_CLIST,
#line 1442 "filter/f-inst.c"
 /* Code enum for FI_CLIST_DELETE_SET */
#line 1442
  FI_CLIST_DELETE_SET,
#line 1449 "filter/f-inst.c"
 /* Code enum for FI_ECLIST_DELETE_EC */
#line 1449
  FI_ECLIST_DELETE_EC,
#line 1456 "filter/f-inst.c"
 /* Code enum for FI_ECLIST_DELETE_ECLIST */
#line 1456
  FI_ECLIST_DELETE_ECLIST,
#line 1467 "filter/f-inst.c"
 /* Code enum for FI_ECLIST_DELETE_SET */
#line 1467
  FI_ECLIST_DELETE_SET,
#line 1474 "filter/f-inst.c"
 /* Code enum for FI_LCLIST_DELETE_LC */
#line 1474
  FI_LCLIST_DELETE_LC,
#line 1481 "filter/f-inst.c"
 /* Code enum for FI_LCLIST_DELETE_LCLIST */
#line 1481
  FI_LCLIST_DELETE_LCLIST,
#line 1492 "filter/f-inst.c"
 /* Code enum for FI_LCLIST_DELETE_SET */
#line 1492
  FI_LCLIST_DELETE_SET,
#line 1503 "filter/f-inst.c"
 /* Code enum for FI_PATH_FILTER_SET */
#line 1503
  FI_PATH_FILTER_SET,
#line 1510 "filter/f-inst.c"
 /* Code enum for FI_CLIST_FILTER_CLIST */
#line 1510
  FI_CLIST_FILTER_CLIST,
#line 1521 "filter/f-inst.c"
 /* Code enum for FI_CLIST_FILTER_SET */
#line 1521
  FI_CLIST_FILTER_SET,
#line 1528 "filter/f-inst.c"
 /* Code enum for FI_ECLIST_FILTER_ECLIST */
#line 1528
  FI_ECLIST_FILTER_ECLIST,
#line 1539 "filter/f-inst.c"
 /* Code enum for FI_ECLIST_FILTER_SET */
#line 1539
  FI_ECLIST_FILTER_SET,
#line 1546 "filter/f-inst.c"
 /* Code enum for FI_LCLIST_FILTER_LCLIST */
#line 1546
  FI_LCLIST_FILTER_LCLIST,
#line 1557 "filter/f-inst.c"
 /* Code enum for FI_LCLIST_FILTER_SET */
#line 1557
  FI_LCLIST_FILTER_SET,
#line 1587 "filter/f-inst.c"
 /* Code enum for FI_ROA_CHECK_IMPLICIT */
#line 1587
  FI_ROA_CHECK_IMPLICIT,
#line 1609 "filter/f-inst.c"
 /* Code enum for FI_ROA_CHECK_EXPLICIT */
#line 1609
  FI_ROA_CHECK_EXPLICIT,
#line 1625 "filter/f-inst.c"
 /* Code enum for FI_ASPA_CHECK_EXPLICIT */
#line 1625
  FI_ASPA_CHECK_EXPLICIT,
#line 1640 "filter/f-inst.c"
 /* Code enum for FI_FROM_HEX */
#line 1640
  FI_FROM_HEX,
#line 1645 "filter/f-inst.c"
 /* Code enum for FI_FORMAT */
#line 1645
  FI_FORMAT,
#line 825 "filter/decl.m4"
 /* Code enum for FI_ASSERT */
#line 825
  FI_ASSERT,
#line 783 "filter/decl.m4"
} PACKED;

/* Filter instruction structure for config */
struct f_inst {
  struct f_inst *next;			/* Next instruction */
  enum f_instruction_code fi_code;	/* Instruction code */
  enum f_instruction_flags flags;	/* Flags, instruction-specific */
  enum f_type type;			/* Type of returned value, if known */
  int size;				/* How many instructions are underneath */
  int lineno;				/* Line number */
  union {
#line 291 "filter/f-inst.c"
 /* Instruction structure for config for FI_ADD */
#line 291
    struct {
#line 287 "filter/f-inst.c"
      struct f_inst * f1;
#line 288 "filter/f-inst.c"
      struct f_inst * f2;
#line 291 "filter/f-inst.c"
    } i_FI_ADD;
#line 296 "filter/f-inst.c"
 /* Instruction structure for config for FI_SUBTRACT */
#line 296
    struct {
#line 292 "filter/f-inst.c"
      struct f_inst * f1;
#line 293 "filter/f-inst.c"
      struct f_inst * f2;
#line 296 "filter/f-inst.c"
    } i_FI_SUBTRACT;
#line 301 "filter/f-inst.c"
 /* Instruction structure for config for FI_MULTIPLY */
#line 301
    struct {
#line 297 "filter/f-inst.c"
      struct f_inst * f1;
#line 298 "filter/f-inst.c"
      struct f_inst * f2;
#line 301 "filter/f-inst.c"
    } i_FI_MULTIPLY;
#line 307 "filter/f-inst.c"
 /* Instruction structure for config for FI_DIVIDE */
#line 307
    struct {
#line 302 "filter/f-inst.c"
      struct f_inst * f1;
#line 303 "filter/f-inst.c"
      struct f_inst * f2;
#line 307 "filter/f-inst.c"
    } i_FI_DIVIDE;
#line 317 "filter/f-inst.c"
 /* Instruction structure for config for FI_AND */
#line 317
    struct {
#line 308 "filter/f-inst.c"
      struct f_inst * f1;
#line 313 "filter/f-inst.c"
      struct f_inst * f2;
#line 317 "filter/f-inst.c"
    } i_FI_AND;
#line 328 "filter/f-inst.c"
 /* Instruction structure for config for FI_OR */
#line 328
    struct {
#line 318 "filter/f-inst.c"
      struct f_inst * f1;
#line 323 "filter/f-inst.c"
      struct f_inst * f2;
#line 328 "filter/f-inst.c"
    } i_FI_OR;
#line 338 "filter/f-inst.c"
 /* Instruction structure for config for FI_PAIR_CONSTRUCT */
#line 338
    struct {
#line 329 "filter/f-inst.c"
      struct f_inst * f1;
#line 330 "filter/f-inst.c"
      struct f_inst * f2;
#line 338 "filter/f-inst.c"
    } i_FI_PAIR_CONSTRUCT;
#line 378 "filter/f-inst.c"
 /* Instruction structure for config for FI_EC_CONSTRUCT */
#line 378
    struct {
#line 339 "filter/f-inst.c"
      struct f_inst * f1;
#line 340 "filter/f-inst.c"
      struct f_inst * f2;
#line 342 "filter/f-inst.c"
      enum ec_subtype ecs;
#line 378 "filter/f-inst.c"
    } i_FI_EC_CONSTRUCT;
#line 385 "filter/f-inst.c"
 /* Instruction structure for config for FI_LC_CONSTRUCT */
#line 385
    struct {
#line 379 "filter/f-inst.c"
      struct f_inst * f1;
#line 380 "filter/f-inst.c"
      struct f_inst * f2;
#line 381 "filter/f-inst.c"
      struct f_inst * f3;
#line 385 "filter/f-inst.c"
    } i_FI_LC_CONSTRUCT;
#line 435 "filter/f-inst.c"
 /* Instruction structure for config for FI_PATHMASK_CONSTRUCT */
#line 435
    struct {
#line 386 "filter/f-inst.c"
      struct f_inst * fvar;
#line 386
      uint varcount;
#line 435 "filter/f-inst.c"
    } i_FI_PATHMASK_CONSTRUCT;
#line 442 "filter/f-inst.c"
 /* Instruction structure for config for FI_NEQ */
#line 442
    struct {
#line 436 "filter/f-inst.c"
      struct f_inst * f1;
#line 437 "filter/f-inst.c"
      struct f_inst * f2;
#line 442 "filter/f-inst.c"
    } i_FI_NEQ;
#line 449 "filter/f-inst.c"
 /* Instruction structure for config for FI_EQ */
#line 449
    struct {
#line 443 "filter/f-inst.c"
      struct f_inst * f1;
#line 444 "filter/f-inst.c"
      struct f_inst * f2;
#line 449 "filter/f-inst.c"
    } i_FI_EQ;
#line 460 "filter/f-inst.c"
 /* Instruction structure for config for FI_LT */
#line 460
    struct {
#line 450 "filter/f-inst.c"
      struct f_inst * f1;
#line 451 "filter/f-inst.c"
      struct f_inst * f2;
#line 460 "filter/f-inst.c"
    } i_FI_LT;
#line 471 "filter/f-inst.c"
 /* Instruction structure for config for FI_LTE */
#line 471
    struct {
#line 461 "filter/f-inst.c"
      struct f_inst * f1;
#line 462 "filter/f-inst.c"
      struct f_inst * f2;
#line 471 "filter/f-inst.c"
    } i_FI_LTE;
#line 476 "filter/f-inst.c"
 /* Instruction structure for config for FI_NOT */
#line 476
    struct {
#line 472 "filter/f-inst.c"
      struct f_inst * f1;
#line 476 "filter/f-inst.c"
    } i_FI_NOT;
#line 485 "filter/f-inst.c"
 /* Instruction structure for config for FI_MATCH */
#line 485
    struct {
#line 477 "filter/f-inst.c"
      struct f_inst * f1;
#line 478 "filter/f-inst.c"
      struct f_inst * f2;
#line 485 "filter/f-inst.c"
    } i_FI_MATCH;
#line 494 "filter/f-inst.c"
 /* Instruction structure for config for FI_NOT_MATCH */
#line 494
    struct {
#line 486 "filter/f-inst.c"
      struct f_inst * f1;
#line 487 "filter/f-inst.c"
      struct f_inst * f2;
#line 494 "filter/f-inst.c"
    } i_FI_NOT_MATCH;
#line 499 "filter/f-inst.c"
 /* Instruction structure for config for FI_DEFINED */
#line 499
    struct {
#line 495 "filter/f-inst.c"
      struct f_inst * f1;
#line 499 "filter/f-inst.c"
    } i_FI_DEFINED;
#line 500 "filter/f-inst.c"
 /* Instruction structure for config for FI_METHOD__T_NET__type */
#line 500
    struct {
#line 499 "filter/f-inst.c"
      struct f_inst * f1;
#line 500 "filter/f-inst.c"
    } i_FI_METHOD__T_NET__type;
#line 503 "filter/f-inst.c"
 /* Instruction structure for config for FI_METHOD__T_IP__is_v4 */
#line 503
    struct {
#line 500 "filter/f-inst.c"
      struct f_inst * f1;
#line 503 "filter/f-inst.c"
    } i_FI_METHOD__T_IP__is_v4;
#line 516 "filter/f-inst.c"
 /* Instruction structure for config for FI_VAR_INIT */
#line 516
    struct {
#line 505 "filter/f-inst.c"
      struct f_inst * f1;
#line 506 "filter/f-inst.c"
      struct symbol * sym;
#line 516 "filter/f-inst.c"
    } i_FI_VAR_INIT;
#line 527 "filter/f-inst.c"
 /* Instruction structure for config for FI_VAR_INIT0 */
#line 527
    struct {
#line 518 "filter/f-inst.c"
      struct symbol * sym;
#line 527 "filter/f-inst.c"
    } i_FI_VAR_INIT0;
#line 536 "filter/f-inst.c"
 /* Instruction structure for config for FI_VAR_SET */
#line 536
    struct {
#line 529 "filter/f-inst.c"
      struct f_inst * f1;
#line 530 "filter/f-inst.c"
      struct symbol * sym;
#line 536 "filter/f-inst.c"
    } i_FI_VAR_SET;
#line 543 "filter/f-inst.c"
 /* Instruction structure for config for FI_VAR_GET */
#line 543
    struct {
#line 537 "filter/f-inst.c"
      struct symbol * sym;
#line 543 "filter/f-inst.c"
    } i_FI_VAR_GET;
#line 556 "filter/f-inst.c"
 /* Instruction structure for config for FI_CONSTANT */
#line 556
    struct {
#line 544 "filter/f-inst.c"
      struct f_val val;
#line 556 "filter/f-inst.c"
    } i_FI_CONSTANT;
#line 557 "filter/f-inst.c"
 /* Instruction structure for config for FI_METHOD__T_PATH__empty */
#line 557
    struct {
#line 556 "filter/f-inst.c"
      struct f_inst * f1;
#line 557 "filter/f-inst.c"
    } i_FI_METHOD__T_PATH__empty;
#line 558 "filter/f-inst.c"
 /* Instruction structure for config for FI_METHOD__T_CLIST__empty */
#line 558
    struct {
#line 557 "filter/f-inst.c"
      struct f_inst * f1;
#line 558 "filter/f-inst.c"
    } i_FI_METHOD__T_CLIST__empty;
#line 559 "filter/f-inst.c"
 /* Instruction structure for config for FI_METHOD__T_ECLIST__empty */
#line 559
    struct {
#line 558 "filter/f-inst.c"
      struct f_inst * f1;
#line 559 "filter/f-inst.c"
    } i_FI_METHOD__T_ECLIST__empty;
#line 562 "filter/f-inst.c"
 /* Instruction structure for config for FI_METHOD__T_LCLIST__empty */
#line 562
    struct {
#line 559 "filter/f-inst.c"
      struct f_inst * f1;
#line 562 "filter/f-inst.c"
    } i_FI_METHOD__T_LCLIST__empty;
#line 584 "filter/f-inst.c"
 /* Instruction structure for config for FI_FOR_LOOP_START */
#line 584
    struct {
#line 564 "filter/f-inst.c"
      struct symbol * sym;
#line 584 "filter/f-inst.c"
    } i_FI_FOR_LOOP_START;
#line 593 "filter/f-inst.c"
 /* Instruction structure for config for FI_PATH_FOR_NEXT */
#line 593
    struct {
#line 586 "filter/f-inst.c"
      struct f_inst * f1;
#line 588 "filter/f-inst.c"
      struct f_inst * f2;
#line 593 "filter/f-inst.c"
    } i_FI_PATH_FOR_NEXT;
#line 602 "filter/f-inst.c"
 /* Instruction structure for config for FI_CLIST_FOR_NEXT */
#line 602
    struct {
#line 595 "filter/f-inst.c"
      struct f_inst * f1;
#line 597 "filter/f-inst.c"
      struct f_inst * f2;
#line 602 "filter/f-inst.c"
    } i_FI_CLIST_FOR_NEXT;
#line 611 "filter/f-inst.c"
 /* Instruction structure for config for FI_ECLIST_FOR_NEXT */
#line 611
    struct {
#line 604 "filter/f-inst.c"
      struct f_inst * f1;
#line 606 "filter/f-inst.c"
      struct f_inst * f2;
#line 611 "filter/f-inst.c"
    } i_FI_ECLIST_FOR_NEXT;
#line 620 "filter/f-inst.c"
 /* Instruction structure for config for FI_LCLIST_FOR_NEXT */
#line 620
    struct {
#line 613 "filter/f-inst.c"
      struct f_inst * f1;
#line 615 "filter/f-inst.c"
      struct f_inst * f2;
#line 620 "filter/f-inst.c"
    } i_FI_LCLIST_FOR_NEXT;
#line 636 "filter/f-inst.c"
 /* Instruction structure for config for FI_ROUTES_BLOCK_FOR_NEXT */
#line 636
    struct {
#line 622 "filter/f-inst.c"
      struct f_inst * f1;
#line 630 "filter/f-inst.c"
      struct f_inst * f2;
#line 636 "filter/f-inst.c"
    } i_FI_ROUTES_BLOCK_FOR_NEXT;
#line 644 "filter/f-inst.c"
 /* Instruction structure for config for FI_CONDITION */
#line 644
    struct {
#line 637 "filter/f-inst.c"
      struct f_inst * f1;
#line 639 "filter/f-inst.c"
      struct f_inst * f2;
#line 641 "filter/f-inst.c"
      struct f_inst * f3;
#line 644 "filter/f-inst.c"
    } i_FI_CONDITION;
#line 652 "filter/f-inst.c"
 /* Instruction structure for config for FI_PRINT */
#line 652
    struct {
#line 646 "filter/f-inst.c"
      struct f_inst * f1;
#line 652 "filter/f-inst.c"
    } i_FI_PRINT;
#line 659 "filter/f-inst.c"
 /* Instruction structure for config for FI_FLUSH */
#line 659
    struct {
#line 659
    } i_FI_FLUSH;
#line 673 "filter/f-inst.c"
 /* Instruction structure for config for FI_DIE */
#line 673
    struct {
#line 661 "filter/f-inst.c"
      enum filter_return fret;
#line 673 "filter/f-inst.c"
    } i_FI_DIE;
#line 713 "filter/f-inst.c"
 /* Instruction structure for config for FI_RTA_GET */
#line 713
    struct {
#line 676 "filter/f-inst.c"
      struct f_inst * f1;
#line 677 "filter/f-inst.c"
      struct f_static_attr sa;
#line 713 "filter/f-inst.c"
    } i_FI_RTA_GET;
#line 858 "filter/f-inst.c"
 /* Instruction structure for config for FI_RTA_SET */
#line 858
    struct {
#line 715 "filter/f-inst.c"
      struct f_inst * f1;
#line 716 "filter/f-inst.c"
      struct f_static_attr sa;
#line 858 "filter/f-inst.c"
    } i_FI_RTA_SET;
#line 913 "filter/f-inst.c"
 /* Instruction structure for config for FI_EA_GET */
#line 913
    struct {
#line 861 "filter/f-inst.c"
      struct f_inst * f1;
#line 862 "filter/f-inst.c"
      struct f_dynamic_attr da;
#line 913 "filter/f-inst.c"
    } i_FI_EA_GET;
#line 989 "filter/f-inst.c"
 /* Instruction structure for config for FI_EA_SET */
#line 989
    struct {
#line 916 "filter/f-inst.c"
      struct f_inst * f1;
#line 917 "filter/f-inst.c"
      struct f_dynamic_attr da;
#line 989 "filter/f-inst.c"
    } i_FI_EA_SET;
#line 999 "filter/f-inst.c"
 /* Instruction structure for config for FI_EA_UNSET */
#line 999
    struct {
#line 990 "filter/f-inst.c"
      struct f_dynamic_attr da;
#line 999 "filter/f-inst.c"
    } i_FI_EA_UNSET;
#line 1000 "filter/f-inst.c"
 /* Instruction structure for config for FI_METHOD__T_NET__len */
#line 1000
    struct {
#line 999 "filter/f-inst.c"
      struct f_inst * f1;
#line 1000 "filter/f-inst.c"
    } i_FI_METHOD__T_NET__len;
#line 1001 "filter/f-inst.c"
 /* Instruction structure for config for FI_METHOD__T_PATH__len */
#line 1001
    struct {
#line 1000 "filter/f-inst.c"
      struct f_inst * f1;
#line 1001 "filter/f-inst.c"
    } i_FI_METHOD__T_PATH__len;
#line 1002 "filter/f-inst.c"
 /* Instruction structure for config for FI_METHOD__T_CLIST__len */
#line 1002
    struct {
#line 1001 "filter/f-inst.c"
      struct f_inst * f1;
#line 1002 "filter/f-inst.c"
    } i_FI_METHOD__T_CLIST__len;
#line 1003 "filter/f-inst.c"
 /* Instruction structure for config for FI_METHOD__T_ECLIST__len */
#line 1003
    struct {
#line 1002 "filter/f-inst.c"
      struct f_inst * f1;
#line 1003 "filter/f-inst.c"
    } i_FI_METHOD__T_ECLIST__len;
#line 1005 "filter/f-inst.c"
 /* Instruction structure for config for FI_METHOD__T_LCLIST__len */
#line 1005
    struct {
#line 1003 "filter/f-inst.c"
      struct f_inst * f1;
#line 1005 "filter/f-inst.c"
    } i_FI_METHOD__T_LCLIST__len;
#line 1041 "filter/f-inst.c"
 /* Instruction structure for config for FI_NET_SRC */
#line 1041
    struct {
#line 1006 "filter/f-inst.c"
      struct f_inst * f1;
#line 1041 "filter/f-inst.c"
    } i_FI_NET_SRC;
#line 1078 "filter/f-inst.c"
 /* Instruction structure for config for FI_NET_DST */
#line 1078
    struct {
#line 1042 "filter/f-inst.c"
      struct f_inst * f1;
#line 1078 "filter/f-inst.c"
    } i_FI_NET_DST;
#line 1088 "filter/f-inst.c"
 /* Instruction structure for config for FI_METHOD__T_NET__maxlen */
#line 1088
    struct {
#line 1078 "filter/f-inst.c"
      struct f_inst * f1;
#line 1088 "filter/f-inst.c"
    } i_FI_METHOD__T_NET__maxlen;
#line 1098 "filter/f-inst.c"
 /* Instruction structure for config for FI_METHOD__T_NET__asn */
#line 1098
    struct {
#line 1088 "filter/f-inst.c"
      struct f_inst * f1;
#line 1098 "filter/f-inst.c"
    } i_FI_METHOD__T_NET__asn;
#line 1100 "filter/f-inst.c"
 /* Instruction structure for config for FI_METHOD__T_NET__ip */
#line 1100
    struct {
#line 1098 "filter/f-inst.c"
      struct f_inst * f1;
#line 1100 "filter/f-inst.c"
    } i_FI_METHOD__T_NET__ip;
#line 1109 "filter/f-inst.c"
 /* Instruction structure for config for FI_ROUTE_DISTINGUISHER */
#line 1109
    struct {
#line 1101 "filter/f-inst.c"
      struct f_inst * f1;
#line 1109 "filter/f-inst.c"
    } i_FI_ROUTE_DISTINGUISHER;
#line 1112 "filter/f-inst.c"
 /* Instruction structure for config for FI_METHOD__T_PATH__first */
#line 1112
    struct {
#line 1109 "filter/f-inst.c"
      struct f_inst * f1;
#line 1112 "filter/f-inst.c"
    } i_FI_METHOD__T_PATH__first;
#line 1115 "filter/f-inst.c"
 /* Instruction structure for config for FI_METHOD__T_PATH__last */
#line 1115
    struct {
#line 1112 "filter/f-inst.c"
      struct f_inst * f1;
#line 1115 "filter/f-inst.c"
    } i_FI_METHOD__T_PATH__last;
#line 1118 "filter/f-inst.c"
 /* Instruction structure for config for FI_METHOD__T_PATH__last_nonaggregated */
#line 1118
    struct {
#line 1115 "filter/f-inst.c"
      struct f_inst * f1;
#line 1118 "filter/f-inst.c"
    } i_FI_METHOD__T_PATH__last_nonaggregated;
#line 1121 "filter/f-inst.c"
 /* Instruction structure for config for FI_METHOD__T_PAIR__asn */
#line 1121
    struct {
#line 1118 "filter/f-inst.c"
      struct f_inst * f1;
#line 1121 "filter/f-inst.c"
    } i_FI_METHOD__T_PAIR__asn;
#line 1124 "filter/f-inst.c"
 /* Instruction structure for config for FI_METHOD__T_PAIR__data */
#line 1124
    struct {
#line 1121 "filter/f-inst.c"
      struct f_inst * f1;
#line 1124 "filter/f-inst.c"
    } i_FI_METHOD__T_PAIR__data;
#line 1127 "filter/f-inst.c"
 /* Instruction structure for config for FI_METHOD__T_LC__asn */
#line 1127
    struct {
#line 1124 "filter/f-inst.c"
      struct f_inst * f1;
#line 1127 "filter/f-inst.c"
    } i_FI_METHOD__T_LC__asn;
#line 1130 "filter/f-inst.c"
 /* Instruction structure for config for FI_METHOD__T_LC__data1 */
#line 1130
    struct {
#line 1127 "filter/f-inst.c"
      struct f_inst * f1;
#line 1130 "filter/f-inst.c"
    } i_FI_METHOD__T_LC__data1;
#line 1133 "filter/f-inst.c"
 /* Instruction structure for config for FI_METHOD__T_LC__data2 */
#line 1133
    struct {
#line 1130 "filter/f-inst.c"
      struct f_inst * f1;
#line 1133 "filter/f-inst.c"
    } i_FI_METHOD__T_LC__data2;
#line 1136 "filter/f-inst.c"
 /* Instruction structure for config for FI_METHOD__T_CLIST__min */
#line 1136
    struct {
#line 1133 "filter/f-inst.c"
      struct f_inst * f1;
#line 1136 "filter/f-inst.c"
    } i_FI_METHOD__T_CLIST__min;
#line 1139 "filter/f-inst.c"
 /* Instruction structure for config for FI_METHOD__T_CLIST__max */
#line 1139
    struct {
#line 1136 "filter/f-inst.c"
      struct f_inst * f1;
#line 1139 "filter/f-inst.c"
    } i_FI_METHOD__T_CLIST__max;
#line 1142 "filter/f-inst.c"
 /* Instruction structure for config for FI_METHOD__T_ECLIST__min */
#line 1142
    struct {
#line 1139 "filter/f-inst.c"
      struct f_inst * f1;
#line 1142 "filter/f-inst.c"
    } i_FI_METHOD__T_ECLIST__min;
#line 1145 "filter/f-inst.c"
 /* Instruction structure for config for FI_METHOD__T_ECLIST__max */
#line 1145
    struct {
#line 1142 "filter/f-inst.c"
      struct f_inst * f1;
#line 1145 "filter/f-inst.c"
    } i_FI_METHOD__T_ECLIST__max;
#line 1148 "filter/f-inst.c"
 /* Instruction structure for config for FI_METHOD__T_LCLIST__min */
#line 1148
    struct {
#line 1145 "filter/f-inst.c"
      struct f_inst * f1;
#line 1148 "filter/f-inst.c"
    } i_FI_METHOD__T_LCLIST__min;
#line 1150 "filter/f-inst.c"
 /* Instruction structure for config for FI_METHOD__T_LCLIST__max */
#line 1150
    struct {
#line 1148 "filter/f-inst.c"
      struct f_inst * f1;
#line 1150 "filter/f-inst.c"
    } i_FI_METHOD__T_LCLIST__max;
#line 1176 "filter/f-inst.c"
 /* Instruction structure for config for FI_RETURN */
#line 1176
    struct {
#line 1153 "filter/f-inst.c"
      struct f_inst * f1;
#line 1176 "filter/f-inst.c"
    } i_FI_RETURN;
#line 1235 "filter/f-inst.c"
 /* Instruction structure for config for FI_CALL */
#line 1235
    struct {
#line 1178 "filter/f-inst.c"
      struct f_inst * fvar;
#line 1178
      uint varcount;
#line 1179 "filter/f-inst.c"
      struct symbol * sym;
#line 1235 "filter/f-inst.c"
    } i_FI_CALL;
#line 1240 "filter/f-inst.c"
 /* Instruction structure for config for FI_DROP_RESULT */
#line 1240
    struct {
#line 1237 "filter/f-inst.c"
      struct f_inst * f1;
#line 1240 "filter/f-inst.c"
    } i_FI_DROP_RESULT;
#line 1281 "filter/f-inst.c"
 /* Instruction structure for config for FI_SWITCH */
#line 1281
    struct {
#line 1241 "filter/f-inst.c"
      struct f_inst * f1;
#line 1243 "filter/f-inst.c"
      struct f_tree * tree;
#line 1281 "filter/f-inst.c"
    } i_FI_SWITCH;
#line 1290 "filter/f-inst.c"
 /* Instruction structure for config for FI_IP_MASK */
#line 1290
    struct {
#line 1282 "filter/f-inst.c"
      struct f_inst * f1;
#line 1283 "filter/f-inst.c"
      struct f_inst * f2;
#line 1290 "filter/f-inst.c"
    } i_FI_IP_MASK;
#line 1298 "filter/f-inst.c"
 /* Instruction structure for config for FI_PATH_PREPEND */
#line 1298
    struct {
#line 1291 "filter/f-inst.c"
      struct f_inst * f1;
#line 1292 "filter/f-inst.c"
      struct f_inst * f2;
#line 1298 "filter/f-inst.c"
    } i_FI_PATH_PREPEND;
#line 1306 "filter/f-inst.c"
 /* Instruction structure for config for FI_CLIST_ADD_PAIR */
#line 1306
    struct {
#line 1299 "filter/f-inst.c"
      struct f_inst * f1;
#line 1300 "filter/f-inst.c"
      struct f_inst * f2;
#line 1306 "filter/f-inst.c"
    } i_FI_CLIST_ADD_PAIR;
#line 1313 "filter/f-inst.c"
 /* Instruction structure for config for FI_CLIST_ADD_INT */
#line 1313
    struct {
#line 1307 "filter/f-inst.c"
      struct f_inst * f1;
#line 1308 "filter/f-inst.c"
      struct f_inst * f2;
#line 1313 "filter/f-inst.c"
    } i_FI_CLIST_ADD_INT;
#line 1327 "filter/f-inst.c"
 /* Instruction structure for config for FI_CLIST_ADD_IP */
#line 1327
    struct {
#line 1314 "filter/f-inst.c"
      struct f_inst * f1;
#line 1315 "filter/f-inst.c"
      struct f_inst * f2;
#line 1327 "filter/f-inst.c"
    } i_FI_CLIST_ADD_IP;
#line 1334 "filter/f-inst.c"
 /* Instruction structure for config for FI_CLIST_ADD_QUAD */
#line 1334
    struct {
#line 1328 "filter/f-inst.c"
      struct f_inst * f1;
#line 1329 "filter/f-inst.c"
      struct f_inst * f2;
#line 1334 "filter/f-inst.c"
    } i_FI_CLIST_ADD_QUAD;
#line 1341 "filter/f-inst.c"
 /* Instruction structure for config for FI_CLIST_ADD_CLIST */
#line 1341
    struct {
#line 1335 "filter/f-inst.c"
      struct f_inst * f1;
#line 1336 "filter/f-inst.c"
      struct f_inst * f2;
#line 1341 "filter/f-inst.c"
    } i_FI_CLIST_ADD_CLIST;
#line 1348 "filter/f-inst.c"
 /* Instruction structure for config for FI_ECLIST_ADD_EC */
#line 1348
    struct {
#line 1342 "filter/f-inst.c"
      struct f_inst * f1;
#line 1343 "filter/f-inst.c"
      struct f_inst * f2;
#line 1348 "filter/f-inst.c"
    } i_FI_ECLIST_ADD_EC;
#line 1355 "filter/f-inst.c"
 /* Instruction structure for config for FI_ECLIST_ADD_ECLIST */
#line 1355
    struct {
#line 1349 "filter/f-inst.c"
      struct f_inst * f1;
#line 1350 "filter/f-inst.c"
      struct f_inst * f2;
#line 1355 "filter/f-inst.c"
    } i_FI_ECLIST_ADD_ECLIST;
#line 1362 "filter/f-inst.c"
 /* Instruction structure for config for FI_LCLIST_ADD_LC */
#line 1362
    struct {
#line 1356 "filter/f-inst.c"
      struct f_inst * f1;
#line 1357 "filter/f-inst.c"
      struct f_inst * f2;
#line 1362 "filter/f-inst.c"
    } i_FI_LCLIST_ADD_LC;
#line 1369 "filter/f-inst.c"
 /* Instruction structure for config for FI_LCLIST_ADD_LCLIST */
#line 1369
    struct {
#line 1363 "filter/f-inst.c"
      struct f_inst * f1;
#line 1364 "filter/f-inst.c"
      struct f_inst * f2;
#line 1369 "filter/f-inst.c"
    } i_FI_LCLIST_ADD_LCLIST;
#line 1376 "filter/f-inst.c"
 /* Instruction structure for config for FI_PATH_DELETE_INT */
#line 1376
    struct {
#line 1370 "filter/f-inst.c"
      struct f_inst * f1;
#line 1371 "filter/f-inst.c"
      struct f_inst * f2;
#line 1376 "filter/f-inst.c"
    } i_FI_PATH_DELETE_INT;
#line 1388 "filter/f-inst.c"
 /* Instruction structure for config for FI_PATH_DELETE_SET */
#line 1388
    struct {
#line 1377 "filter/f-inst.c"
      struct f_inst * f1;
#line 1378 "filter/f-inst.c"
      struct f_inst * f2;
#line 1388 "filter/f-inst.c"
    } i_FI_PATH_DELETE_SET;
#line 1396 "filter/f-inst.c"
 /* Instruction structure for config for FI_CLIST_DELETE_PAIR */
#line 1396
    struct {
#line 1389 "filter/f-inst.c"
      struct f_inst * f1;
#line 1390 "filter/f-inst.c"
      struct f_inst * f2;
#line 1396 "filter/f-inst.c"
    } i_FI_CLIST_DELETE_PAIR;
#line 1403 "filter/f-inst.c"
 /* Instruction structure for config for FI_CLIST_DELETE_INT */
#line 1403
    struct {
#line 1397 "filter/f-inst.c"
      struct f_inst * f1;
#line 1398 "filter/f-inst.c"
      struct f_inst * f2;
#line 1403 "filter/f-inst.c"
    } i_FI_CLIST_DELETE_INT;
#line 1417 "filter/f-inst.c"
 /* Instruction structure for config for FI_CLIST_DELETE_IP */
#line 1417
    struct {
#line 1404 "filter/f-inst.c"
      struct f_inst * f1;
#line 1405 "filter/f-inst.c"
      struct f_inst * f2;
#line 1417 "filter/f-inst.c"
    } i_FI_CLIST_DELETE_IP;
#line 1424 "filter/f-inst.c"
 /* Instruction structure for config for FI_CLIST_DELETE_QUAD */
#line 1424
    struct {
#line 1418 "filter/f-inst.c"
      struct f_inst * f1;
#line 1419 "filter/f-inst.c"
      struct f_inst * f2;
#line 1424 "filter/f-inst.c"
    } i_FI_CLIST_DELETE_QUAD;
#line 1431 "filter/f-inst.c"
 /* Instruction structure for config for FI_CLIST_DELETE_CLIST */
#line 1431
    struct {
#line 1425 "filter/f-inst.c"
      struct f_inst * f1;
#line 1426 "filter/f-inst.c"
      struct f_inst * f2;
#line 1431 "filter/f-inst.c"
    } i_FI_CLIST_DELETE_CLIST;
#line 1442 "filter/f-inst.c"
 /* Instruction structure for config for FI_CLIST_DELETE_SET */
#line 1442
    struct {
#line 1432 "filter/f-inst.c"
      struct f_inst * f1;
#line 1433 "filter/f-inst.c"
      struct f_inst * f2;
#line 1442 "filter/f-inst.c"
    } i_FI_CLIST_DELETE_SET;
#line 1449 "filter/f-inst.c"
 /* Instruction structure for config for FI_ECLIST_DELETE_EC */
#line 1449
    struct {
#line 1443 "filter/f-inst.c"
      struct f_inst * f1;
#line 1444 "filter/f-inst.c"
      struct f_inst * f2;
#line 1449 "filter/f-inst.c"
    } i_FI_ECLIST_DELETE_EC;
#line 1456 "filter/f-inst.c"
 /* Instruction structure for config for FI_ECLIST_DELETE_ECLIST */
#line 1456
    struct {
#line 1450 "filter/f-inst.c"
      struct f_inst * f1;
#line 1451 "filter/f-inst.c"
      struct f_inst * f2;
#line 1456 "filter/f-inst.c"
    } i_FI_ECLIST_DELETE_ECLIST;
#line 1467 "filter/f-inst.c"
 /* Instruction structure for config for FI_ECLIST_DELETE_SET */
#line 1467
    struct {
#line 1457 "filter/f-inst.c"
      struct f_inst * f1;
#line 1458 "filter/f-inst.c"
      struct f_inst * f2;
#line 1467 "filter/f-inst.c"
    } i_FI_ECLIST_DELETE_SET;
#line 1474 "filter/f-inst.c"
 /* Instruction structure for config for FI_LCLIST_DELETE_LC */
#line 1474
    struct {
#line 1468 "filter/f-inst.c"
      struct f_inst * f1;
#line 1469 "filter/f-inst.c"
      struct f_inst * f2;
#line 1474 "filter/f-inst.c"
    } i_FI_LCLIST_DELETE_LC;
#line 1481 "filter/f-inst.c"
 /* Instruction structure for config for FI_LCLIST_DELETE_LCLIST */
#line 1481
    struct {
#line 1475 "filter/f-inst.c"
      struct f_inst * f1;
#line 1476 "filter/f-inst.c"
      struct f_inst * f2;
#line 1481 "filter/f-inst.c"
    } i_FI_LCLIST_DELETE_LCLIST;
#line 1492 "filter/f-inst.c"
 /* Instruction structure for config for FI_LCLIST_DELETE_SET */
#line 1492
    struct {
#line 1482 "filter/f-inst.c"
      struct f_inst * f1;
#line 1483 "filter/f-inst.c"
      struct f_inst * f2;
#line 1492 "filter/f-inst.c"
    } i_FI_LCLIST_DELETE_SET;
#line 1503 "filter/f-inst.c"
 /* Instruction structure for config for FI_PATH_FILTER_SET */
#line 1503
    struct {
#line 1493 "filter/f-inst.c"
      struct f_inst * f1;
#line 1494 "filter/f-inst.c"
      struct f_inst * f2;
#line 1503 "filter/f-inst.c"
    } i_FI_PATH_FILTER_SET;
#line 1510 "filter/f-inst.c"
 /* Instruction structure for config for FI_CLIST_FILTER_CLIST */
#line 1510
    struct {
#line 1504 "filter/f-inst.c"
      struct f_inst * f1;
#line 1505 "filter/f-inst.c"
      struct f_inst * f2;
#line 1510 "filter/f-inst.c"
    } i_FI_CLIST_FILTER_CLIST;
#line 1521 "filter/f-inst.c"
 /* Instruction structure for config for FI_CLIST_FILTER_SET */
#line 1521
    struct {
#line 1511 "filter/f-inst.c"
      struct f_inst * f1;
#line 1512 "filter/f-inst.c"
      struct f_inst * f2;
#line 1521 "filter/f-inst.c"
    } i_FI_CLIST_FILTER_SET;
#line 1528 "filter/f-inst.c"
 /* Instruction structure for config for FI_ECLIST_FILTER_ECLIST */
#line 1528
    struct {
#line 1522 "filter/f-inst.c"
      struct f_inst * f1;
#line 1523 "filter/f-inst.c"
      struct f_inst * f2;
#line 1528 "filter/f-inst.c"
    } i_FI_ECLIST_FILTER_ECLIST;
#line 1539 "filter/f-inst.c"
 /* Instruction structure for config for FI_ECLIST_FILTER_SET */
#line 1539
    struct {
#line 1529 "filter/f-inst.c"
      struct f_inst * f1;
#line 1530 "filter/f-inst.c"
      struct f_inst * f2;
#line 1539 "filter/f-inst.c"
    } i_FI_ECLIST_FILTER_SET;
#line 1546 "filter/f-inst.c"
 /* Instruction structure for config for FI_LCLIST_FILTER_LCLIST */
#line 1546
    struct {
#line 1540 "filter/f-inst.c"
      struct f_inst * f1;
#line 1541 "filter/f-inst.c"
      struct f_inst * f2;
#line 1546 "filter/f-inst.c"
    } i_FI_LCLIST_FILTER_LCLIST;
#line 1557 "filter/f-inst.c"
 /* Instruction structure for config for FI_LCLIST_FILTER_SET */
#line 1557
    struct {
#line 1547 "filter/f-inst.c"
      struct f_inst * f1;
#line 1548 "filter/f-inst.c"
      struct f_inst * f2;
#line 1557 "filter/f-inst.c"
    } i_FI_LCLIST_FILTER_SET;
#line 1587 "filter/f-inst.c"
 /* Instruction structure for config for FI_ROA_CHECK_IMPLICIT */
#line 1587
    struct {
#line 1559 "filter/f-inst.c"
      struct rtable_config * rtc;
#line 1587 "filter/f-inst.c"
    } i_FI_ROA_CHECK_IMPLICIT;
#line 1609 "filter/f-inst.c"
 /* Instruction structure for config for FI_ROA_CHECK_EXPLICIT */
#line 1609
    struct {
#line 1589 "filter/f-inst.c"
      struct f_inst * f1;
#line 1590 "filter/f-inst.c"
      struct f_inst * f2;
#line 1591 "filter/f-inst.c"
      struct rtable_config * rtc;
#line 1609 "filter/f-inst.c"
    } i_FI_ROA_CHECK_EXPLICIT;
#line 1625 "filter/f-inst.c"
 /* Instruction structure for config for FI_ASPA_CHECK_EXPLICIT */
#line 1625
    struct {
#line 1611 "filter/f-inst.c"
      struct f_inst * f1;
#line 1612 "filter/f-inst.c"
      struct f_inst * f2;
#line 1613 "filter/f-inst.c"
      struct rtable_config * rtc;
#line 1625 "filter/f-inst.c"
    } i_FI_ASPA_CHECK_EXPLICIT;
#line 1640 "filter/f-inst.c"
 /* Instruction structure for config for FI_FROM_HEX */
#line 1640
    struct {
#line 1626 "filter/f-inst.c"
      struct f_inst * f1;
#line 1640 "filter/f-inst.c"
    } i_FI_FROM_HEX;
#line 1645 "filter/f-inst.c"
 /* Instruction structure for config for FI_FORMAT */
#line 1645
    struct {
#line 1641 "filter/f-inst.c"
      struct f_inst * f1;
#line 1645 "filter/f-inst.c"
    } i_FI_FORMAT;
#line 825 "filter/decl.m4"
 /* Instruction structure for config for FI_ASSERT */
#line 825
    struct {
#line 1647 "filter/f-inst.c"
      struct f_inst * f1;
#line 1649 "filter/f-inst.c"
      char * s;
#line 825 "filter/decl.m4"
    } i_FI_ASSERT;
#line 795 "filter/decl.m4"
  };
};

/* Filter line item */
struct f_line_item {
  enum f_instruction_code fi_code;	/* What to do */
  enum f_instruction_flags flags;	/* Flags, instruction-specific */
  uint lineno;				/* Where */
  union {
#line 291 "filter/f-inst.c"
 /* Instruction structure for interpreter for FI_ADD */
#line 291
    struct {
#line 291
    } i_FI_ADD;
#line 296 "filter/f-inst.c"
 /* Instruction structure for interpreter for FI_SUBTRACT */
#line 296
    struct {
#line 296
    } i_FI_SUBTRACT;
#line 301 "filter/f-inst.c"
 /* Instruction structure for interpreter for FI_MULTIPLY */
#line 301
    struct {
#line 301
    } i_FI_MULTIPLY;
#line 307 "filter/f-inst.c"
 /* Instruction structure for interpreter for FI_DIVIDE */
#line 307
    struct {
#line 307
    } i_FI_DIVIDE;
#line 317 "filter/f-inst.c"
 /* Instruction structure for interpreter for FI_AND */
#line 317
    struct {
#line 313 "filter/f-inst.c"
      const struct f_line * fl2;
#line 317 "filter/f-inst.c"
    } i_FI_AND;
#line 328 "filter/f-inst.c"
 /* Instruction structure for interpreter for FI_OR */
#line 328
    struct {
#line 323 "filter/f-inst.c"
      const struct f_line * fl2;
#line 328 "filter/f-inst.c"
    } i_FI_OR;
#line 338 "filter/f-inst.c"
 /* Instruction structure for interpreter for FI_PAIR_CONSTRUCT */
#line 338
    struct {
#line 338
    } i_FI_PAIR_CONSTRUCT;
#line 378 "filter/f-inst.c"
 /* Instruction structure for interpreter for FI_EC_CONSTRUCT */
#line 378
    struct {
      enum ec_subtype ecs;
#line 378 "filter/f-inst.c"
    } i_FI_EC_CONSTRUCT;
#line 385 "filter/f-inst.c"
 /* Instruction structure for interpreter for FI_LC_CONSTRUCT */
#line 385
    struct {
#line 385
    } i_FI_LC_CONSTRUCT;
#line 435 "filter/f-inst.c"
 /* Instruction structure for interpreter for FI_PATHMASK_CONSTRUCT */
#line 435
    struct {
#line 386 "filter/f-inst.c"
      uint varcount;
#line 435 "filter/f-inst.c"
    } i_FI_PATHMASK_CONSTRUCT;
#line 442 "filter/f-inst.c"
 /* Instruction structure for interpreter for FI_NEQ */
#line 442
    struct {
#line 442
    } i_FI_NEQ;
#line 449 "filter/f-inst.c"
 /* Instruction structure for interpreter for FI_EQ */
#line 449
    struct {
#line 449
    } i_FI_EQ;
#line 460 "filter/f-inst.c"
 /* Instruction structure for interpreter for FI_LT */
#line 460
    struct {
#line 460
    } i_FI_LT;
#line 471 "filter/f-inst.c"
 /* Instruction structure for interpreter for FI_LTE */
#line 471
    struct {
#line 471
    } i_FI_LTE;
#line 476 "filter/f-inst.c"
 /* Instruction structure for interpreter for FI_NOT */
#line 476
    struct {
#line 476
    } i_FI_NOT;
#line 485 "filter/f-inst.c"
 /* Instruction structure for interpreter for FI_MATCH */
#line 485
    struct {
#line 485
    } i_FI_MATCH;
#line 494 "filter/f-inst.c"
 /* Instruction structure for interpreter for FI_NOT_MATCH */
#line 494
    struct {
#line 494
    } i_FI_NOT_MATCH;
#line 499 "filter/f-inst.c"
 /* Instruction structure for interpreter for FI_DEFINED */
#line 499
    struct {
#line 499
    } i_FI_DEFINED;
#line 500 "filter/f-inst.c"
 /* Instruction structure for interpreter for FI_METHOD__T_NET__type */
#line 500
    struct {
#line 500
    } i_FI_METHOD__T_NET__type;
#line 503 "filter/f-inst.c"
 /* Instruction structure for interpreter for FI_METHOD__T_IP__is_v4 */
#line 503
    struct {
#line 503
    } i_FI_METHOD__T_IP__is_v4;
#line 516 "filter/f-inst.c"
 /* Instruction structure for interpreter for FI_VAR_INIT */
#line 516
    struct {
      struct symbol * sym;
#line 516 "filter/f-inst.c"
    } i_FI_VAR_INIT;
#line 527 "filter/f-inst.c"
 /* Instruction structure for interpreter for FI_VAR_INIT0 */
#line 527
    struct {
      struct symbol * sym;
#line 527 "filter/f-inst.c"
    } i_FI_VAR_INIT0;
#line 536 "filter/f-inst.c"
 /* Instruction structure for interpreter for FI_VAR_SET */
#line 536
    struct {
      struct symbol * sym;
#line 536 "filter/f-inst.c"
    } i_FI_VAR_SET;
#line 543 "filter/f-inst.c"
 /* Instruction structure for interpreter for FI_VAR_GET */
#line 543
    struct {
      struct symbol * sym;
#line 543 "filter/f-inst.c"
    } i_FI_VAR_GET;
#line 556 "filter/f-inst.c"
 /* Instruction structure for interpreter for FI_CONSTANT */
#line 556
    struct {
      struct f_val val;
#line 556 "filter/f-inst.c"
    } i_FI_CONSTANT;
#line 557 "filter/f-inst.c"
 /* Instruction structure for interpreter for FI_METHOD__T_PATH__empty */
#line 557
    struct {
#line 557
    } i_FI_METHOD__T_PATH__empty;
#line 558 "filter/f-inst.c"
 /* Instruction structure for interpreter for FI_METHOD__T_CLIST__empty */
#line 558
    struct {
#line 558
    } i_FI_METHOD__T_CLIST__empty;
#line 559 "filter/f-inst.c"
 /* Instruction structure for interpreter for FI_METHOD__T_ECLIST__empty */
#line 559
    struct {
#line 559
    } i_FI_METHOD__T_ECLIST__empty;
#line 562 "filter/f-inst.c"
 /* Instruction structure for interpreter for FI_METHOD__T_LCLIST__empty */
#line 562
    struct {
#line 562
    } i_FI_METHOD__T_LCLIST__empty;
#line 584 "filter/f-inst.c"
 /* Instruction structure for interpreter for FI_FOR_LOOP_START */
#line 584
    struct {
      struct symbol * sym;
#line 584 "filter/f-inst.c"
    } i_FI_FOR_LOOP_START;
#line 593 "filter/f-inst.c"
 /* Instruction structure for interpreter for FI_PATH_FOR_NEXT */
#line 593
    struct {
#line 588 "filter/f-inst.c"
      const struct f_line * fl2;
#line 593 "filter/f-inst.c"
    } i_FI_PATH_FOR_NEXT;
#line 602 "filter/f-inst.c"
 /* Instruction structure for interpreter for FI_CLIST_FOR_NEXT */
#line 602
    struct {
#line 597 "filter/f-inst.c"
      const struct f_line * fl2;
#line 602 "filter/f-inst.c"
    } i_FI_CLIST_FOR_NEXT;
#line 611 "filter/f-inst.c"
 /* Instruction structure for interpreter for FI_ECLIST_FOR_NEXT */
#line 611
    struct {
#line 606 "filter/f-inst.c"
      const struct f_line * fl2;
#line 611 "filter/f-inst.c"
    } i_FI_ECLIST_FOR_NEXT;
#line 620 "filter/f-inst.c"
 /* Instruction structure for interpreter for FI_LCLIST_FOR_NEXT */
#line 620
    struct {
#line 615 "filter/f-inst.c"
      const struct f_line * fl2;
#line 620 "filter/f-inst.c"
    } i_FI_LCLIST_FOR_NEXT;
#line 636 "filter/f-inst.c"
 /* Instruction structure for interpreter for FI_ROUTES_BLOCK_FOR_NEXT */
#line 636
    struct {
#line 630 "filter/f-inst.c"
      const struct f_line * fl2;
#line 636 "filter/f-inst.c"
    } i_FI_ROUTES_BLOCK_FOR_NEXT;
#line 644 "filter/f-inst.c"
 /* Instruction structure for interpreter for FI_CONDITION */
#line 644
    struct {
#line 639 "filter/f-inst.c"
      const struct f_line * fl2;
#line 641 "filter/f-inst.c"
      const struct f_line * fl3;
#line 644 "filter/f-inst.c"
    } i_FI_CONDITION;
#line 652 "filter/f-inst.c"
 /* Instruction structure for interpreter for FI_PRINT */
#line 652
    struct {
#line 652
    } i_FI_PRINT;
#line 659 "filter/f-inst.c"
 /* Instruction structure for interpreter for FI_FLUSH */
#line 659
    struct {
#line 659
    } i_FI_FLUSH;
#line 673 "filter/f-inst.c"
 /* Instruction structure for interpreter for FI_DIE */
#line 673
    struct {
      enum filter_return fret;
#line 673 "filter/f-inst.c"
    } i_FI_DIE;
#line 713 "filter/f-inst.c"
 /* Instruction structure for interpreter for FI_RTA_GET */
#line 713
    struct {
      struct f_static_attr sa;
#line 713 "filter/f-inst.c"
    } i_FI_RTA_GET;
#line 858 "filter/f-inst.c"
 /* Instruction structure for interpreter for FI_RTA_SET */
#line 858
    struct {
      struct f_static_attr sa;
#line 858 "filter/f-inst.c"
    } i_FI_RTA_SET;
#line 913 "filter/f-inst.c"
 /* Instruction structure for interpreter for FI_EA_GET */
#line 913
    struct {
      struct f_dynamic_attr da;
#line 913 "filter/f-inst.c"
    } i_FI_EA_GET;
#line 989 "filter/f-inst.c"
 /* Instruction structure for interpreter for FI_EA_SET */
#line 989
    struct {
      struct f_dynamic_attr da;
#line 989 "filter/f-inst.c"
    } i_FI_EA_SET;
#line 999 "filter/f-inst.c"
 /* Instruction structure for interpreter for FI_EA_UNSET */
#line 999
    struct {
      struct f_dynamic_attr da;
#line 999 "filter/f-inst.c"
    } i_FI_EA_UNSET;
#line 1000 "filter/f-inst.c"
 /* Instruction structure for interpreter for FI_METHOD__T_NET__len */
#line 1000
    struct {
#line 1000
    } i_FI_METHOD__T_NET__len;
#line 1001 "filter/f-inst.c"
 /* Instruction structure for interpreter for FI_METHOD__T_PATH__len */
#line 1001
    struct {
#line 1001
    } i_FI_METHOD__T_PATH__len;
#line 1002 "filter/f-inst.c"
 /* Instruction structure for interpreter for FI_METHOD__T_CLIST__len */
#line 1002
    struct {
#line 1002
    } i_FI_METHOD__T_CLIST__len;
#line 1003 "filter/f-inst.c"
 /* Instruction structure for interpreter for FI_METHOD__T_ECLIST__len */
#line 1003
    struct {
#line 1003
    } i_FI_METHOD__T_ECLIST__len;
#line 1005 "filter/f-inst.c"
 /* Instruction structure for interpreter for FI_METHOD__T_LCLIST__len */
#line 1005
    struct {
#line 1005
    } i_FI_METHOD__T_LCLIST__len;
#line 1041 "filter/f-inst.c"
 /* Instruction structure for interpreter for FI_NET_SRC */
#line 1041
    struct {
#line 1041
    } i_FI_NET_SRC;
#line 1078 "filter/f-inst.c"
 /* Instruction structure for interpreter for FI_NET_DST */
#line 1078
    struct {
#line 1078
    } i_FI_NET_DST;
#line 1088 "filter/f-inst.c"
 /* Instruction structure for interpreter for FI_METHOD__T_NET__maxlen */
#line 1088
    struct {
#line 1088
    } i_FI_METHOD__T_NET__maxlen;
#line 1098 "filter/f-inst.c"
 /* Instruction structure for interpreter for FI_METHOD__T_NET__asn */
#line 1098
    struct {
#line 1098
    } i_FI_METHOD__T_NET__asn;
#line 1100 "filter/f-inst.c"
 /* Instruction structure for interpreter for FI_METHOD__T_NET__ip */
#line 1100
    struct {
#line 1100
    } i_FI_METHOD__T_NET__ip;
#line 1109 "filter/f-inst.c"
 /* Instruction structure for interpreter for FI_ROUTE_DISTINGUISHER */
#line 1109
    struct {
#line 1109
    } i_FI_ROUTE_DISTINGUISHER;
#line 1112 "filter/f-inst.c"
 /* Instruction structure for interpreter for FI_METHOD__T_PATH__first */
#line 1112
    struct {
#line 1112
    } i_FI_METHOD__T_PATH__first;
#line 1115 "filter/f-inst.c"
 /* Instruction structure for interpreter for FI_METHOD__T_PATH__last */
#line 1115
    struct {
#line 1115
    } i_FI_METHOD__T_PATH__last;
#line 1118 "filter/f-inst.c"
 /* Instruction structure for interpreter for FI_METHOD__T_PATH__last_nonaggregated */
#line 1118
    struct {
#line 1118
    } i_FI_METHOD__T_PATH__last_nonaggregated;
#line 1121 "filter/f-inst.c"
 /* Instruction structure for interpreter for FI_METHOD__T_PAIR__asn */
#line 1121
    struct {
#line 1121
    } i_FI_METHOD__T_PAIR__asn;
#line 1124 "filter/f-inst.c"
 /* Instruction structure for interpreter for FI_METHOD__T_PAIR__data */
#line 1124
    struct {
#line 1124
    } i_FI_METHOD__T_PAIR__data;
#line 1127 "filter/f-inst.c"
 /* Instruction structure for interpreter for FI_METHOD__T_LC__asn */
#line 1127
    struct {
#line 1127
    } i_FI_METHOD__T_LC__asn;
#line 1130 "filter/f-inst.c"
 /* Instruction structure for interpreter for FI_METHOD__T_LC__data1 */
#line 1130
    struct {
#line 1130
    } i_FI_METHOD__T_LC__data1;
#line 1133 "filter/f-inst.c"
 /* Instruction structure for interpreter for FI_METHOD__T_LC__data2 */
#line 1133
    struct {
#line 1133
    } i_FI_METHOD__T_LC__data2;
#line 1136 "filter/f-inst.c"
 /* Instruction structure for interpreter for FI_METHOD__T_CLIST__min */
#line 1136
    struct {
#line 1136
    } i_FI_METHOD__T_CLIST__min;
#line 1139 "filter/f-inst.c"
 /* Instruction structure for interpreter for FI_METHOD__T_CLIST__max */
#line 1139
    struct {
#line 1139
    } i_FI_METHOD__T_CLIST__max;
#line 1142 "filter/f-inst.c"
 /* Instruction structure for interpreter for FI_METHOD__T_ECLIST__min */
#line 1142
    struct {
#line 1142
    } i_FI_METHOD__T_ECLIST__min;
#line 1145 "filter/f-inst.c"
 /* Instruction structure for interpreter for FI_METHOD__T_ECLIST__max */
#line 1145
    struct {
#line 1145
    } i_FI_METHOD__T_ECLIST__max;
#line 1148 "filter/f-inst.c"
 /* Instruction structure for interpreter for FI_METHOD__T_LCLIST__min */
#line 1148
    struct {
#line 1148
    } i_FI_METHOD__T_LCLIST__min;
#line 1150 "filter/f-inst.c"
 /* Instruction structure for interpreter for FI_METHOD__T_LCLIST__max */
#line 1150
    struct {
#line 1150
    } i_FI_METHOD__T_LCLIST__max;
#line 1176 "filter/f-inst.c"
 /* Instruction structure for interpreter for FI_RETURN */
#line 1176
    struct {
#line 1176
    } i_FI_RETURN;
#line 1235 "filter/f-inst.c"
 /* Instruction structure for interpreter for FI_CALL */
#line 1235
    struct {
#line 1178 "filter/f-inst.c"
      uint varcount;
      struct symbol * sym;
#line 1235 "filter/f-inst.c"
    } i_FI_CALL;
#line 1240 "filter/f-inst.c"
 /* Instruction structure for interpreter for FI_DROP_RESULT */
#line 1240
    struct {
#line 1240
    } i_FI_DROP_RESULT;
#line 1281 "filter/f-inst.c"
 /* Instruction structure for interpreter for FI_SWITCH */
#line 1281
    struct {
      struct f_tree * tree;
#line 1281 "filter/f-inst.c"
    } i_FI_SWITCH;
#line 1290 "filter/f-inst.c"
 /* Instruction structure for interpreter for FI_IP_MASK */
#line 1290
    struct {
#line 1290
    } i_FI_IP_MASK;
#line 1298 "filter/f-inst.c"
 /* Instruction structure for interpreter for FI_PATH_PREPEND */
#line 1298
    struct {
#line 1298
    } i_FI_PATH_PREPEND;
#line 1306 "filter/f-inst.c"
 /* Instruction structure for interpreter for FI_CLIST_ADD_PAIR */
#line 1306
    struct {
#line 1306
    } i_FI_CLIST_ADD_PAIR;
#line 1313 "filter/f-inst.c"
 /* Instruction structure for interpreter for FI_CLIST_ADD_INT */
#line 1313
    struct {
#line 1313
    } i_FI_CLIST_ADD_INT;
#line 1327 "filter/f-inst.c"
 /* Instruction structure for interpreter for FI_CLIST_ADD_IP */
#line 1327
    struct {
#line 1327
    } i_FI_CLIST_ADD_IP;
#line 1334 "filter/f-inst.c"
 /* Instruction structure for interpreter for FI_CLIST_ADD_QUAD */
#line 1334
    struct {
#line 1334
    } i_FI_CLIST_ADD_QUAD;
#line 1341 "filter/f-inst.c"
 /* Instruction structure for interpreter for FI_CLIST_ADD_CLIST */
#line 1341
    struct {
#line 1341
    } i_FI_CLIST_ADD_CLIST;
#line 1348 "filter/f-inst.c"
 /* Instruction structure for interpreter for FI_ECLIST_ADD_EC */
#line 1348
    struct {
#line 1348
    } i_FI_ECLIST_ADD_EC;
#line 1355 "filter/f-inst.c"
 /* Instruction structure for interpreter for FI_ECLIST_ADD_ECLIST */
#line 1355
    struct {
#line 1355
    } i_FI_ECLIST_ADD_ECLIST;
#line 1362 "filter/f-inst.c"
 /* Instruction structure for interpreter for FI_LCLIST_ADD_LC */
#line 1362
    struct {
#line 1362
    } i_FI_LCLIST_ADD_LC;
#line 1369 "filter/f-inst.c"
 /* Instruction structure for interpreter for FI_LCLIST_ADD_LCLIST */
#line 1369
    struct {
#line 1369
    } i_FI_LCLIST_ADD_LCLIST;
#line 1376 "filter/f-inst.c"
 /* Instruction structure for interpreter for FI_PATH_DELETE_INT */
#line 1376
    struct {
#line 1376
    } i_FI_PATH_DELETE_INT;
#line 1388 "filter/f-inst.c"
 /* Instruction structure for interpreter for FI_PATH_DELETE_SET */
#line 1388
    struct {
#line 1388
    } i_FI_PATH_DELETE_SET;
#line 1396 "filter/f-inst.c"
 /* Instruction structure for interpreter for FI_CLIST_DELETE_PAIR */
#line 1396
    struct {
#line 1396
    } i_FI_CLIST_DELETE_PAIR;
#line 1403 "filter/f-inst.c"
 /* Instruction structure for interpreter for FI_CLIST_DELETE_INT */
#line 1403
    struct {
#line 1403
    } i_FI_CLIST_DELETE_INT;
#line 1417 "filter/f-inst.c"
 /* Instruction structure for interpreter for FI_CLIST_DELETE_IP */
#line 1417
    struct {
#line 1417
    } i_FI_CLIST_DELETE_IP;
#line 1424 "filter/f-inst.c"
 /* Instruction structure for interpreter for FI_CLIST_DELETE_QUAD */
#line 1424
    struct {
#line 1424
    } i_FI_CLIST_DELETE_QUAD;
#line 1431 "filter/f-inst.c"
 /* Instruction structure for interpreter for FI_CLIST_DELETE_CLIST */
#line 1431
    struct {
#line 1431
    } i_FI_CLIST_DELETE_CLIST;
#line 1442 "filter/f-inst.c"
 /* Instruction structure for interpreter for FI_CLIST_DELETE_SET */
#line 1442
    struct {
#line 1442
    } i_FI_CLIST_DELETE_SET;
#line 1449 "filter/f-inst.c"
 /* Instruction structure for interpreter for FI_ECLIST_DELETE_EC */
#line 1449
    struct {
#line 1449
    } i_FI_ECLIST_DELETE_EC;
#line 1456 "filter/f-inst.c"
 /* Instruction structure for interpreter for FI_ECLIST_DELETE_ECLIST */
#line 1456
    struct {
#line 1456
    } i_FI_ECLIST_DELETE_ECLIST;
#line 1467 "filter/f-inst.c"
 /* Instruction structure for interpreter for FI_ECLIST_DELETE_SET */
#line 1467
    struct {
#line 1467
    } i_FI_ECLIST_DELETE_SET;
#line 1474 "filter/f-inst.c"
 /* Instruction structure for interpreter for FI_LCLIST_DELETE_LC */
#line 1474
    struct {
#line 1474
    } i_FI_LCLIST_DELETE_LC;
#line 1481 "filter/f-inst.c"
 /* Instruction structure for interpreter for FI_LCLIST_DELETE_LCLIST */
#line 1481
    struct {
#line 1481
    } i_FI_LCLIST_DELETE_LCLIST;
#line 1492 "filter/f-inst.c"
 /* Instruction structure for interpreter for FI_LCLIST_DELETE_SET */
#line 1492
    struct {
#line 1492
    } i_FI_LCLIST_DELETE_SET;
#line 1503 "filter/f-inst.c"
 /* Instruction structure for interpreter for FI_PATH_FILTER_SET */
#line 1503
    struct {
#line 1503
    } i_FI_PATH_FILTER_SET;
#line 1510 "filter/f-inst.c"
 /* Instruction structure for interpreter for FI_CLIST_FILTER_CLIST */
#line 1510
    struct {
#line 1510
    } i_FI_CLIST_FILTER_CLIST;
#line 1521 "filter/f-inst.c"
 /* Instruction structure for interpreter for FI_CLIST_FILTER_SET */
#line 1521
    struct {
#line 1521
    } i_FI_CLIST_FILTER_SET;
#line 1528 "filter/f-inst.c"
 /* Instruction structure for interpreter for FI_ECLIST_FILTER_ECLIST */
#line 1528
    struct {
#line 1528
    } i_FI_ECLIST_FILTER_ECLIST;
#line 1539 "filter/f-inst.c"
 /* Instruction structure for interpreter for FI_ECLIST_FILTER_SET */
#line 1539
    struct {
#line 1539
    } i_FI_ECLIST_FILTER_SET;
#line 1546 "filter/f-inst.c"
 /* Instruction structure for interpreter for FI_LCLIST_FILTER_LCLIST */
#line 1546
    struct {
#line 1546
    } i_FI_LCLIST_FILTER_LCLIST;
#line 1557 "filter/f-inst.c"
 /* Instruction structure for interpreter for FI_LCLIST_FILTER_SET */
#line 1557
    struct {
#line 1557
    } i_FI_LCLIST_FILTER_SET;
#line 1587 "filter/f-inst.c"
 /* Instruction structure for interpreter for FI_ROA_CHECK_IMPLICIT */
#line 1587
    struct {
      struct rtable_config * rtc;
#line 1587 "filter/f-inst.c"
    } i_FI_ROA_CHECK_IMPLICIT;
#line 1609 "filter/f-inst.c"
 /* Instruction structure for interpreter for FI_ROA_CHECK_EXPLICIT */
#line 1609
    struct {
      struct rtable_config * rtc;
#line 1609 "filter/f-inst.c"
    } i_FI_ROA_CHECK_EXPLICIT;
#line 1625 "filter/f-inst.c"
 /* Instruction structure for interpreter for FI_ASPA_CHECK_EXPLICIT */
#line 1625
    struct {
      struct rtable_config * rtc;
#line 1625 "filter/f-inst.c"
    } i_FI_ASPA_CHECK_EXPLICIT;
#line 1640 "filter/f-inst.c"
 /* Instruction structure for interpreter for FI_FROM_HEX */
#line 1640
    struct {
#line 1640
    } i_FI_FROM_HEX;
#line 1645 "filter/f-inst.c"
 /* Instruction structure for interpreter for FI_FORMAT */
#line 1645
    struct {
#line 1645
    } i_FI_FORMAT;
#line 825 "filter/decl.m4"
 /* Instruction structure for interpreter for FI_ASSERT */
#line 825
    struct {
      char * s;
#line 825 "filter/decl.m4"
    } i_FI_ASSERT;
#line 805 "filter/decl.m4"
  };
};

/* Instruction constructors */
#line 291 "filter/f-inst.c"
 /* Constructor for FI_ADD */
#line 291
struct f_inst *
#line 287 "filter/f-inst.c"
NONNULL(2)
#line 288 "filter/f-inst.c"
NONNULL(3)
#line 291 "filter/f-inst.c"
f_new_inst_FI_ADD(enum f_instruction_code fi_code
#line 287 "filter/f-inst.c"
  , struct f_inst * f1
#line 288 "filter/f-inst.c"
  , struct f_inst * f2
#line 291 "filter/f-inst.c"
);
#line 291

#line 296 "filter/f-inst.c"
 /* Constructor for FI_SUBTRACT */
#line 296
struct f_inst *
#line 292 "filter/f-inst.c"
NONNULL(2)
#line 293 "filter/f-inst.c"
NONNULL(3)
#line 296 "filter/f-inst.c"
f_new_inst_FI_SUBTRACT(enum f_instruction_code fi_code
#line 292 "filter/f-inst.c"
  , struct f_inst * f1
#line 293 "filter/f-inst.c"
  , struct f_inst * f2
#line 296 "filter/f-inst.c"
);
#line 296

#line 301 "filter/f-inst.c"
 /* Constructor for FI_MULTIPLY */
#line 301
struct f_inst *
#line 297 "filter/f-inst.c"
NONNULL(2)
#line 298 "filter/f-inst.c"
NONNULL(3)
#line 301 "filter/f-inst.c"
f_new_inst_FI_MULTIPLY(enum f_instruction_code fi_code
#line 297 "filter/f-inst.c"
  , struct f_inst * f1
#line 298 "filter/f-inst.c"
  , struct f_inst * f2
#line 301 "filter/f-inst.c"
);
#line 301

#line 307 "filter/f-inst.c"
 /* Constructor for FI_DIVIDE */
#line 307
struct f_inst *
#line 302 "filter/f-inst.c"
NONNULL(2)
#line 303 "filter/f-inst.c"
NONNULL(3)
#line 307 "filter/f-inst.c"
f_new_inst_FI_DIVIDE(enum f_instruction_code fi_code
#line 302 "filter/f-inst.c"
  , struct f_inst * f1
#line 303 "filter/f-inst.c"
  , struct f_inst * f2
#line 307 "filter/f-inst.c"
);
#line 307

#line 317 "filter/f-inst.c"
 /* Constructor for FI_AND */
#line 317
struct f_inst *
#line 308 "filter/f-inst.c"
NONNULL(2)
#line 317 "filter/f-inst.c"
f_new_inst_FI_AND(enum f_instruction_code fi_code
#line 308 "filter/f-inst.c"
  , struct f_inst * f1
#line 313 "filter/f-inst.c"
  , struct f_inst * f2
#line 317 "filter/f-inst.c"
);
#line 317

#line 328 "filter/f-inst.c"
 /* Constructor for FI_OR */
#line 328
struct f_inst *
#line 318 "filter/f-inst.c"
NONNULL(2)
#line 328 "filter/f-inst.c"
f_new_inst_FI_OR(enum f_instruction_code fi_code
#line 318 "filter/f-inst.c"
  , struct f_inst * f1
#line 323 "filter/f-inst.c"
  , struct f_inst * f2
#line 328 "filter/f-inst.c"
);
#line 328

#line 338 "filter/f-inst.c"
 /* Constructor for FI_PAIR_CONSTRUCT */
#line 338
struct f_inst *
#line 329 "filter/f-inst.c"
NONNULL(2)
#line 330 "filter/f-inst.c"
NONNULL(3)
#line 338 "filter/f-inst.c"
f_new_inst_FI_PAIR_CONSTRUCT(enum f_instruction_code fi_code
#line 329 "filter/f-inst.c"
  , struct f_inst * f1
#line 330 "filter/f-inst.c"
  , struct f_inst * f2
#line 338 "filter/f-inst.c"
);
#line 338

#line 378 "filter/f-inst.c"
 /* Constructor for FI_EC_CONSTRUCT */
#line 378
struct f_inst *
#line 339 "filter/f-inst.c"
NONNULL(2)
#line 340 "filter/f-inst.c"
NONNULL(3)
#line 378 "filter/f-inst.c"
f_new_inst_FI_EC_CONSTRUCT(enum f_instruction_code fi_code
#line 339 "filter/f-inst.c"
  , struct f_inst * f1
#line 340 "filter/f-inst.c"
  , struct f_inst * f2
#line 342 "filter/f-inst.c"
  , enum ec_subtype ecs
#line 378 "filter/f-inst.c"
);
#line 378

#line 385 "filter/f-inst.c"
 /* Constructor for FI_LC_CONSTRUCT */
#line 385
struct f_inst *
#line 379 "filter/f-inst.c"
NONNULL(2)
#line 380 "filter/f-inst.c"
NONNULL(3)
#line 381 "filter/f-inst.c"
NONNULL(4)
#line 385 "filter/f-inst.c"
f_new_inst_FI_LC_CONSTRUCT(enum f_instruction_code fi_code
#line 379 "filter/f-inst.c"
  , struct f_inst * f1
#line 380 "filter/f-inst.c"
  , struct f_inst * f2
#line 381 "filter/f-inst.c"
  , struct f_inst * f3
#line 385 "filter/f-inst.c"
);
#line 385

#line 435 "filter/f-inst.c"
 /* Constructor for FI_PATHMASK_CONSTRUCT */
#line 435
struct f_inst *
#line 435
f_new_inst_FI_PATHMASK_CONSTRUCT(enum f_instruction_code fi_code
#line 386 "filter/f-inst.c"
  , struct f_inst * fvar
#line 435 "filter/f-inst.c"
);
#line 435

#line 442 "filter/f-inst.c"
 /* Constructor for FI_NEQ */
#line 442
struct f_inst *
#line 436 "filter/f-inst.c"
NONNULL(2)
#line 437 "filter/f-inst.c"
NONNULL(3)
#line 442 "filter/f-inst.c"
f_new_inst_FI_NEQ(enum f_instruction_code fi_code
#line 436 "filter/f-inst.c"
  , struct f_inst * f1
#line 437 "filter/f-inst.c"
  , struct f_inst * f2
#line 442 "filter/f-inst.c"
);
#line 442

#line 449 "filter/f-inst.c"
 /* Constructor for FI_EQ */
#line 449
struct f_inst *
#line 443 "filter/f-inst.c"
NONNULL(2)
#line 444 "filter/f-inst.c"
NONNULL(3)
#line 449 "filter/f-inst.c"
f_new_inst_FI_EQ(enum f_instruction_code fi_code
#line 443 "filter/f-inst.c"
  , struct f_inst * f1
#line 444 "filter/f-inst.c"
  , struct f_inst * f2
#line 449 "filter/f-inst.c"
);
#line 449

#line 460 "filter/f-inst.c"
 /* Constructor for FI_LT */
#line 460
struct f_inst *
#line 450 "filter/f-inst.c"
NONNULL(2)
#line 451 "filter/f-inst.c"
NONNULL(3)
#line 460 "filter/f-inst.c"
f_new_inst_FI_LT(enum f_instruction_code fi_code
#line 450 "filter/f-inst.c"
  , struct f_inst * f1
#line 451 "filter/f-inst.c"
  , struct f_inst * f2
#line 460 "filter/f-inst.c"
);
#line 460

#line 471 "filter/f-inst.c"
 /* Constructor for FI_LTE */
#line 471
struct f_inst *
#line 461 "filter/f-inst.c"
NONNULL(2)
#line 462 "filter/f-inst.c"
NONNULL(3)
#line 471 "filter/f-inst.c"
f_new_inst_FI_LTE(enum f_instruction_code fi_code
#line 461 "filter/f-inst.c"
  , struct f_inst * f1
#line 462 "filter/f-inst.c"
  , struct f_inst * f2
#line 471 "filter/f-inst.c"
);
#line 471

#line 476 "filter/f-inst.c"
 /* Constructor for FI_NOT */
#line 476
struct f_inst *
#line 472 "filter/f-inst.c"
NONNULL(2)
#line 476 "filter/f-inst.c"
f_new_inst_FI_NOT(enum f_instruction_code fi_code
#line 472 "filter/f-inst.c"
  , struct f_inst * f1
#line 476 "filter/f-inst.c"
);
#line 476

#line 485 "filter/f-inst.c"
 /* Constructor for FI_MATCH */
#line 485
struct f_inst *
#line 477 "filter/f-inst.c"
NONNULL(2)
#line 478 "filter/f-inst.c"
NONNULL(3)
#line 485 "filter/f-inst.c"
f_new_inst_FI_MATCH(enum f_instruction_code fi_code
#line 477 "filter/f-inst.c"
  , struct f_inst * f1
#line 478 "filter/f-inst.c"
  , struct f_inst * f2
#line 485 "filter/f-inst.c"
);
#line 485

#line 494 "filter/f-inst.c"
 /* Constructor for FI_NOT_MATCH */
#line 494
struct f_inst *
#line 486 "filter/f-inst.c"
NONNULL(2)
#line 487 "filter/f-inst.c"
NONNULL(3)
#line 494 "filter/f-inst.c"
f_new_inst_FI_NOT_MATCH(enum f_instruction_code fi_code
#line 486 "filter/f-inst.c"
  , struct f_inst * f1
#line 487 "filter/f-inst.c"
  , struct f_inst * f2
#line 494 "filter/f-inst.c"
);
#line 494

#line 499 "filter/f-inst.c"
 /* Constructor for FI_DEFINED */
#line 499
struct f_inst *
#line 495 "filter/f-inst.c"
NONNULL(2)
#line 499 "filter/f-inst.c"
f_new_inst_FI_DEFINED(enum f_instruction_code fi_code
#line 495 "filter/f-inst.c"
  , struct f_inst * f1
#line 499 "filter/f-inst.c"
);
#line 499

#line 500 "filter/f-inst.c"
 /* Constructor for FI_METHOD__T_NET__type */
#line 500
struct f_inst *
#line 499 "filter/f-inst.c"
NONNULL(2)
#line 500 "filter/f-inst.c"
f_new_inst_FI_METHOD__T_NET__type(enum f_instruction_code fi_code
#line 499 "filter/f-inst.c"
  , struct f_inst * f1
#line 500 "filter/f-inst.c"
);
#line 500

#line 503 "filter/f-inst.c"
 /* Constructor for FI_METHOD__T_IP__is_v4 */
#line 503
struct f_inst *
#line 500 "filter/f-inst.c"
NONNULL(2)
#line 503 "filter/f-inst.c"
f_new_inst_FI_METHOD__T_IP__is_v4(enum f_instruction_code fi_code
#line 500 "filter/f-inst.c"
  , struct f_inst * f1
#line 503 "filter/f-inst.c"
);
#line 503

#line 516 "filter/f-inst.c"
 /* Constructor for FI_VAR_INIT */
#line 516
struct f_inst *
#line 505 "filter/f-inst.c"
NONNULL(2)
#line 516 "filter/f-inst.c"
f_new_inst_FI_VAR_INIT(enum f_instruction_code fi_code
#line 505 "filter/f-inst.c"
  , struct f_inst * f1
#line 506 "filter/f-inst.c"
  , struct symbol * sym
#line 516 "filter/f-inst.c"
);
#line 516

#line 527 "filter/f-inst.c"
 /* Constructor for FI_VAR_INIT0 */
#line 527
struct f_inst *
#line 527
f_new_inst_FI_VAR_INIT0(enum f_instruction_code fi_code
#line 518 "filter/f-inst.c"
  , struct symbol * sym
#line 527 "filter/f-inst.c"
);
#line 527

#line 536 "filter/f-inst.c"
 /* Constructor for FI_VAR_SET */
#line 536
struct f_inst *
#line 529 "filter/f-inst.c"
NONNULL(2)
#line 536 "filter/f-inst.c"
f_new_inst_FI_VAR_SET(enum f_instruction_code fi_code
#line 529 "filter/f-inst.c"
  , struct f_inst * f1
#line 530 "filter/f-inst.c"
  , struct symbol * sym
#line 536 "filter/f-inst.c"
);
#line 536

#line 543 "filter/f-inst.c"
 /* Constructor for FI_VAR_GET */
#line 543
struct f_inst *
#line 543
f_new_inst_FI_VAR_GET(enum f_instruction_code fi_code
#line 537 "filter/f-inst.c"
  , struct symbol * sym
#line 543 "filter/f-inst.c"
);
#line 543

#line 556 "filter/f-inst.c"
 /* Constructor for FI_CONSTANT */
#line 556
struct f_inst *
#line 556
f_new_inst_FI_CONSTANT(enum f_instruction_code fi_code
#line 544 "filter/f-inst.c"
  , struct f_val val
#line 556 "filter/f-inst.c"
);
#line 556

#line 557 "filter/f-inst.c"
 /* Constructor for FI_METHOD__T_PATH__empty */
#line 557
struct f_inst *
#line 556 "filter/f-inst.c"
NONNULL(2)
#line 557 "filter/f-inst.c"
f_new_inst_FI_METHOD__T_PATH__empty(enum f_instruction_code fi_code
#line 556 "filter/f-inst.c"
  , struct f_inst * f1
#line 557 "filter/f-inst.c"
);
#line 557

#line 558 "filter/f-inst.c"
 /* Constructor for FI_METHOD__T_CLIST__empty */
#line 558
struct f_inst *
#line 557 "filter/f-inst.c"
NONNULL(2)
#line 558 "filter/f-inst.c"
f_new_inst_FI_METHOD__T_CLIST__empty(enum f_instruction_code fi_code
#line 557 "filter/f-inst.c"
  , struct f_inst * f1
#line 558 "filter/f-inst.c"
);
#line 558

#line 559 "filter/f-inst.c"
 /* Constructor for FI_METHOD__T_ECLIST__empty */
#line 559
struct f_inst *
#line 558 "filter/f-inst.c"
NONNULL(2)
#line 559 "filter/f-inst.c"
f_new_inst_FI_METHOD__T_ECLIST__empty(enum f_instruction_code fi_code
#line 558 "filter/f-inst.c"
  , struct f_inst * f1
#line 559 "filter/f-inst.c"
);
#line 559

#line 562 "filter/f-inst.c"
 /* Constructor for FI_METHOD__T_LCLIST__empty */
#line 562
struct f_inst *
#line 559 "filter/f-inst.c"
NONNULL(2)
#line 562 "filter/f-inst.c"
f_new_inst_FI_METHOD__T_LCLIST__empty(enum f_instruction_code fi_code
#line 559 "filter/f-inst.c"
  , struct f_inst * f1
#line 562 "filter/f-inst.c"
);
#line 562

#line 584 "filter/f-inst.c"
 /* Constructor for FI_FOR_LOOP_START */
#line 584
struct f_inst *
#line 584
f_new_inst_FI_FOR_LOOP_START(enum f_instruction_code fi_code
#line 564 "filter/f-inst.c"
  , struct symbol * sym
#line 584 "filter/f-inst.c"
);
#line 584

#line 593 "filter/f-inst.c"
 /* Constructor for FI_PATH_FOR_NEXT */
#line 593
struct f_inst *
#line 586 "filter/f-inst.c"
NONNULL(2)
#line 593 "filter/f-inst.c"
f_new_inst_FI_PATH_FOR_NEXT(enum f_instruction_code fi_code
#line 586 "filter/f-inst.c"
  , struct f_inst * f1
#line 588 "filter/f-inst.c"
  , struct f_inst * f2
#line 593 "filter/f-inst.c"
);
#line 593

#line 602 "filter/f-inst.c"
 /* Constructor for FI_CLIST_FOR_NEXT */
#line 602
struct f_inst *
#line 595 "filter/f-inst.c"
NONNULL(2)
#line 602 "filter/f-inst.c"
f_new_inst_FI_CLIST_FOR_NEXT(enum f_instruction_code fi_code
#line 595 "filter/f-inst.c"
  , struct f_inst * f1
#line 597 "filter/f-inst.c"
  , struct f_inst * f2
#line 602 "filter/f-inst.c"
);
#line 602

#line 611 "filter/f-inst.c"
 /* Constructor for FI_ECLIST_FOR_NEXT */
#line 611
struct f_inst *
#line 604 "filter/f-inst.c"
NONNULL(2)
#line 611 "filter/f-inst.c"
f_new_inst_FI_ECLIST_FOR_NEXT(enum f_instruction_code fi_code
#line 604 "filter/f-inst.c"
  , struct f_inst * f1
#line 606 "filter/f-inst.c"
  , struct f_inst * f2
#line 611 "filter/f-inst.c"
);
#line 611

#line 620 "filter/f-inst.c"
 /* Constructor for FI_LCLIST_FOR_NEXT */
#line 620
struct f_inst *
#line 613 "filter/f-inst.c"
NONNULL(2)
#line 620 "filter/f-inst.c"
f_new_inst_FI_LCLIST_FOR_NEXT(enum f_instruction_code fi_code
#line 613 "filter/f-inst.c"
  , struct f_inst * f1
#line 615 "filter/f-inst.c"
  , struct f_inst * f2
#line 620 "filter/f-inst.c"
);
#line 620

#line 636 "filter/f-inst.c"
 /* Constructor for FI_ROUTES_BLOCK_FOR_NEXT */
#line 636
struct f_inst *
#line 622 "filter/f-inst.c"
NONNULL(2)
#line 636 "filter/f-inst.c"
f_new_inst_FI_ROUTES_BLOCK_FOR_NEXT(enum f_instruction_code fi_code
#line 622 "filter/f-inst.c"
  , struct f_inst * f1
#line 630 "filter/f-inst.c"
  , struct f_inst * f2
#line 636 "filter/f-inst.c"
);
#line 636

#line 644 "filter/f-inst.c"
 /* Constructor for FI_CONDITION */
#line 644
struct f_inst *
#line 637 "filter/f-inst.c"
NONNULL(2)
#line 644 "filter/f-inst.c"
f_new_inst_FI_CONDITION(enum f_instruction_code fi_code
#line 637 "filter/f-inst.c"
  , struct f_inst * f1
#line 639 "filter/f-inst.c"
  , struct f_inst * f2
#line 641 "filter/f-inst.c"
  , struct f_inst * f3
#line 644 "filter/f-inst.c"
);
#line 644

#line 652 "filter/f-inst.c"
 /* Constructor for FI_PRINT */
#line 652
struct f_inst *
#line 646 "filter/f-inst.c"
NONNULL(2)
#line 652 "filter/f-inst.c"
f_new_inst_FI_PRINT(enum f_instruction_code fi_code
#line 646 "filter/f-inst.c"
  , struct f_inst * f1
#line 652 "filter/f-inst.c"
);
#line 652

#line 659 "filter/f-inst.c"
 /* Constructor for FI_FLUSH */
#line 659
struct f_inst *
#line 659
f_new_inst_FI_FLUSH(enum f_instruction_code fi_code
#line 659
);
#line 659

#line 673 "filter/f-inst.c"
 /* Constructor for FI_DIE */
#line 673
struct f_inst *
#line 673
f_new_inst_FI_DIE(enum f_instruction_code fi_code
#line 661 "filter/f-inst.c"
  , enum filter_return fret
#line 673 "filter/f-inst.c"
);
#line 673

#line 713 "filter/f-inst.c"
 /* Constructor for FI_RTA_GET */
#line 713
struct f_inst *
#line 676 "filter/f-inst.c"
NONNULL(2)
#line 713 "filter/f-inst.c"
f_new_inst_FI_RTA_GET(enum f_instruction_code fi_code
#line 676 "filter/f-inst.c"
  , struct f_inst * f1
#line 677 "filter/f-inst.c"
  , struct f_static_attr sa
#line 713 "filter/f-inst.c"
);
#line 713

#line 858 "filter/f-inst.c"
 /* Constructor for FI_RTA_SET */
#line 858
struct f_inst *
#line 715 "filter/f-inst.c"
NONNULL(2)
#line 858 "filter/f-inst.c"
f_new_inst_FI_RTA_SET(enum f_instruction_code fi_code
#line 715 "filter/f-inst.c"
  , struct f_inst * f1
#line 716 "filter/f-inst.c"
  , struct f_static_attr sa
#line 858 "filter/f-inst.c"
);
#line 858

#line 913 "filter/f-inst.c"
 /* Constructor for FI_EA_GET */
#line 913
struct f_inst *
#line 861 "filter/f-inst.c"
NONNULL(2)
#line 913 "filter/f-inst.c"
f_new_inst_FI_EA_GET(enum f_instruction_code fi_code
#line 861 "filter/f-inst.c"
  , struct f_inst * f1
#line 862 "filter/f-inst.c"
  , struct f_dynamic_attr da
#line 913 "filter/f-inst.c"
);
#line 913

#line 989 "filter/f-inst.c"
 /* Constructor for FI_EA_SET */
#line 989
struct f_inst *
#line 916 "filter/f-inst.c"
NONNULL(2)
#line 989 "filter/f-inst.c"
f_new_inst_FI_EA_SET(enum f_instruction_code fi_code
#line 916 "filter/f-inst.c"
  , struct f_inst * f1
#line 917 "filter/f-inst.c"
  , struct f_dynamic_attr da
#line 989 "filter/f-inst.c"
);
#line 989

#line 999 "filter/f-inst.c"
 /* Constructor for FI_EA_UNSET */
#line 999
struct f_inst *
#line 999
f_new_inst_FI_EA_UNSET(enum f_instruction_code fi_code
#line 990 "filter/f-inst.c"
  , struct f_dynamic_attr da
#line 999 "filter/f-inst.c"
);
#line 999

#line 1000 "filter/f-inst.c"
 /* Constructor for FI_METHOD__T_NET__len */
#line 1000
struct f_inst *
#line 999 "filter/f-inst.c"
NONNULL(2)
#line 1000 "filter/f-inst.c"
f_new_inst_FI_METHOD__T_NET__len(enum f_instruction_code fi_code
#line 999 "filter/f-inst.c"
  , struct f_inst * f1
#line 1000 "filter/f-inst.c"
);
#line 1000

#line 1001 "filter/f-inst.c"
 /* Constructor for FI_METHOD__T_PATH__len */
#line 1001
struct f_inst *
#line 1000 "filter/f-inst.c"
NONNULL(2)
#line 1001 "filter/f-inst.c"
f_new_inst_FI_METHOD__T_PATH__len(enum f_instruction_code fi_code
#line 1000 "filter/f-inst.c"
  , struct f_inst * f1
#line 1001 "filter/f-inst.c"
);
#line 1001

#line 1002 "filter/f-inst.c"
 /* Constructor for FI_METHOD__T_CLIST__len */
#line 1002
struct f_inst *
#line 1001 "filter/f-inst.c"
NONNULL(2)
#line 1002 "filter/f-inst.c"
f_new_inst_FI_METHOD__T_CLIST__len(enum f_instruction_code fi_code
#line 1001 "filter/f-inst.c"
  , struct f_inst * f1
#line 1002 "filter/f-inst.c"
);
#line 1002

#line 1003 "filter/f-inst.c"
 /* Constructor for FI_METHOD__T_ECLIST__len */
#line 1003
struct f_inst *
#line 1002 "filter/f-inst.c"
NONNULL(2)
#line 1003 "filter/f-inst.c"
f_new_inst_FI_METHOD__T_ECLIST__len(enum f_instruction_code fi_code
#line 1002 "filter/f-inst.c"
  , struct f_inst * f1
#line 1003 "filter/f-inst.c"
);
#line 1003

#line 1005 "filter/f-inst.c"
 /* Constructor for FI_METHOD__T_LCLIST__len */
#line 1005
struct f_inst *
#line 1003 "filter/f-inst.c"
NONNULL(2)
#line 1005 "filter/f-inst.c"
f_new_inst_FI_METHOD__T_LCLIST__len(enum f_instruction_code fi_code
#line 1003 "filter/f-inst.c"
  , struct f_inst * f1
#line 1005 "filter/f-inst.c"
);
#line 1005

#line 1041 "filter/f-inst.c"
 /* Constructor for FI_NET_SRC */
#line 1041
struct f_inst *
#line 1006 "filter/f-inst.c"
NONNULL(2)
#line 1041 "filter/f-inst.c"
f_new_inst_FI_NET_SRC(enum f_instruction_code fi_code
#line 1006 "filter/f-inst.c"
  , struct f_inst * f1
#line 1041 "filter/f-inst.c"
);
#line 1041

#line 1078 "filter/f-inst.c"
 /* Constructor for FI_NET_DST */
#line 1078
struct f_inst *
#line 1042 "filter/f-inst.c"
NONNULL(2)
#line 1078 "filter/f-inst.c"
f_new_inst_FI_NET_DST(enum f_instruction_code fi_code
#line 1042 "filter/f-inst.c"
  , struct f_inst * f1
#line 1078 "filter/f-inst.c"
);
#line 1078

#line 1088 "filter/f-inst.c"
 /* Constructor for FI_METHOD__T_NET__maxlen */
#line 1088
struct f_inst *
#line 1078 "filter/f-inst.c"
NONNULL(2)
#line 1088 "filter/f-inst.c"
f_new_inst_FI_METHOD__T_NET__maxlen(enum f_instruction_code fi_code
#line 1078 "filter/f-inst.c"
  , struct f_inst * f1
#line 1088 "filter/f-inst.c"
);
#line 1088

#line 1098 "filter/f-inst.c"
 /* Constructor for FI_METHOD__T_NET__asn */
#line 1098
struct f_inst *
#line 1088 "filter/f-inst.c"
NONNULL(2)
#line 1098 "filter/f-inst.c"
f_new_inst_FI_METHOD__T_NET__asn(enum f_instruction_code fi_code
#line 1088 "filter/f-inst.c"
  , struct f_inst * f1
#line 1098 "filter/f-inst.c"
);
#line 1098

#line 1100 "filter/f-inst.c"
 /* Constructor for FI_METHOD__T_NET__ip */
#line 1100
struct f_inst *
#line 1098 "filter/f-inst.c"
NONNULL(2)
#line 1100 "filter/f-inst.c"
f_new_inst_FI_METHOD__T_NET__ip(enum f_instruction_code fi_code
#line 1098 "filter/f-inst.c"
  , struct f_inst * f1
#line 1100 "filter/f-inst.c"
);
#line 1100

#line 1109 "filter/f-inst.c"
 /* Constructor for FI_ROUTE_DISTINGUISHER */
#line 1109
struct f_inst *
#line 1101 "filter/f-inst.c"
NONNULL(2)
#line 1109 "filter/f-inst.c"
f_new_inst_FI_ROUTE_DISTINGUISHER(enum f_instruction_code fi_code
#line 1101 "filter/f-inst.c"
  , struct f_inst * f1
#line 1109 "filter/f-inst.c"
);
#line 1109

#line 1112 "filter/f-inst.c"
 /* Constructor for FI_METHOD__T_PATH__first */
#line 1112
struct f_inst *
#line 1109 "filter/f-inst.c"
NONNULL(2)
#line 1112 "filter/f-inst.c"
f_new_inst_FI_METHOD__T_PATH__first(enum f_instruction_code fi_code
#line 1109 "filter/f-inst.c"
  , struct f_inst * f1
#line 1112 "filter/f-inst.c"
);
#line 1112

#line 1115 "filter/f-inst.c"
 /* Constructor for FI_METHOD__T_PATH__last */
#line 1115
struct f_inst *
#line 1112 "filter/f-inst.c"
NONNULL(2)
#line 1115 "filter/f-inst.c"
f_new_inst_FI_METHOD__T_PATH__last(enum f_instruction_code fi_code
#line 1112 "filter/f-inst.c"
  , struct f_inst * f1
#line 1115 "filter/f-inst.c"
);
#line 1115

#line 1118 "filter/f-inst.c"
 /* Constructor for FI_METHOD__T_PATH__last_nonaggregated */
#line 1118
struct f_inst *
#line 1115 "filter/f-inst.c"
NONNULL(2)
#line 1118 "filter/f-inst.c"
f_new_inst_FI_METHOD__T_PATH__last_nonaggregated(enum f_instruction_code fi_code
#line 1115 "filter/f-inst.c"
  , struct f_inst * f1
#line 1118 "filter/f-inst.c"
);
#line 1118

#line 1121 "filter/f-inst.c"
 /* Constructor for FI_METHOD__T_PAIR__asn */
#line 1121
struct f_inst *
#line 1118 "filter/f-inst.c"
NONNULL(2)
#line 1121 "filter/f-inst.c"
f_new_inst_FI_METHOD__T_PAIR__asn(enum f_instruction_code fi_code
#line 1118 "filter/f-inst.c"
  , struct f_inst * f1
#line 1121 "filter/f-inst.c"
);
#line 1121

#line 1124 "filter/f-inst.c"
 /* Constructor for FI_METHOD__T_PAIR__data */
#line 1124
struct f_inst *
#line 1121 "filter/f-inst.c"
NONNULL(2)
#line 1124 "filter/f-inst.c"
f_new_inst_FI_METHOD__T_PAIR__data(enum f_instruction_code fi_code
#line 1121 "filter/f-inst.c"
  , struct f_inst * f1
#line 1124 "filter/f-inst.c"
);
#line 1124

#line 1127 "filter/f-inst.c"
 /* Constructor for FI_METHOD__T_LC__asn */
#line 1127
struct f_inst *
#line 1124 "filter/f-inst.c"
NONNULL(2)
#line 1127 "filter/f-inst.c"
f_new_inst_FI_METHOD__T_LC__asn(enum f_instruction_code fi_code
#line 1124 "filter/f-inst.c"
  , struct f_inst * f1
#line 1127 "filter/f-inst.c"
);
#line 1127

#line 1130 "filter/f-inst.c"
 /* Constructor for FI_METHOD__T_LC__data1 */
#line 1130
struct f_inst *
#line 1127 "filter/f-inst.c"
NONNULL(2)
#line 1130 "filter/f-inst.c"
f_new_inst_FI_METHOD__T_LC__data1(enum f_instruction_code fi_code
#line 1127 "filter/f-inst.c"
  , struct f_inst * f1
#line 1130 "filter/f-inst.c"
);
#line 1130

#line 1133 "filter/f-inst.c"
 /* Constructor for FI_METHOD__T_LC__data2 */
#line 1133
struct f_inst *
#line 1130 "filter/f-inst.c"
NONNULL(2)
#line 1133 "filter/f-inst.c"
f_new_inst_FI_METHOD__T_LC__data2(enum f_instruction_code fi_code
#line 1130 "filter/f-inst.c"
  , struct f_inst * f1
#line 1133 "filter/f-inst.c"
);
#line 1133

#line 1136 "filter/f-inst.c"
 /* Constructor for FI_METHOD__T_CLIST__min */
#line 1136
struct f_inst *
#line 1133 "filter/f-inst.c"
NONNULL(2)
#line 1136 "filter/f-inst.c"
f_new_inst_FI_METHOD__T_CLIST__min(enum f_instruction_code fi_code
#line 1133 "filter/f-inst.c"
  , struct f_inst * f1
#line 1136 "filter/f-inst.c"
);
#line 1136

#line 1139 "filter/f-inst.c"
 /* Constructor for FI_METHOD__T_CLIST__max */
#line 1139
struct f_inst *
#line 1136 "filter/f-inst.c"
NONNULL(2)
#line 1139 "filter/f-inst.c"
f_new_inst_FI_METHOD__T_CLIST__max(enum f_instruction_code fi_code
#line 1136 "filter/f-inst.c"
  , struct f_inst * f1
#line 1139 "filter/f-inst.c"
);
#line 1139

#line 1142 "filter/f-inst.c"
 /* Constructor for FI_METHOD__T_ECLIST__min */
#line 1142
struct f_inst *
#line 1139 "filter/f-inst.c"
NONNULL(2)
#line 1142 "filter/f-inst.c"
f_new_inst_FI_METHOD__T_ECLIST__min(enum f_instruction_code fi_code
#line 1139 "filter/f-inst.c"
  , struct f_inst * f1
#line 1142 "filter/f-inst.c"
);
#line 1142

#line 1145 "filter/f-inst.c"
 /* Constructor for FI_METHOD__T_ECLIST__max */
#line 1145
struct f_inst *
#line 1142 "filter/f-inst.c"
NONNULL(2)
#line 1145 "filter/f-inst.c"
f_new_inst_FI_METHOD__T_ECLIST__max(enum f_instruction_code fi_code
#line 1142 "filter/f-inst.c"
  , struct f_inst * f1
#line 1145 "filter/f-inst.c"
);
#line 1145

#line 1148 "filter/f-inst.c"
 /* Constructor for FI_METHOD__T_LCLIST__min */
#line 1148
struct f_inst *
#line 1145 "filter/f-inst.c"
NONNULL(2)
#line 1148 "filter/f-inst.c"
f_new_inst_FI_METHOD__T_LCLIST__min(enum f_instruction_code fi_code
#line 1145 "filter/f-inst.c"
  , struct f_inst * f1
#line 1148 "filter/f-inst.c"
);
#line 1148

#line 1150 "filter/f-inst.c"
 /* Constructor for FI_METHOD__T_LCLIST__max */
#line 1150
struct f_inst *
#line 1148 "filter/f-inst.c"
NONNULL(2)
#line 1150 "filter/f-inst.c"
f_new_inst_FI_METHOD__T_LCLIST__max(enum f_instruction_code fi_code
#line 1148 "filter/f-inst.c"
  , struct f_inst * f1
#line 1150 "filter/f-inst.c"
);
#line 1150

#line 1176 "filter/f-inst.c"
 /* Constructor for FI_RETURN */
#line 1176
struct f_inst *
#line 1153 "filter/f-inst.c"
NONNULL(2)
#line 1176 "filter/f-inst.c"
f_new_inst_FI_RETURN(enum f_instruction_code fi_code
#line 1153 "filter/f-inst.c"
  , struct f_inst * f1
#line 1176 "filter/f-inst.c"
);
#line 1176

#line 1235 "filter/f-inst.c"
 /* Constructor for FI_CALL */
#line 1235
struct f_inst *
#line 1235
f_new_inst_FI_CALL(enum f_instruction_code fi_code
#line 1178 "filter/f-inst.c"
  , struct f_inst * fvar
#line 1179 "filter/f-inst.c"
  , struct symbol * sym
#line 1235 "filter/f-inst.c"
);
#line 1235

#line 1240 "filter/f-inst.c"
 /* Constructor for FI_DROP_RESULT */
#line 1240
struct f_inst *
#line 1237 "filter/f-inst.c"
NONNULL(2)
#line 1240 "filter/f-inst.c"
f_new_inst_FI_DROP_RESULT(enum f_instruction_code fi_code
#line 1237 "filter/f-inst.c"
  , struct f_inst * f1
#line 1240 "filter/f-inst.c"
);
#line 1240

#line 1281 "filter/f-inst.c"
 /* Constructor for FI_SWITCH */
#line 1281
struct f_inst *
#line 1241 "filter/f-inst.c"
NONNULL(2)
#line 1281 "filter/f-inst.c"
f_new_inst_FI_SWITCH(enum f_instruction_code fi_code
#line 1241 "filter/f-inst.c"
  , struct f_inst * f1
#line 1243 "filter/f-inst.c"
  , struct f_tree * tree
#line 1281 "filter/f-inst.c"
);
#line 1281

#line 1290 "filter/f-inst.c"
 /* Constructor for FI_IP_MASK */
#line 1290
struct f_inst *
#line 1282 "filter/f-inst.c"
NONNULL(2)
#line 1283 "filter/f-inst.c"
NONNULL(3)
#line 1290 "filter/f-inst.c"
f_new_inst_FI_IP_MASK(enum f_instruction_code fi_code
#line 1282 "filter/f-inst.c"
  , struct f_inst * f1
#line 1283 "filter/f-inst.c"
  , struct f_inst * f2
#line 1290 "filter/f-inst.c"
);
#line 1290

#line 1298 "filter/f-inst.c"
 /* Constructor for FI_PATH_PREPEND */
#line 1298
struct f_inst *
#line 1291 "filter/f-inst.c"
NONNULL(2)
#line 1292 "filter/f-inst.c"
NONNULL(3)
#line 1298 "filter/f-inst.c"
f_new_inst_FI_PATH_PREPEND(enum f_instruction_code fi_code
#line 1291 "filter/f-inst.c"
  , struct f_inst * f1
#line 1292 "filter/f-inst.c"
  , struct f_inst * f2
#line 1298 "filter/f-inst.c"
);
#line 1298

#line 1306 "filter/f-inst.c"
 /* Constructor for FI_CLIST_ADD_PAIR */
#line 1306
struct f_inst *
#line 1299 "filter/f-inst.c"
NONNULL(2)
#line 1300 "filter/f-inst.c"
NONNULL(3)
#line 1306 "filter/f-inst.c"
f_new_inst_FI_CLIST_ADD_PAIR(enum f_instruction_code fi_code
#line 1299 "filter/f-inst.c"
  , struct f_inst * f1
#line 1300 "filter/f-inst.c"
  , struct f_inst * f2
#line 1306 "filter/f-inst.c"
);
#line 1306

#line 1313 "filter/f-inst.c"
 /* Constructor for FI_CLIST_ADD_INT */
#line 1313
struct f_inst *
#line 1307 "filter/f-inst.c"
NONNULL(2)
#line 1308 "filter/f-inst.c"
NONNULL(3)
#line 1313 "filter/f-inst.c"
f_new_inst_FI_CLIST_ADD_INT(enum f_instruction_code fi_code
#line 1307 "filter/f-inst.c"
  , struct f_inst * f1
#line 1308 "filter/f-inst.c"
  , struct f_inst * f2
#line 1313 "filter/f-inst.c"
);
#line 1313

#line 1327 "filter/f-inst.c"
 /* Constructor for FI_CLIST_ADD_IP */
#line 1327
struct f_inst *
#line 1314 "filter/f-inst.c"
NONNULL(2)
#line 1315 "filter/f-inst.c"
NONNULL(3)
#line 1327 "filter/f-inst.c"
f_new_inst_FI_CLIST_ADD_IP(enum f_instruction_code fi_code
#line 1314 "filter/f-inst.c"
  , struct f_inst * f1
#line 1315 "filter/f-inst.c"
  , struct f_inst * f2
#line 1327 "filter/f-inst.c"
);
#line 1327

#line 1334 "filter/f-inst.c"
 /* Constructor for FI_CLIST_ADD_QUAD */
#line 1334
struct f_inst *
#line 1328 "filter/f-inst.c"
NONNULL(2)
#line 1329 "filter/f-inst.c"
NONNULL(3)
#line 1334 "filter/f-inst.c"
f_new_inst_FI_CLIST_ADD_QUAD(enum f_instruction_code fi_code
#line 1328 "filter/f-inst.c"
  , struct f_inst * f1
#line 1329 "filter/f-inst.c"
  , struct f_inst * f2
#line 1334 "filter/f-inst.c"
);
#line 1334

#line 1341 "filter/f-inst.c"
 /* Constructor for FI_CLIST_ADD_CLIST */
#line 1341
struct f_inst *
#line 1335 "filter/f-inst.c"
NONNULL(2)
#line 1336 "filter/f-inst.c"
NONNULL(3)
#line 1341 "filter/f-inst.c"
f_new_inst_FI_CLIST_ADD_CLIST(enum f_instruction_code fi_code
#line 1335 "filter/f-inst.c"
  , struct f_inst * f1
#line 1336 "filter/f-inst.c"
  , struct f_inst * f2
#line 1341 "filter/f-inst.c"
);
#line 1341

#line 1348 "filter/f-inst.c"
 /* Constructor for FI_ECLIST_ADD_EC */
#line 1348
struct f_inst *
#line 1342 "filter/f-inst.c"
NONNULL(2)
#line 1343 "filter/f-inst.c"
NONNULL(3)
#line 1348 "filter/f-inst.c"
f_new_inst_FI_ECLIST_ADD_EC(enum f_instruction_code fi_code
#line 1342 "filter/f-inst.c"
  , struct f_inst * f1
#line 1343 "filter/f-inst.c"
  , struct f_inst * f2
#line 1348 "filter/f-inst.c"
);
#line 1348

#line 1355 "filter/f-inst.c"
 /* Constructor for FI_ECLIST_ADD_ECLIST */
#line 1355
struct f_inst *
#line 1349 "filter/f-inst.c"
NONNULL(2)
#line 1350 "filter/f-inst.c"
NONNULL(3)
#line 1355 "filter/f-inst.c"
f_new_inst_FI_ECLIST_ADD_ECLIST(enum f_instruction_code fi_code
#line 1349 "filter/f-inst.c"
  , struct f_inst * f1
#line 1350 "filter/f-inst.c"
  , struct f_inst * f2
#line 1355 "filter/f-inst.c"
);
#line 1355

#line 1362 "filter/f-inst.c"
 /* Constructor for FI_LCLIST_ADD_LC */
#line 1362
struct f_inst *
#line 1356 "filter/f-inst.c"
NONNULL(2)
#line 1357 "filter/f-inst.c"
NONNULL(3)
#line 1362 "filter/f-inst.c"
f_new_inst_FI_LCLIST_ADD_LC(enum f_instruction_code fi_code
#line 1356 "filter/f-inst.c"
  , struct f_inst * f1
#line 1357 "filter/f-inst.c"
  , struct f_inst * f2
#line 1362 "filter/f-inst.c"
);
#line 1362

#line 1369 "filter/f-inst.c"
 /* Constructor for FI_LCLIST_ADD_LCLIST */
#line 1369
struct f_inst *
#line 1363 "filter/f-inst.c"
NONNULL(2)
#line 1364 "filter/f-inst.c"
NONNULL(3)
#line 1369 "filter/f-inst.c"
f_new_inst_FI_LCLIST_ADD_LCLIST(enum f_instruction_code fi_code
#line 1363 "filter/f-inst.c"
  , struct f_inst * f1
#line 1364 "filter/f-inst.c"
  , struct f_inst * f2
#line 1369 "filter/f-inst.c"
);
#line 1369

#line 1376 "filter/f-inst.c"
 /* Constructor for FI_PATH_DELETE_INT */
#line 1376
struct f_inst *
#line 1370 "filter/f-inst.c"
NONNULL(2)
#line 1371 "filter/f-inst.c"
NONNULL(3)
#line 1376 "filter/f-inst.c"
f_new_inst_FI_PATH_DELETE_INT(enum f_instruction_code fi_code
#line 1370 "filter/f-inst.c"
  , struct f_inst * f1
#line 1371 "filter/f-inst.c"
  , struct f_inst * f2
#line 1376 "filter/f-inst.c"
);
#line 1376

#line 1388 "filter/f-inst.c"
 /* Constructor for FI_PATH_DELETE_SET */
#line 1388
struct f_inst *
#line 1377 "filter/f-inst.c"
NONNULL(2)
#line 1378 "filter/f-inst.c"
NONNULL(3)
#line 1388 "filter/f-inst.c"
f_new_inst_FI_PATH_DELETE_SET(enum f_instruction_code fi_code
#line 1377 "filter/f-inst.c"
  , struct f_inst * f1
#line 1378 "filter/f-inst.c"
  , struct f_inst * f2
#line 1388 "filter/f-inst.c"
);
#line 1388

#line 1396 "filter/f-inst.c"
 /* Constructor for FI_CLIST_DELETE_PAIR */
#line 1396
struct f_inst *
#line 1389 "filter/f-inst.c"
NONNULL(2)
#line 1390 "filter/f-inst.c"
NONNULL(3)
#line 1396 "filter/f-inst.c"
f_new_inst_FI_CLIST_DELETE_PAIR(enum f_instruction_code fi_code
#line 1389 "filter/f-inst.c"
  , struct f_inst * f1
#line 1390 "filter/f-inst.c"
  , struct f_inst * f2
#line 1396 "filter/f-inst.c"
);
#line 1396

#line 1403 "filter/f-inst.c"
 /* Constructor for FI_CLIST_DELETE_INT */
#line 1403
struct f_inst *
#line 1397 "filter/f-inst.c"
NONNULL(2)
#line 1398 "filter/f-inst.c"
NONNULL(3)
#line 1403 "filter/f-inst.c"
f_new_inst_FI_CLIST_DELETE_INT(enum f_instruction_code fi_code
#line 1397 "filter/f-inst.c"
  , struct f_inst * f1
#line 1398 "filter/f-inst.c"
  , struct f_inst * f2
#line 1403 "filter/f-inst.c"
);
#line 1403

#line 1417 "filter/f-inst.c"
 /* Constructor for FI_CLIST_DELETE_IP */
#line 1417
struct f_inst *
#line 1404 "filter/f-inst.c"
NONNULL(2)
#line 1405 "filter/f-inst.c"
NONNULL(3)
#line 1417 "filter/f-inst.c"
f_new_inst_FI_CLIST_DELETE_IP(enum f_instruction_code fi_code
#line 1404 "filter/f-inst.c"
  , struct f_inst * f1
#line 1405 "filter/f-inst.c"
  , struct f_inst * f2
#line 1417 "filter/f-inst.c"
);
#line 1417

#line 1424 "filter/f-inst.c"
 /* Constructor for FI_CLIST_DELETE_QUAD */
#line 1424
struct f_inst *
#line 1418 "filter/f-inst.c"
NONNULL(2)
#line 1419 "filter/f-inst.c"
NONNULL(3)
#line 1424 "filter/f-inst.c"
f_new_inst_FI_CLIST_DELETE_QUAD(enum f_instruction_code fi_code
#line 1418 "filter/f-inst.c"
  , struct f_inst * f1
#line 1419 "filter/f-inst.c"
  , struct f_inst * f2
#line 1424 "filter/f-inst.c"
);
#line 1424

#line 1431 "filter/f-inst.c"
 /* Constructor for FI_CLIST_DELETE_CLIST */
#line 1431
struct f_inst *
#line 1425 "filter/f-inst.c"
NONNULL(2)
#line 1426 "filter/f-inst.c"
NONNULL(3)
#line 1431 "filter/f-inst.c"
f_new_inst_FI_CLIST_DELETE_CLIST(enum f_instruction_code fi_code
#line 1425 "filter/f-inst.c"
  , struct f_inst * f1
#line 1426 "filter/f-inst.c"
  , struct f_inst * f2
#line 1431 "filter/f-inst.c"
);
#line 1431

#line 1442 "filter/f-inst.c"
 /* Constructor for FI_CLIST_DELETE_SET */
#line 1442
struct f_inst *
#line 1432 "filter/f-inst.c"
NONNULL(2)
#line 1433 "filter/f-inst.c"
NONNULL(3)
#line 1442 "filter/f-inst.c"
f_new_inst_FI_CLIST_DELETE_SET(enum f_instruction_code fi_code
#line 1432 "filter/f-inst.c"
  , struct f_inst * f1
#line 1433 "filter/f-inst.c"
  , struct f_inst * f2
#line 1442 "filter/f-inst.c"
);
#line 1442

#line 1449 "filter/f-inst.c"
 /* Constructor for FI_ECLIST_DELETE_EC */
#line 1449
struct f_inst *
#line 1443 "filter/f-inst.c"
NONNULL(2)
#line 1444 "filter/f-inst.c"
NONNULL(3)
#line 1449 "filter/f-inst.c"
f_new_inst_FI_ECLIST_DELETE_EC(enum f_instruction_code fi_code
#line 1443 "filter/f-inst.c"
  , struct f_inst * f1
#line 1444 "filter/f-inst.c"
  , struct f_inst * f2
#line 1449 "filter/f-inst.c"
);
#line 1449

#line 1456 "filter/f-inst.c"
 /* Constructor for FI_ECLIST_DELETE_ECLIST */
#line 1456
struct f_inst *
#line 1450 "filter/f-inst.c"
NONNULL(2)
#line 1451 "filter/f-inst.c"
NONNULL(3)
#line 1456 "filter/f-inst.c"
f_new_inst_FI_ECLIST_DELETE_ECLIST(enum f_instruction_code fi_code
#line 1450 "filter/f-inst.c"
  , struct f_inst * f1
#line 1451 "filter/f-inst.c"
  , struct f_inst * f2
#line 1456 "filter/f-inst.c"
);
#line 1456

#line 1467 "filter/f-inst.c"
 /* Constructor for FI_ECLIST_DELETE_SET */
#line 1467
struct f_inst *
#line 1457 "filter/f-inst.c"
NONNULL(2)
#line 1458 "filter/f-inst.c"
NONNULL(3)
#line 1467 "filter/f-inst.c"
f_new_inst_FI_ECLIST_DELETE_SET(enum f_instruction_code fi_code
#line 1457 "filter/f-inst.c"
  , struct f_inst * f1
#line 1458 "filter/f-inst.c"
  , struct f_inst * f2
#line 1467 "filter/f-inst.c"
);
#line 1467

#line 1474 "filter/f-inst.c"
 /* Constructor for FI_LCLIST_DELETE_LC */
#line 1474
struct f_inst *
#line 1468 "filter/f-inst.c"
NONNULL(2)
#line 1469 "filter/f-inst.c"
NONNULL(3)
#line 1474 "filter/f-inst.c"
f_new_inst_FI_LCLIST_DELETE_LC(enum f_instruction_code fi_code
#line 1468 "filter/f-inst.c"
  , struct f_inst * f1
#line 1469 "filter/f-inst.c"
  , struct f_inst * f2
#line 1474 "filter/f-inst.c"
);
#line 1474

#line 1481 "filter/f-inst.c"
 /* Constructor for FI_LCLIST_DELETE_LCLIST */
#line 1481
struct f_inst *
#line 1475 "filter/f-inst.c"
NONNULL(2)
#line 1476 "filter/f-inst.c"
NONNULL(3)
#line 1481 "filter/f-inst.c"
f_new_inst_FI_LCLIST_DELETE_LCLIST(enum f_instruction_code fi_code
#line 1475 "filter/f-inst.c"
  , struct f_inst * f1
#line 1476 "filter/f-inst.c"
  , struct f_inst * f2
#line 1481 "filter/f-inst.c"
);
#line 1481

#line 1492 "filter/f-inst.c"
 /* Constructor for FI_LCLIST_DELETE_SET */
#line 1492
struct f_inst *
#line 1482 "filter/f-inst.c"
NONNULL(2)
#line 1483 "filter/f-inst.c"
NONNULL(3)
#line 1492 "filter/f-inst.c"
f_new_inst_FI_LCLIST_DELETE_SET(enum f_instruction_code fi_code
#line 1482 "filter/f-inst.c"
  , struct f_inst * f1
#line 1483 "filter/f-inst.c"
  , struct f_inst * f2
#line 1492 "filter/f-inst.c"
);
#line 1492

#line 1503 "filter/f-inst.c"
 /* Constructor for FI_PATH_FILTER_SET */
#line 1503
struct f_inst *
#line 1493 "filter/f-inst.c"
NONNULL(2)
#line 1494 "filter/f-inst.c"
NONNULL(3)
#line 1503 "filter/f-inst.c"
f_new_inst_FI_PATH_FILTER_SET(enum f_instruction_code fi_code
#line 1493 "filter/f-inst.c"
  , struct f_inst * f1
#line 1494 "filter/f-inst.c"
  , struct f_inst * f2
#line 1503 "filter/f-inst.c"
);
#line 1503

#line 1510 "filter/f-inst.c"
 /* Constructor for FI_CLIST_FILTER_CLIST */
#line 1510
struct f_inst *
#line 1504 "filter/f-inst.c"
NONNULL(2)
#line 1505 "filter/f-inst.c"
NONNULL(3)
#line 1510 "filter/f-inst.c"
f_new_inst_FI_CLIST_FILTER_CLIST(enum f_instruction_code fi_code
#line 1504 "filter/f-inst.c"
  , struct f_inst * f1
#line 1505 "filter/f-inst.c"
  , struct f_inst * f2
#line 1510 "filter/f-inst.c"
);
#line 1510

#line 1521 "filter/f-inst.c"
 /* Constructor for FI_CLIST_FILTER_SET */
#line 1521
struct f_inst *
#line 1511 "filter/f-inst.c"
NONNULL(2)
#line 1512 "filter/f-inst.c"
NONNULL(3)
#line 1521 "filter/f-inst.c"
f_new_inst_FI_CLIST_FILTER_SET(enum f_instruction_code fi_code
#line 1511 "filter/f-inst.c"
  , struct f_inst * f1
#line 1512 "filter/f-inst.c"
  , struct f_inst * f2
#line 1521 "filter/f-inst.c"
);
#line 1521

#line 1528 "filter/f-inst.c"
 /* Constructor for FI_ECLIST_FILTER_ECLIST */
#line 1528
struct f_inst *
#line 1522 "filter/f-inst.c"
NONNULL(2)
#line 1523 "filter/f-inst.c"
NONNULL(3)
#line 1528 "filter/f-inst.c"
f_new_inst_FI_ECLIST_FILTER_ECLIST(enum f_instruction_code fi_code
#line 1522 "filter/f-inst.c"
  , struct f_inst * f1
#line 1523 "filter/f-inst.c"
  , struct f_inst * f2
#line 1528 "filter/f-inst.c"
);
#line 1528

#line 1539 "filter/f-inst.c"
 /* Constructor for FI_ECLIST_FILTER_SET */
#line 1539
struct f_inst *
#line 1529 "filter/f-inst.c"
NONNULL(2)
#line 1530 "filter/f-inst.c"
NONNULL(3)
#line 1539 "filter/f-inst.c"
f_new_inst_FI_ECLIST_FILTER_SET(enum f_instruction_code fi_code
#line 1529 "filter/f-inst.c"
  , struct f_inst * f1
#line 1530 "filter/f-inst.c"
  , struct f_inst * f2
#line 1539 "filter/f-inst.c"
);
#line 1539

#line 1546 "filter/f-inst.c"
 /* Constructor for FI_LCLIST_FILTER_LCLIST */
#line 1546
struct f_inst *
#line 1540 "filter/f-inst.c"
NONNULL(2)
#line 1541 "filter/f-inst.c"
NONNULL(3)
#line 1546 "filter/f-inst.c"
f_new_inst_FI_LCLIST_FILTER_LCLIST(enum f_instruction_code fi_code
#line 1540 "filter/f-inst.c"
  , struct f_inst * f1
#line 1541 "filter/f-inst.c"
  , struct f_inst * f2
#line 1546 "filter/f-inst.c"
);
#line 1546

#line 1557 "filter/f-inst.c"
 /* Constructor for FI_LCLIST_FILTER_SET */
#line 1557
struct f_inst *
#line 1547 "filter/f-inst.c"
NONNULL(2)
#line 1548 "filter/f-inst.c"
NONNULL(3)
#line 1557 "filter/f-inst.c"
f_new_inst_FI_LCLIST_FILTER_SET(enum f_instruction_code fi_code
#line 1547 "filter/f-inst.c"
  , struct f_inst * f1
#line 1548 "filter/f-inst.c"
  , struct f_inst * f2
#line 1557 "filter/f-inst.c"
);
#line 1557

#line 1587 "filter/f-inst.c"
 /* Constructor for FI_ROA_CHECK_IMPLICIT */
#line 1587
struct f_inst *
#line 1587
f_new_inst_FI_ROA_CHECK_IMPLICIT(enum f_instruction_code fi_code
#line 1559 "filter/f-inst.c"
  , struct rtable_config * rtc
#line 1587 "filter/f-inst.c"
);
#line 1587

#line 1609 "filter/f-inst.c"
 /* Constructor for FI_ROA_CHECK_EXPLICIT */
#line 1609
struct f_inst *
#line 1589 "filter/f-inst.c"
NONNULL(2)
#line 1590 "filter/f-inst.c"
NONNULL(3)
#line 1609 "filter/f-inst.c"
f_new_inst_FI_ROA_CHECK_EXPLICIT(enum f_instruction_code fi_code
#line 1589 "filter/f-inst.c"
  , struct f_inst * f1
#line 1590 "filter/f-inst.c"
  , struct f_inst * f2
#line 1591 "filter/f-inst.c"
  , struct rtable_config * rtc
#line 1609 "filter/f-inst.c"
);
#line 1609

#line 1625 "filter/f-inst.c"
 /* Constructor for FI_ASPA_CHECK_EXPLICIT */
#line 1625
struct f_inst *
#line 1611 "filter/f-inst.c"
NONNULL(2)
#line 1612 "filter/f-inst.c"
NONNULL(3)
#line 1625 "filter/f-inst.c"
f_new_inst_FI_ASPA_CHECK_EXPLICIT(enum f_instruction_code fi_code
#line 1611 "filter/f-inst.c"
  , struct f_inst * f1
#line 1612 "filter/f-inst.c"
  , struct f_inst * f2
#line 1613 "filter/f-inst.c"
  , struct rtable_config * rtc
#line 1625 "filter/f-inst.c"
);
#line 1625

#line 1640 "filter/f-inst.c"
 /* Constructor for FI_FROM_HEX */
#line 1640
struct f_inst *
#line 1626 "filter/f-inst.c"
NONNULL(2)
#line 1640 "filter/f-inst.c"
f_new_inst_FI_FROM_HEX(enum f_instruction_code fi_code
#line 1626 "filter/f-inst.c"
  , struct f_inst * f1
#line 1640 "filter/f-inst.c"
);
#line 1640

#line 1645 "filter/f-inst.c"
 /* Constructor for FI_FORMAT */
#line 1645
struct f_inst *
#line 1641 "filter/f-inst.c"
NONNULL(2)
#line 1645 "filter/f-inst.c"
f_new_inst_FI_FORMAT(enum f_instruction_code fi_code
#line 1641 "filter/f-inst.c"
  , struct f_inst * f1
#line 1645 "filter/f-inst.c"
);
#line 1645

#line 825 "filter/decl.m4"
 /* Constructor for FI_ASSERT */
#line 825
struct f_inst *
#line 1647 "filter/f-inst.c"
NONNULL(2)
#line 825 "filter/decl.m4"
f_new_inst_FI_ASSERT(enum f_instruction_code fi_code
#line 1647 "filter/f-inst.c"
  , struct f_inst * f1
#line 1649 "filter/f-inst.c"
  , char * s
#line 825 "filter/decl.m4"
);
#line 825

#line 809 "filter/decl.m4"


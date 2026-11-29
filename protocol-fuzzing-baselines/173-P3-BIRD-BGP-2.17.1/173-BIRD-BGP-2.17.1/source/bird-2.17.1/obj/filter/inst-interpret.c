#line 531 "filter/decl.m4"

#line 291 "filter/f-inst.c"
 /* Constructor for FI_ADD */
#line 291
  case FI_ADD:
#line 291
  #define whati (&(what->i_FI_ADD))
#line 291
  if (fstk->vcnt < 2) runtime("Stack underflow");
#line 291
  fstk->vcnt -= 2;
#line 291
  #line 286 "filter/f-inst.c"
 {
    
#line 287 "filter/f-inst.c"
 #line 287 "filter/f-inst.c"
 if (v1.type != (T_INT))
#line 287
  runtime("Argument 1 of %s must be of type %s, got type %s",
#line 287
	   f_instruction_name(what->fi_code), f_type_name(T_INT), f_type_name(v1.type));
#line 287
;
    
#line 288 "filter/f-inst.c"
 #line 288 "filter/f-inst.c"
 if (v2.type != (T_INT))
#line 288
  runtime("Argument 2 of %s must be of type %s, got type %s",
#line 288
	   f_instruction_name(what->fi_code), f_type_name(T_INT), f_type_name(v2.type));
#line 288
;
     
#line 289 "filter/f-inst.c"
 do { res =  (struct f_val) { .type = T_INT, .val.i = v1.val.i + v2.val.i } ; fstk->vcnt++; } while (0);
  }
  
  #undef whati
#line 291 "filter/f-inst.c"
  break;
#line 291

#line 291

#line 296 "filter/f-inst.c"
 /* Constructor for FI_SUBTRACT */
#line 296
  case FI_SUBTRACT:
#line 296
  #define whati (&(what->i_FI_SUBTRACT))
#line 296
  if (fstk->vcnt < 2) runtime("Stack underflow");
#line 296
  fstk->vcnt -= 2;
#line 296
  #line 291 "filter/f-inst.c"
 {
    
#line 292 "filter/f-inst.c"
 #line 292 "filter/f-inst.c"
 if (v1.type != (T_INT))
#line 292
  runtime("Argument 1 of %s must be of type %s, got type %s",
#line 292
	   f_instruction_name(what->fi_code), f_type_name(T_INT), f_type_name(v1.type));
#line 292
;
    
#line 293 "filter/f-inst.c"
 #line 293 "filter/f-inst.c"
 if (v2.type != (T_INT))
#line 293
  runtime("Argument 2 of %s must be of type %s, got type %s",
#line 293
	   f_instruction_name(what->fi_code), f_type_name(T_INT), f_type_name(v2.type));
#line 293
;
     
#line 294 "filter/f-inst.c"
 do { res =  (struct f_val) { .type = T_INT, .val.i = v1.val.i - v2.val.i } ; fstk->vcnt++; } while (0);
  }
  
  #undef whati
#line 296 "filter/f-inst.c"
  break;
#line 296

#line 296

#line 301 "filter/f-inst.c"
 /* Constructor for FI_MULTIPLY */
#line 301
  case FI_MULTIPLY:
#line 301
  #define whati (&(what->i_FI_MULTIPLY))
#line 301
  if (fstk->vcnt < 2) runtime("Stack underflow");
#line 301
  fstk->vcnt -= 2;
#line 301
  #line 296 "filter/f-inst.c"
 {
    
#line 297 "filter/f-inst.c"
 #line 297 "filter/f-inst.c"
 if (v1.type != (T_INT))
#line 297
  runtime("Argument 1 of %s must be of type %s, got type %s",
#line 297
	   f_instruction_name(what->fi_code), f_type_name(T_INT), f_type_name(v1.type));
#line 297
;
    
#line 298 "filter/f-inst.c"
 #line 298 "filter/f-inst.c"
 if (v2.type != (T_INT))
#line 298
  runtime("Argument 2 of %s must be of type %s, got type %s",
#line 298
	   f_instruction_name(what->fi_code), f_type_name(T_INT), f_type_name(v2.type));
#line 298
;
     
#line 299 "filter/f-inst.c"
 do { res =  (struct f_val) { .type = T_INT, .val.i = v1.val.i * v2.val.i } ; fstk->vcnt++; } while (0);
  }
  
  #undef whati
#line 301 "filter/f-inst.c"
  break;
#line 301

#line 301

#line 307 "filter/f-inst.c"
 /* Constructor for FI_DIVIDE */
#line 307
  case FI_DIVIDE:
#line 307
  #define whati (&(what->i_FI_DIVIDE))
#line 307
  if (fstk->vcnt < 2) runtime("Stack underflow");
#line 307
  fstk->vcnt -= 2;
#line 307
  #line 301 "filter/f-inst.c"
 {
    
#line 302 "filter/f-inst.c"
 #line 302 "filter/f-inst.c"
 if (v1.type != (T_INT))
#line 302
  runtime("Argument 1 of %s must be of type %s, got type %s",
#line 302
	   f_instruction_name(what->fi_code), f_type_name(T_INT), f_type_name(v1.type));
#line 302
;
    
#line 303 "filter/f-inst.c"
 #line 303 "filter/f-inst.c"
 if (v2.type != (T_INT))
#line 303
  runtime("Argument 2 of %s must be of type %s, got type %s",
#line 303
	   f_instruction_name(what->fi_code), f_type_name(T_INT), f_type_name(v2.type));
#line 303
;
    if (v2.val.i == 0) runtime( "Mother told me not to divide by 0" );
     
#line 305 "filter/f-inst.c"
 do { res =  (struct f_val) { .type = T_INT, .val.i = v1.val.i / v2.val.i } ; fstk->vcnt++; } while (0);
  }
  
  #undef whati
#line 307 "filter/f-inst.c"
  break;
#line 307

#line 307

#line 317 "filter/f-inst.c"
 /* Constructor for FI_AND */
#line 317
  case FI_AND:
#line 317
  #define whati (&(what->i_FI_AND))
#line 317
  if (fstk->vcnt < 1) runtime("Stack underflow");
#line 317
  fstk->vcnt -= 1;
#line 317
  #line 307 "filter/f-inst.c"
 {
    
#line 308 "filter/f-inst.c"
 #line 308 "filter/f-inst.c"
 if (v1.type != (T_BOOL))
#line 308
  runtime("Argument 1 of %s must be of type %s, got type %s",
#line 308
	   f_instruction_name(what->fi_code), f_type_name(T_BOOL), f_type_name(v1.type));
#line 308
;
    #line 309 "filter/f-inst.c"
;
     
#line 310 "filter/f-inst.c"
;

    if (v1.val.i)
      
#line 313 "filter/f-inst.c"
do if (whati->fl2) {
#line 313
  fstk->estk[fstk->ecnt].pos = 0;
#line 313
  fstk->estk[fstk->ecnt].line = whati->fl2;
#line 313
  fstk->estk[fstk->ecnt].ventry = fstk->vcnt;
#line 313
  fstk->estk[fstk->ecnt].vbase = fstk->estk[fstk->ecnt-1].vbase;
#line 313
  fstk->estk[fstk->ecnt].emask = 0;
#line 313
  fstk->ecnt++;
#line 313
} while (0)
#line 313 "filter/f-inst.c"
;
    else
      do { res = v1; fstk->vcnt++; } while (0);
  }
  
  #undef whati
#line 317 "filter/f-inst.c"
  break;
#line 317

#line 317

#line 328 "filter/f-inst.c"
 /* Constructor for FI_OR */
#line 328
  case FI_OR:
#line 328
  #define whati (&(what->i_FI_OR))
#line 328
  if (fstk->vcnt < 1) runtime("Stack underflow");
#line 328
  fstk->vcnt -= 1;
#line 328
  #line 317 "filter/f-inst.c"
 {
    
#line 318 "filter/f-inst.c"
 #line 318 "filter/f-inst.c"
 if (v1.type != (T_BOOL))
#line 318
  runtime("Argument 1 of %s must be of type %s, got type %s",
#line 318
	   f_instruction_name(what->fi_code), f_type_name(T_BOOL), f_type_name(v1.type));
#line 318
;
    #line 319 "filter/f-inst.c"
;
     
#line 320 "filter/f-inst.c"
;

    if (!v1.val.i)
      
#line 323 "filter/f-inst.c"
do if (whati->fl2) {
#line 323
  fstk->estk[fstk->ecnt].pos = 0;
#line 323
  fstk->estk[fstk->ecnt].line = whati->fl2;
#line 323
  fstk->estk[fstk->ecnt].ventry = fstk->vcnt;
#line 323
  fstk->estk[fstk->ecnt].vbase = fstk->estk[fstk->ecnt-1].vbase;
#line 323
  fstk->estk[fstk->ecnt].emask = 0;
#line 323
  fstk->ecnt++;
#line 323
} while (0)
#line 323 "filter/f-inst.c"
;
    else
      do { res = v1; fstk->vcnt++; } while (0);
  }

  
  #undef whati
#line 328 "filter/f-inst.c"
  break;
#line 328

#line 328

#line 338 "filter/f-inst.c"
 /* Constructor for FI_PAIR_CONSTRUCT */
#line 338
  case FI_PAIR_CONSTRUCT:
#line 338
  #define whati (&(what->i_FI_PAIR_CONSTRUCT))
#line 338
  if (fstk->vcnt < 2) runtime("Stack underflow");
#line 338
  fstk->vcnt -= 2;
#line 338
  #line 328 "filter/f-inst.c"
 {
    
#line 329 "filter/f-inst.c"
 #line 329 "filter/f-inst.c"
 if (v1.type != (T_INT))
#line 329
  runtime("Argument 1 of %s must be of type %s, got type %s",
#line 329
	   f_instruction_name(what->fi_code), f_type_name(T_INT), f_type_name(v1.type));
#line 329
;
    
#line 330 "filter/f-inst.c"
 #line 330 "filter/f-inst.c"
 if (v2.type != (T_INT))
#line 330
  runtime("Argument 2 of %s must be of type %s, got type %s",
#line 330
	   f_instruction_name(what->fi_code), f_type_name(T_INT), f_type_name(v2.type));
#line 330
;
    uint u1 = v1.val.i;
    uint u2 = v2.val.i;
    if ((u1 > 0xFFFF) || (u2 > 0xFFFF))
      runtime( "Can't operate with value out of bounds in pair constructor" );
     
#line 335 "filter/f-inst.c"
 do { res =  (struct f_val) { .type = T_PAIR, .val.i = (u1 << 16) | u2 } ; fstk->vcnt++; } while (0);
  }

  
  #undef whati
#line 338 "filter/f-inst.c"
  break;
#line 338

#line 338

#line 378 "filter/f-inst.c"
 /* Constructor for FI_EC_CONSTRUCT */
#line 378
  case FI_EC_CONSTRUCT:
#line 378
  #define whati (&(what->i_FI_EC_CONSTRUCT))
#line 378
  if (fstk->vcnt < 2) runtime("Stack underflow");
#line 378
  fstk->vcnt -= 2;
#line 378
  #line 338 "filter/f-inst.c"
 {
    
#line 339 "filter/f-inst.c"
;
    
#line 340 "filter/f-inst.c"
 #line 340 "filter/f-inst.c"
 if (v2.type != (T_INT))
#line 340
  runtime("Argument 2 of %s must be of type %s, got type %s",
#line 340
	   f_instruction_name(what->fi_code), f_type_name(T_INT), f_type_name(v2.type));
#line 340
;

    #line 342 "filter/f-inst.c"
const enum ec_subtype ecs = whati->ecs
#line 342
;

    int ipv4_used;
    u32 key, val;

    if (v1.type == T_INT) {
      ipv4_used = 0; key = v1.val.i;
    }
    else if (v1.type == T_QUAD) {
      ipv4_used = 1; key = v1.val.i;
    }
    /* IP->Quad implicit conversion */
    else if (val_is_ip4(&v1)) {
      ipv4_used = 1; key = ipa_to_u32(v1.val.ip);
    }
    else
      runtime("Argument 1 of EC constructor must be integer or IPv4 address, got 0x%02x", v1.type);

    val = v2.val.i;

    if (ecs == EC_GENERIC)
       
#line 363 "filter/f-inst.c"
 do { res =  (struct f_val) { .type = T_EC, .val.ec = ec_generic(key, val) } ; fstk->vcnt++; } while (0);
    else if (ipv4_used)
      if (val <= 0xFFFF)
	 do { res =  (struct f_val) { .type = T_EC, .val.ec = ec_ip4(ecs, key, val) } ; fstk->vcnt++; } while (0);
      else
	runtime("4-byte value %u can't be used with IP-address key in extended community", val);
    else if (key < 0x10000)
       do { res =  (struct f_val) { .type = T_EC, .val.ec = ec_as2(ecs, key, val) } ; fstk->vcnt++; } while (0);
    else
      if (val <= 0xFFFF)
	 do { res =  (struct f_val) { .type = T_EC, .val.ec = ec_as4(ecs, key, val) } ; fstk->vcnt++; } while (0);
      else
	runtime("4-byte value %u can't be used with 4-byte ASN in extended community", val);
  }

  
  #undef whati
#line 378 "filter/f-inst.c"
  break;
#line 378

#line 378

#line 385 "filter/f-inst.c"
 /* Constructor for FI_LC_CONSTRUCT */
#line 385
  case FI_LC_CONSTRUCT:
#line 385
  #define whati (&(what->i_FI_LC_CONSTRUCT))
#line 385
  if (fstk->vcnt < 3) runtime("Stack underflow");
#line 385
  fstk->vcnt -= 3;
#line 385
  #line 378 "filter/f-inst.c"
 {
    
#line 379 "filter/f-inst.c"
 #line 379 "filter/f-inst.c"
 if (v1.type != (T_INT))
#line 379
  runtime("Argument 1 of %s must be of type %s, got type %s",
#line 379
	   f_instruction_name(what->fi_code), f_type_name(T_INT), f_type_name(v1.type));
#line 379
;
    
#line 380 "filter/f-inst.c"
 #line 380 "filter/f-inst.c"
 if (v2.type != (T_INT))
#line 380
  runtime("Argument 2 of %s must be of type %s, got type %s",
#line 380
	   f_instruction_name(what->fi_code), f_type_name(T_INT), f_type_name(v2.type));
#line 380
;
    
#line 381 "filter/f-inst.c"
 #line 381 "filter/f-inst.c"
 if (v3.type != (T_INT))
#line 381
  runtime("Argument 3 of %s must be of type %s, got type %s",
#line 381
	   f_instruction_name(what->fi_code), f_type_name(T_INT), f_type_name(v3.type));
#line 381
;
     
#line 382 "filter/f-inst.c"
 do { res =  (struct f_val) { .type = T_LC, .val.lc = (lcomm) { v1.val.i, v2.val.i, v3.val.i } } ; fstk->vcnt++; } while (0);
  }

  
  #undef whati
#line 385 "filter/f-inst.c"
  break;
#line 385

#line 385

#line 435 "filter/f-inst.c"
 /* Constructor for FI_PATHMASK_CONSTRUCT */
#line 435
  case FI_PATHMASK_CONSTRUCT:
#line 435
  #define whati (&(what->i_FI_PATHMASK_CONSTRUCT))
#line 435
  
#line 435
  #line 385 "filter/f-inst.c"
 {
    
#line 386 "filter/f-inst.c"

#line 386

#line 386
  if (fstk->vcnt < whati->varcount) runtime("Stack underflow");
#line 386
  fstk->vcnt -= whati->varcount;
#line 386

#line 386
;

    struct f_path_mask *pm = falloc(sizeof(struct f_path_mask) + whati->varcount * sizeof(struct f_path_mask_item));
    pm->len = whati->varcount;

    for (uint i=0; i<whati->varcount; i++) {
      switch (vv(i).type) {
	case T_PATH_MASK_ITEM:
	  if (vv(i).val.pmi.kind == PM_LOOP)
	  {
	    if (i == 0)
	      runtime("Path mask iterator '+' cannot be first");

	    /* We want PM_LOOP as prefix operator */
	    pm->item[i] = pm->item[i - 1];
	    pm->item[i - 1] = vv(i).val.pmi;
	    break;
	  }

	  pm->item[i] = vv(i).val.pmi;
	  break;

	case T_INT:
	  pm->item[i] = (struct f_path_mask_item) {
	    .asn = vv(i).val.i,
	    .kind = PM_ASN,
	  };
	  break;

	case T_SET:
	  if (!path_set_type(vv(i).val.t))
	    runtime("Only integer sets allowed in path mask");

	  pm->item[i] = (struct f_path_mask_item) {
	    .set = vv(i).val.t,
	    .kind = PM_ASN_SET,
	  };
	  break;

	default:
	  runtime( "Error resolving path mask template: value not an integer" );
      }
    }

     
#line 430 "filter/f-inst.c"
 do { res =  (struct f_val) { .type = T_PATH_MASK, .val.path_mask = pm } ; fstk->vcnt++; } while (0);
  }

/* Relational operators */

  
  #undef whati
#line 435 "filter/f-inst.c"
  break;
#line 435

#line 435

#line 442 "filter/f-inst.c"
 /* Constructor for FI_NEQ */
#line 442
  case FI_NEQ:
#line 442
  #define whati (&(what->i_FI_NEQ))
#line 442
  if (fstk->vcnt < 2) runtime("Stack underflow");
#line 442
  fstk->vcnt -= 2;
#line 442
  #line 435 "filter/f-inst.c"
 {
    
#line 436 "filter/f-inst.c"
;
    
#line 437 "filter/f-inst.c"
;
    #line 438 "filter/f-inst.c"
;
     
#line 439 "filter/f-inst.c"
 do { res =  (struct f_val) { .type = T_BOOL, .val.i = !val_same(&v1, &v2) } ; fstk->vcnt++; } while (0);
  }

  
  #undef whati
#line 442 "filter/f-inst.c"
  break;
#line 442

#line 442

#line 449 "filter/f-inst.c"
 /* Constructor for FI_EQ */
#line 449
  case FI_EQ:
#line 449
  #define whati (&(what->i_FI_EQ))
#line 449
  if (fstk->vcnt < 2) runtime("Stack underflow");
#line 449
  fstk->vcnt -= 2;
#line 449
  #line 442 "filter/f-inst.c"
 {
    
#line 443 "filter/f-inst.c"
;
    
#line 444 "filter/f-inst.c"
;
    #line 445 "filter/f-inst.c"
;
     
#line 446 "filter/f-inst.c"
 do { res =  (struct f_val) { .type = T_BOOL, .val.i = val_same(&v1, &v2) } ; fstk->vcnt++; } while (0);
  }

  
  #undef whati
#line 449 "filter/f-inst.c"
  break;
#line 449

#line 449

#line 460 "filter/f-inst.c"
 /* Constructor for FI_LT */
#line 460
  case FI_LT:
#line 460
  #define whati (&(what->i_FI_LT))
#line 460
  if (fstk->vcnt < 2) runtime("Stack underflow");
#line 460
  fstk->vcnt -= 2;
#line 460
  #line 449 "filter/f-inst.c"
 {
    
#line 450 "filter/f-inst.c"
;
    
#line 451 "filter/f-inst.c"
;
    #line 452 "filter/f-inst.c"
;

    int i = val_compare(&v1, &v2);
    if (i == F_CMP_ERROR)
      runtime( "Can't compare values of incompatible types" );
     
#line 457 "filter/f-inst.c"
 do { res =  (struct f_val) { .type = T_BOOL, .val.i = (i == -1) } ; fstk->vcnt++; } while (0);
  }

  
  #undef whati
#line 460 "filter/f-inst.c"
  break;
#line 460

#line 460

#line 471 "filter/f-inst.c"
 /* Constructor for FI_LTE */
#line 471
  case FI_LTE:
#line 471
  #define whati (&(what->i_FI_LTE))
#line 471
  if (fstk->vcnt < 2) runtime("Stack underflow");
#line 471
  fstk->vcnt -= 2;
#line 471
  #line 460 "filter/f-inst.c"
 {
    
#line 461 "filter/f-inst.c"
;
    
#line 462 "filter/f-inst.c"
;
    #line 463 "filter/f-inst.c"
;

    int i = val_compare(&v1, &v2);
    if (i == F_CMP_ERROR)
      runtime( "Can't compare values of incompatible types" );
     
#line 468 "filter/f-inst.c"
 do { res =  (struct f_val) { .type = T_BOOL, .val.i = (i != 1) } ; fstk->vcnt++; } while (0);
  }

  
  #undef whati
#line 471 "filter/f-inst.c"
  break;
#line 471

#line 471

#line 476 "filter/f-inst.c"
 /* Constructor for FI_NOT */
#line 476
  case FI_NOT:
#line 476
  #define whati (&(what->i_FI_NOT))
#line 476
  if (fstk->vcnt < 1) runtime("Stack underflow");
#line 476
  fstk->vcnt -= 1;
#line 476
  #line 471 "filter/f-inst.c"
 {
    
#line 472 "filter/f-inst.c"
 #line 472 "filter/f-inst.c"
 if (v1.type != (T_BOOL))
#line 472
  runtime("Argument 1 of %s must be of type %s, got type %s",
#line 472
	   f_instruction_name(what->fi_code), f_type_name(T_BOOL), f_type_name(v1.type));
#line 472
;
     
#line 473 "filter/f-inst.c"
 do { res =  (struct f_val) { .type = T_BOOL, .val.i = !v1.val.i } ; fstk->vcnt++; } while (0);
  }

  
  #undef whati
#line 476 "filter/f-inst.c"
  break;
#line 476

#line 476

#line 485 "filter/f-inst.c"
 /* Constructor for FI_MATCH */
#line 485
  case FI_MATCH:
#line 485
  #define whati (&(what->i_FI_MATCH))
#line 485
  if (fstk->vcnt < 2) runtime("Stack underflow");
#line 485
  fstk->vcnt -= 2;
#line 485
  #line 476 "filter/f-inst.c"
 {
    
#line 477 "filter/f-inst.c"
;
    
#line 478 "filter/f-inst.c"
;
    int i = val_in_range(&v1, &v2);
    if (i == F_CMP_ERROR)
      runtime( "~ applied on unknown type pair" );
     
#line 482 "filter/f-inst.c"
 do { res =  (struct f_val) { .type = T_BOOL, .val.i = !!i } ; fstk->vcnt++; } while (0);
  }

  
  #undef whati
#line 485 "filter/f-inst.c"
  break;
#line 485

#line 485

#line 494 "filter/f-inst.c"
 /* Constructor for FI_NOT_MATCH */
#line 494
  case FI_NOT_MATCH:
#line 494
  #define whati (&(what->i_FI_NOT_MATCH))
#line 494
  if (fstk->vcnt < 2) runtime("Stack underflow");
#line 494
  fstk->vcnt -= 2;
#line 494
  #line 485 "filter/f-inst.c"
 {
    
#line 486 "filter/f-inst.c"
;
    
#line 487 "filter/f-inst.c"
;
    int i = val_in_range(&v1, &v2);
    if (i == F_CMP_ERROR)
      runtime( "!~ applied on unknown type pair" );
     
#line 491 "filter/f-inst.c"
 do { res =  (struct f_val) { .type = T_BOOL, .val.i = !i } ; fstk->vcnt++; } while (0);
  }

  
  #undef whati
#line 494 "filter/f-inst.c"
  break;
#line 494

#line 494

#line 499 "filter/f-inst.c"
 /* Constructor for FI_DEFINED */
#line 499
  case FI_DEFINED:
#line 499
  #define whati (&(what->i_FI_DEFINED))
#line 499
  if (fstk->vcnt < 1) runtime("Stack underflow");
#line 499
  fstk->vcnt -= 1;
#line 499
  #line 494 "filter/f-inst.c"
 {
    
#line 495 "filter/f-inst.c"
;
     
#line 496 "filter/f-inst.c"
 do { res =  (struct f_val) { .type = T_BOOL, .val.i = (v1.type != T_VOID) && !val_is_undefined(v1) } ; fstk->vcnt++; } while (0);
  }

  
  #undef whati
#line 499 "filter/f-inst.c"
  break;
#line 499

#line 499

#line 500 "filter/f-inst.c"
 /* Constructor for FI_METHOD__T_NET__type */
#line 500
  case FI_METHOD__T_NET__type:
#line 500
  #define whati (&(what->i_FI_METHOD__T_NET__type))
#line 500
  if (fstk->vcnt < 1) runtime("Stack underflow");
#line 500
  fstk->vcnt -= 1;
#line 500
  #line 499 "filter/f-inst.c"
 {
#line 499
  
#line 499 "filter/f-inst.c"
 #line 499 "filter/f-inst.c"
 if (v1.type != (T_NET))
#line 499
  runtime("Argument 1 of %s must be of type %s, got type %s",
#line 499
	   f_instruction_name(what->fi_code), f_type_name(T_NET), f_type_name(v1.type));
#line 499
;
#line 499
    
#line 499 "filter/f-inst.c"
 do { res =  (struct f_val) { .type = T_ENUM_NET_TYPE, .val.i = v1.val.net->type } ; fstk->vcnt++; } while (0) 
#line 499
  #line 499 "filter/f-inst.c"
;
#line 499
};
  
  #undef whati
#line 500 "filter/f-inst.c"
  break;
#line 500

#line 500

#line 503 "filter/f-inst.c"
 /* Constructor for FI_METHOD__T_IP__is_v4 */
#line 503
  case FI_METHOD__T_IP__is_v4:
#line 503
  #define whati (&(what->i_FI_METHOD__T_IP__is_v4))
#line 503
  if (fstk->vcnt < 1) runtime("Stack underflow");
#line 503
  fstk->vcnt -= 1;
#line 503
  #line 500 "filter/f-inst.c"
 {
#line 500
  
#line 500 "filter/f-inst.c"
 #line 500 "filter/f-inst.c"
 if (v1.type != (T_IP))
#line 500
  runtime("Argument 1 of %s must be of type %s, got type %s",
#line 500
	   f_instruction_name(what->fi_code), f_type_name(T_IP), f_type_name(v1.type));
#line 500
;
#line 500
    
#line 500 "filter/f-inst.c"
 do { res =  (struct f_val) { .type = T_BOOL, .val.i = ipa_is_ip4(v1.val.ip) } ; fstk->vcnt++; } while (0) 
#line 500
  #line 500 "filter/f-inst.c"
;
#line 500
};

  /* Add initialized variable */
  
  #undef whati
#line 503 "filter/f-inst.c"
  break;
#line 503

#line 503

#line 516 "filter/f-inst.c"
 /* Constructor for FI_VAR_INIT */
#line 516
  case FI_VAR_INIT:
#line 516
  #define whati (&(what->i_FI_VAR_INIT))
#line 516
  if (fstk->vcnt < 1) runtime("Stack underflow");
#line 516
  fstk->vcnt -= 1;
#line 516
  #line 503 "filter/f-inst.c"
 {
    ;
    
#line 505 "filter/f-inst.c"
;
    #line 506 "filter/f-inst.c"
const struct symbol * sym = whati->sym
#line 506
;
    #line 507 "filter/f-inst.c"
 if (v1.type != (sym->class & 0xff))
#line 507
  runtime("Argument 1 of %s must be of type %s, got type %s",
#line 507
	   f_instruction_name(what->fi_code), f_type_name(sym->class & 0xff), f_type_name(v1.type));
#line 507
;

    /* New variable is always the last on stack */
    uint pos = curline.vbase + sym->offset;
    fstk->vstk[pos] = v1;
    fstk->vcnt = pos + 1;
  }

  /* Add uninitialized variable */
  
  #undef whati
#line 516 "filter/f-inst.c"
  break;
#line 516

#line 516

#line 527 "filter/f-inst.c"
 /* Constructor for FI_VAR_INIT0 */
#line 527
  case FI_VAR_INIT0:
#line 527
  #define whati (&(what->i_FI_VAR_INIT0))
#line 527
  
#line 527
  #line 516 "filter/f-inst.c"
 {
    ;
    #line 518 "filter/f-inst.c"
const struct symbol * sym = whati->sym
#line 518
;

    /* New variable is always the last on stack */
    uint pos = curline.vbase + sym->offset;
    fstk->vstk[pos] = val_empty(sym->class & 0xff);
    fstk->vcnt = pos + 1;
  }

  /* Set to indirect value prepared in v1 */
  
  #undef whati
#line 527 "filter/f-inst.c"
  break;
#line 527

#line 527

#line 536 "filter/f-inst.c"
 /* Constructor for FI_VAR_SET */
#line 536
  case FI_VAR_SET:
#line 536
  #define whati (&(what->i_FI_VAR_SET))
#line 536
  if (fstk->vcnt < 1) runtime("Stack underflow");
#line 536
  fstk->vcnt -= 1;
#line 536
  #line 527 "filter/f-inst.c"
 {
    ;
    
#line 529 "filter/f-inst.c"
;
    #line 530 "filter/f-inst.c"
const struct symbol * sym = whati->sym
#line 530
;
    #line 531 "filter/f-inst.c"
 if (v1.type != (sym->class & 0xff))
#line 531
  runtime("Argument 1 of %s must be of type %s, got type %s",
#line 531
	   f_instruction_name(what->fi_code), f_type_name(sym->class & 0xff), f_type_name(v1.type));
#line 531
;

    fstk->vstk[curline.vbase + sym->offset] = v1;
  }

  
  #undef whati
#line 536 "filter/f-inst.c"
  break;
#line 536

#line 536

#line 543 "filter/f-inst.c"
 /* Constructor for FI_VAR_GET */
#line 543
  case FI_VAR_GET:
#line 543
  #define whati (&(what->i_FI_VAR_GET))
#line 543
  
#line 543
  #line 536 "filter/f-inst.c"
 {
    #line 537 "filter/f-inst.c"
const struct symbol * sym = whati->sym
#line 537
;
    ;
     
#line 539 "filter/f-inst.c"
;
    do { res = fstk->vstk[curline.vbase + sym->offset]; fstk->vcnt++; } while (0);
  }

  
  #undef whati
#line 543 "filter/f-inst.c"
  break;
#line 543

#line 543

#line 556 "filter/f-inst.c"
 /* Constructor for FI_CONSTANT */
#line 556
  case FI_CONSTANT:
#line 556
  #define whati (&(what->i_FI_CONSTANT))
#line 556
  
#line 556
  #line 543 "filter/f-inst.c"
 {
    #line 544 "filter/f-inst.c"
const struct f_val val = whati->val
#line 550
;

     
#line 552 "filter/f-inst.c"
;
    do { res = val; fstk->vcnt++; } while (0);
  }

  
  #undef whati
#line 556 "filter/f-inst.c"
  break;
#line 556

#line 556

#line 557 "filter/f-inst.c"
 /* Constructor for FI_METHOD__T_PATH__empty */
#line 557
  case FI_METHOD__T_PATH__empty:
#line 557
  #define whati (&(what->i_FI_METHOD__T_PATH__empty))
#line 557
  if (fstk->vcnt < 1) runtime("Stack underflow");
#line 557
  fstk->vcnt -= 1;
#line 557
  #line 556 "filter/f-inst.c"
 {
#line 556
  
#line 556 "filter/f-inst.c"
 #line 556 "filter/f-inst.c"
 if (v1.type != (T_PATH))
#line 556
  runtime("Argument 1 of %s must be of type %s, got type %s",
#line 556
	   f_instruction_name(what->fi_code), f_type_name(T_PATH), f_type_name(v1.type));
#line 556
;
#line 556
    
#line 556 "filter/f-inst.c"
 do { res =  (struct f_val) { .type = T_PATH, .val.ad = &null_adata } ; fstk->vcnt++; } while (0) 
#line 556
  #line 556 "filter/f-inst.c"
;
#line 556
};
  
  #undef whati
#line 557 "filter/f-inst.c"
  break;
#line 557

#line 557

#line 558 "filter/f-inst.c"
 /* Constructor for FI_METHOD__T_CLIST__empty */
#line 558
  case FI_METHOD__T_CLIST__empty:
#line 558
  #define whati (&(what->i_FI_METHOD__T_CLIST__empty))
#line 558
  if (fstk->vcnt < 1) runtime("Stack underflow");
#line 558
  fstk->vcnt -= 1;
#line 558
  #line 557 "filter/f-inst.c"
 {
#line 557
  
#line 557 "filter/f-inst.c"
 #line 557 "filter/f-inst.c"
 if (v1.type != (T_CLIST))
#line 557
  runtime("Argument 1 of %s must be of type %s, got type %s",
#line 557
	   f_instruction_name(what->fi_code), f_type_name(T_CLIST), f_type_name(v1.type));
#line 557
;
#line 557
    
#line 557 "filter/f-inst.c"
 do { res =  (struct f_val) { .type = T_CLIST, .val.ad = &null_adata } ; fstk->vcnt++; } while (0) 
#line 557
  #line 557 "filter/f-inst.c"
;
#line 557
};
  
  #undef whati
#line 558 "filter/f-inst.c"
  break;
#line 558

#line 558

#line 559 "filter/f-inst.c"
 /* Constructor for FI_METHOD__T_ECLIST__empty */
#line 559
  case FI_METHOD__T_ECLIST__empty:
#line 559
  #define whati (&(what->i_FI_METHOD__T_ECLIST__empty))
#line 559
  if (fstk->vcnt < 1) runtime("Stack underflow");
#line 559
  fstk->vcnt -= 1;
#line 559
  #line 558 "filter/f-inst.c"
 {
#line 558
  
#line 558 "filter/f-inst.c"
 #line 558 "filter/f-inst.c"
 if (v1.type != (T_ECLIST))
#line 558
  runtime("Argument 1 of %s must be of type %s, got type %s",
#line 558
	   f_instruction_name(what->fi_code), f_type_name(T_ECLIST), f_type_name(v1.type));
#line 558
;
#line 558
    
#line 558 "filter/f-inst.c"
 do { res =  (struct f_val) { .type = T_ECLIST, .val.ad = &null_adata } ; fstk->vcnt++; } while (0) 
#line 558
  #line 558 "filter/f-inst.c"
;
#line 558
};
  
  #undef whati
#line 559 "filter/f-inst.c"
  break;
#line 559

#line 559

#line 562 "filter/f-inst.c"
 /* Constructor for FI_METHOD__T_LCLIST__empty */
#line 562
  case FI_METHOD__T_LCLIST__empty:
#line 562
  #define whati (&(what->i_FI_METHOD__T_LCLIST__empty))
#line 562
  if (fstk->vcnt < 1) runtime("Stack underflow");
#line 562
  fstk->vcnt -= 1;
#line 562
  #line 559 "filter/f-inst.c"
 {
#line 559
  
#line 559 "filter/f-inst.c"
 #line 559 "filter/f-inst.c"
 if (v1.type != (T_LCLIST))
#line 559
  runtime("Argument 1 of %s must be of type %s, got type %s",
#line 559
	   f_instruction_name(what->fi_code), f_type_name(T_LCLIST), f_type_name(v1.type));
#line 559
;
#line 559
    
#line 559 "filter/f-inst.c"
 do { res =  (struct f_val) { .type = T_LCLIST, .val.ad = &null_adata } ; fstk->vcnt++; } while (0) 
#line 559
  #line 559 "filter/f-inst.c"
;
#line 559
};

  /* Common loop begin instruction, always created by f_for_cycle() */
  
  #undef whati
#line 562 "filter/f-inst.c"
  break;
#line 562

#line 562

#line 584 "filter/f-inst.c"
 /* Constructor for FI_FOR_LOOP_START */
#line 584
  case FI_FOR_LOOP_START:
#line 584
  #define whati (&(what->i_FI_FOR_LOOP_START))
#line 584
  
#line 584
  #line 562 "filter/f-inst.c"
 {
    ;
    #line 564 "filter/f-inst.c"
const struct symbol * sym = whati->sym
#line 564
;

    /* Repeat the instruction which called us */
    ASSERT_DIE(fstk->ecnt > 1);
    prevline.pos--;

    /* There should be exactly three items on the value stack to be taken care of */
    fstk->vcnt += 3;

    /* And these should also stay there after we finish for the caller instruction */
    curline.ventry += 3;

    /* Assert the iterator variable positioning */
    ASSERT_DIE(curline.vbase + sym->offset == fstk->vcnt - 1);

    /* The result type declaration makes no sense here but is needed */
     
#line 580 "filter/f-inst.c"
;
  }

  /* Type-specific for_next iterators */
  
  #undef whati
#line 584 "filter/f-inst.c"
  break;
#line 584

#line 584

#line 593 "filter/f-inst.c"
 /* Constructor for FI_PATH_FOR_NEXT */
#line 593
  case FI_PATH_FOR_NEXT:
#line 593
  #define whati (&(what->i_FI_PATH_FOR_NEXT))
#line 593
  if (fstk->vcnt < 3) runtime("Stack underflow");
#line 593
  fstk->vcnt -= 3;
#line 593
  #line 584 "filter/f-inst.c"
 {
    ;
    
#line 586 "filter/f-inst.c"
 #line 586 "filter/f-inst.c"
 if (v1.type != (T_PATH))
#line 586
  runtime("Argument 1 of %s must be of type %s, got type %s",
#line 586
	   f_instruction_name(what->fi_code), f_type_name(T_PATH), f_type_name(v1.type));
#line 586
;
    if (as_path_walk(v1.val.ad, &v2.val.i, &v3.val.i))
      
#line 588 "filter/f-inst.c"
do if (whati->fl2) {
#line 588
  fstk->estk[fstk->ecnt].pos = 0;
#line 588
  fstk->estk[fstk->ecnt].line = whati->fl2;
#line 588
  fstk->estk[fstk->ecnt].ventry = fstk->vcnt;
#line 588
  fstk->estk[fstk->ecnt].vbase = fstk->estk[fstk->ecnt-1].vbase;
#line 588
  fstk->estk[fstk->ecnt].emask = 0;
#line 588
  fstk->ecnt++;
#line 588
} while (0)
#line 588 "filter/f-inst.c"
;

    #line 590 "filter/f-inst.c"
;
  }

  
  #undef whati
#line 593 "filter/f-inst.c"
  break;
#line 593

#line 593

#line 602 "filter/f-inst.c"
 /* Constructor for FI_CLIST_FOR_NEXT */
#line 602
  case FI_CLIST_FOR_NEXT:
#line 602
  #define whati (&(what->i_FI_CLIST_FOR_NEXT))
#line 602
  if (fstk->vcnt < 3) runtime("Stack underflow");
#line 602
  fstk->vcnt -= 3;
#line 602
  #line 593 "filter/f-inst.c"
 {
    ;
    
#line 595 "filter/f-inst.c"
 #line 595 "filter/f-inst.c"
 if (v1.type != (T_CLIST))
#line 595
  runtime("Argument 1 of %s must be of type %s, got type %s",
#line 595
	   f_instruction_name(what->fi_code), f_type_name(T_CLIST), f_type_name(v1.type));
#line 595
;
    if (int_set_walk(v1.val.ad, &v2.val.i, &v3.val.i))
      
#line 597 "filter/f-inst.c"
do if (whati->fl2) {
#line 597
  fstk->estk[fstk->ecnt].pos = 0;
#line 597
  fstk->estk[fstk->ecnt].line = whati->fl2;
#line 597
  fstk->estk[fstk->ecnt].ventry = fstk->vcnt;
#line 597
  fstk->estk[fstk->ecnt].vbase = fstk->estk[fstk->ecnt-1].vbase;
#line 597
  fstk->estk[fstk->ecnt].emask = 0;
#line 597
  fstk->ecnt++;
#line 597
} while (0)
#line 597 "filter/f-inst.c"
;

    #line 599 "filter/f-inst.c"
;
  }

  
  #undef whati
#line 602 "filter/f-inst.c"
  break;
#line 602

#line 602

#line 611 "filter/f-inst.c"
 /* Constructor for FI_ECLIST_FOR_NEXT */
#line 611
  case FI_ECLIST_FOR_NEXT:
#line 611
  #define whati (&(what->i_FI_ECLIST_FOR_NEXT))
#line 611
  if (fstk->vcnt < 3) runtime("Stack underflow");
#line 611
  fstk->vcnt -= 3;
#line 611
  #line 602 "filter/f-inst.c"
 {
    ;
    
#line 604 "filter/f-inst.c"
 #line 604 "filter/f-inst.c"
 if (v1.type != (T_ECLIST))
#line 604
  runtime("Argument 1 of %s must be of type %s, got type %s",
#line 604
	   f_instruction_name(what->fi_code), f_type_name(T_ECLIST), f_type_name(v1.type));
#line 604
;
    if (ec_set_walk(v1.val.ad, &v2.val.i, &v3.val.ec))
      
#line 606 "filter/f-inst.c"
do if (whati->fl2) {
#line 606
  fstk->estk[fstk->ecnt].pos = 0;
#line 606
  fstk->estk[fstk->ecnt].line = whati->fl2;
#line 606
  fstk->estk[fstk->ecnt].ventry = fstk->vcnt;
#line 606
  fstk->estk[fstk->ecnt].vbase = fstk->estk[fstk->ecnt-1].vbase;
#line 606
  fstk->estk[fstk->ecnt].emask = 0;
#line 606
  fstk->ecnt++;
#line 606
} while (0)
#line 606 "filter/f-inst.c"
;

    #line 608 "filter/f-inst.c"
;
  }

  
  #undef whati
#line 611 "filter/f-inst.c"
  break;
#line 611

#line 611

#line 620 "filter/f-inst.c"
 /* Constructor for FI_LCLIST_FOR_NEXT */
#line 620
  case FI_LCLIST_FOR_NEXT:
#line 620
  #define whati (&(what->i_FI_LCLIST_FOR_NEXT))
#line 620
  if (fstk->vcnt < 3) runtime("Stack underflow");
#line 620
  fstk->vcnt -= 3;
#line 620
  #line 611 "filter/f-inst.c"
 {
    ;
    
#line 613 "filter/f-inst.c"
 #line 613 "filter/f-inst.c"
 if (v1.type != (T_LCLIST))
#line 613
  runtime("Argument 1 of %s must be of type %s, got type %s",
#line 613
	   f_instruction_name(what->fi_code), f_type_name(T_LCLIST), f_type_name(v1.type));
#line 613
;
    if (lc_set_walk(v1.val.ad, &v2.val.i, &v3.val.lc))
      
#line 615 "filter/f-inst.c"
do if (whati->fl2) {
#line 615
  fstk->estk[fstk->ecnt].pos = 0;
#line 615
  fstk->estk[fstk->ecnt].line = whati->fl2;
#line 615
  fstk->estk[fstk->ecnt].ventry = fstk->vcnt;
#line 615
  fstk->estk[fstk->ecnt].vbase = fstk->estk[fstk->ecnt-1].vbase;
#line 615
  fstk->estk[fstk->ecnt].emask = 0;
#line 615
  fstk->ecnt++;
#line 615
} while (0)
#line 615 "filter/f-inst.c"
;

    #line 617 "filter/f-inst.c"
;
  }

  
  #undef whati
#line 620 "filter/f-inst.c"
  break;
#line 620

#line 620

#line 636 "filter/f-inst.c"
 /* Constructor for FI_ROUTES_BLOCK_FOR_NEXT */
#line 636
  case FI_ROUTES_BLOCK_FOR_NEXT:
#line 636
  #define whati (&(what->i_FI_ROUTES_BLOCK_FOR_NEXT))
#line 636
  if (fstk->vcnt < 3) runtime("Stack underflow");
#line 636
  fstk->vcnt -= 3;
#line 636
  #line 620 "filter/f-inst.c"
 {
    ;
    
#line 622 "filter/f-inst.c"
 #line 622 "filter/f-inst.c"
 if (v1.type != (T_ROUTES_BLOCK))
#line 622
  runtime("Argument 1 of %s must be of type %s, got type %s",
#line 622
	   f_instruction_name(what->fi_code), f_type_name(T_ROUTES_BLOCK), f_type_name(v1.type));
#line 622
;
    if (!v2.type)
      v2 = v1;

    if (v2.val.rte)
    {
      v3.val.rte = v2.val.rte;
      v2.val.rte = v2.val.rte->next;
      
#line 630 "filter/f-inst.c"
do if (whati->fl2) {
#line 630
  fstk->estk[fstk->ecnt].pos = 0;
#line 630
  fstk->estk[fstk->ecnt].line = whati->fl2;
#line 630
  fstk->estk[fstk->ecnt].ventry = fstk->vcnt;
#line 630
  fstk->estk[fstk->ecnt].vbase = fstk->estk[fstk->ecnt-1].vbase;
#line 630
  fstk->estk[fstk->ecnt].emask = 0;
#line 630
  fstk->ecnt++;
#line 630
} while (0)
#line 630 "filter/f-inst.c"
;
    }

    #line 633 "filter/f-inst.c"
;
  }

  
  #undef whati
#line 636 "filter/f-inst.c"
  break;
#line 636

#line 636

#line 644 "filter/f-inst.c"
 /* Constructor for FI_CONDITION */
#line 644
  case FI_CONDITION:
#line 644
  #define whati (&(what->i_FI_CONDITION))
#line 644
  if (fstk->vcnt < 1) runtime("Stack underflow");
#line 644
  fstk->vcnt -= 1;
#line 644
  #line 636 "filter/f-inst.c"
 {
    
#line 637 "filter/f-inst.c"
 #line 637 "filter/f-inst.c"
 if (v1.type != (T_BOOL))
#line 637
  runtime("Argument 1 of %s must be of type %s, got type %s",
#line 637
	   f_instruction_name(what->fi_code), f_type_name(T_BOOL), f_type_name(v1.type));
#line 637
;
    if (v1.val.i)
      
#line 639 "filter/f-inst.c"
do if (whati->fl2) {
#line 639
  fstk->estk[fstk->ecnt].pos = 0;
#line 639
  fstk->estk[fstk->ecnt].line = whati->fl2;
#line 639
  fstk->estk[fstk->ecnt].ventry = fstk->vcnt;
#line 639
  fstk->estk[fstk->ecnt].vbase = fstk->estk[fstk->ecnt-1].vbase;
#line 639
  fstk->estk[fstk->ecnt].emask = 0;
#line 639
  fstk->ecnt++;
#line 639
} while (0)
#line 639 "filter/f-inst.c"
;
    else
      
#line 641 "filter/f-inst.c"
do if (whati->fl3) {
#line 641
  fstk->estk[fstk->ecnt].pos = 0;
#line 641
  fstk->estk[fstk->ecnt].line = whati->fl3;
#line 641
  fstk->estk[fstk->ecnt].ventry = fstk->vcnt;
#line 641
  fstk->estk[fstk->ecnt].vbase = fstk->estk[fstk->ecnt-1].vbase;
#line 641
  fstk->estk[fstk->ecnt].emask = 0;
#line 641
  fstk->ecnt++;
#line 641
} while (0)
#line 641 "filter/f-inst.c"
;
  }

  
  #undef whati
#line 644 "filter/f-inst.c"
  break;
#line 644

#line 644

#line 652 "filter/f-inst.c"
 /* Constructor for FI_PRINT */
#line 652
  case FI_PRINT:
#line 652
  #define whati (&(what->i_FI_PRINT))
#line 652
  if (fstk->vcnt < 1) runtime("Stack underflow");
#line 652
  fstk->vcnt -= 1;
#line 652
  #line 644 "filter/f-inst.c"
 {
    ;
    
#line 646 "filter/f-inst.c"
;

    if (!(fs->flags & FF_SILENT))
      val_format(&v1, &fs->buf);
  }

  
  #undef whati
#line 652 "filter/f-inst.c"
  break;
#line 652

#line 652

#line 659 "filter/f-inst.c"
 /* Constructor for FI_FLUSH */
#line 659
  case FI_FLUSH:
#line 659
  #define whati (&(what->i_FI_FLUSH))
#line 659
  
#line 659
  #line 652 "filter/f-inst.c"
 {
    ;
    if (!(fs->flags & FF_SILENT))
      /* After log_commit, the buffer is reset */
      log_commit(*L_INFO, &fs->buf);
  }

  
  #undef whati
#line 659 "filter/f-inst.c"
  break;
#line 659

#line 659

#line 673 "filter/f-inst.c"
 /* Constructor for FI_DIE */
#line 673
  case FI_DIE:
#line 673
  #define whati (&(what->i_FI_DIE))
#line 673
  
#line 673
  #line 659 "filter/f-inst.c"
 {
    ;
    #line 661 "filter/f-inst.c"
const enum filter_return fret = whati->fret
#line 661
;

    switch (whati->fret) {
    case F_ACCEPT:	/* Should take care about turning ACCEPT into MODIFY */
    case F_ERROR:
    case F_REJECT:	/* Maybe print complete route along with reason to reject route? */
      return fret;	/* We have to return now, no more processing. */
    default:
      bug( "unknown return type: Can't happen");
    }
  }

  
  #undef whati
#line 673 "filter/f-inst.c"
  break;
#line 673

#line 673

#line 713 "filter/f-inst.c"
 /* Constructor for FI_RTA_GET */
#line 713
  case FI_RTA_GET:
#line 713
  #define whati (&(what->i_FI_RTA_GET))
#line 713
  if (fstk->vcnt < 1) runtime("Stack underflow");
#line 713
  fstk->vcnt -= 1;
#line 713
  #line 673 "filter/f-inst.c"
 {
    {
      do { if (!fs->rte) runtime("No route to access"); } while (0);
      
#line 676 "filter/f-inst.c"
 #line 676 "filter/f-inst.c"
 if (v1.type != (T_ROUTE))
#line 676
  runtime("Argument 1 of %s must be of type %s, got type %s",
#line 676
	   f_instruction_name(what->fi_code), f_type_name(T_ROUTE), f_type_name(v1.type));
#line 676
;
      #line 677 "filter/f-inst.c"
const struct f_static_attr sa = whati->sa
#line 677
;

      struct rta *rta = v1.val.rte ? v1.val.rte->attrs : (*fs->rte)->attrs;

      switch (sa.sa_code)
      {
      case SA_FROM:	 
#line 683 "filter/f-inst.c"
 do { res =  (struct f_val) { .type = sa.f_type, .val.ip = rta->from } ; fstk->vcnt++; } while (0); break;
      case SA_GW:	 do { res =  (struct f_val) { .type = sa.f_type, .val.ip = rta->nh.gw } ; fstk->vcnt++; } while (0); break;
      case SA_NET:	 do { res =  (struct f_val) { .type = sa.f_type, .val.net = (*fs->rte)->net->n.addr } ; fstk->vcnt++; } while (0); break;
      case SA_PROTO:	 do { res =  (struct f_val) { .type = sa.f_type, .val.s = (*fs->rte)->src->proto->name } ; fstk->vcnt++; } while (0); break;
      case SA_SOURCE:	 do { res =  (struct f_val) { .type = sa.f_type, .val.i = rta->source } ; fstk->vcnt++; } while (0); break;
      case SA_SCOPE:	 do { res =  (struct f_val) { .type = sa.f_type, .val.i = rta->scope } ; fstk->vcnt++; } while (0); break;
      case SA_DEST:	 do { res =  (struct f_val) { .type = sa.f_type, .val.i = rta->dest } ; fstk->vcnt++; } while (0); break;
      case SA_IFNAME:	 do { res =  (struct f_val) { .type = sa.f_type, .val.s = rta->nh.iface ? rta->nh.iface->name : "" } ; fstk->vcnt++; } while (0); break;
      case SA_IFINDEX:	 do { res =  (struct f_val) { .type = sa.f_type, .val.i = rta->nh.iface ? rta->nh.iface->index : 0 } ; fstk->vcnt++; } while (0); break;
      case SA_WEIGHT:	 do { res =  (struct f_val) { .type = sa.f_type, .val.i = rta->nh.weight + 1 } ; fstk->vcnt++; } while (0); break;
      case SA_PREF:	 do { res =  (struct f_val) { .type = sa.f_type, .val.i = rta->pref } ; fstk->vcnt++; } while (0); break;
      case SA_GW_MPLS:	 do { res =  (struct f_val) { .type = sa.f_type, .val.i = rta->nh.labels ? rta->nh.label[0] : MPLS_NULL } ; fstk->vcnt++; } while (0); break;
      case SA_GW_MPLS_STACK:
        {
	  uint len = rta->nh.labels * sizeof(u32);
	  struct adata *list = falloc(sizeof(struct adata) + len);
	  list->length = len;
	  memcpy(list->data, rta->nh.label, len);
	   do { res =  (struct f_val) { .type = sa.f_type, .val.ad = list } ; fstk->vcnt++; } while (0);
	  break;
	}

      case SA_ONLINK:	 do { res =  (struct f_val) { .type = sa.f_type, .val.i = rta->nh.flags & RNF_ONLINK ? 1 : 0 } ; fstk->vcnt++; } while (0); break;

      default:
	bug("Invalid static attribute access (%u/%u)", sa.f_type, sa.sa_code);
      }
    }
  }

  
  #undef whati
#line 713 "filter/f-inst.c"
  break;
#line 713

#line 713

#line 858 "filter/f-inst.c"
 /* Constructor for FI_RTA_SET */
#line 858
  case FI_RTA_SET:
#line 858
  #define whati (&(what->i_FI_RTA_SET))
#line 858
  if (fstk->vcnt < 1) runtime("Stack underflow");
#line 858
  fstk->vcnt -= 1;
#line 858
  #line 713 "filter/f-inst.c"
 {
    do { if (!fs->rte) runtime("No route to access"); } while (0);
    
#line 715 "filter/f-inst.c"
;
    #line 716 "filter/f-inst.c"
const struct f_static_attr sa = whati->sa
#line 716
;
    #line 717 "filter/f-inst.c"
 if (v1.type != (sa.f_type))
#line 717
  runtime("Argument 1 of %s must be of type %s, got type %s",
#line 717
	   f_instruction_name(what->fi_code), f_type_name(sa.f_type), f_type_name(v1.type));
#line 717
;

    f_rta_cow(fs);
    {
      struct rta *rta = (*fs->rte)->attrs;

      switch (sa.sa_code)
      {
      case SA_FROM:
	rta->from = v1.val.ip;
	break;

      case SA_GW:
	{
	  ip_addr ip = v1.val.ip;
	  struct iface *ifa = ipa_is_link_local(ip) || (rta->nh.flags & RNF_ONLINK) ? rta->nh.iface : NULL;
	  neighbor *n = neigh_find((*fs->rte)->src->proto, ip, ifa, (rta->nh.flags & RNF_ONLINK) ? NEF_ONLINK : 0);
	  if (!n || (n->scope == SCOPE_HOST))
	    runtime( "Invalid gw address" );

	  rta->dest = RTD_UNICAST;
	  rta->nh.gw = ip;
	  rta->nh.iface = n->iface;
	  rta->nh.next = NULL;
	  rta->hostentry = NULL;
	  rta->nh.labels = 0;
	}
	break;

      case SA_SCOPE:
	rta->scope = v1.val.i;
	break;

      case SA_DEST:
	{
	  int i = v1.val.i;
	  if ((i != RTD_BLACKHOLE) && (i != RTD_UNREACHABLE) && (i != RTD_PROHIBIT))
	    runtime( "Destination can be changed only to blackhole, unreachable or prohibit" );

	  rta->dest = i;
	  rta->nh.gw = IPA_NONE;
	  rta->nh.iface = NULL;
	  rta->nh.next = NULL;
	  rta->hostentry = NULL;
	  rta->nh.labels = 0;
	}
	break;

      case SA_IFNAME:
	{
	  struct iface *ifa = if_find_by_name(v1.val.s);
	  if (!ifa)
	    runtime( "Invalid iface name" );

	  rta->dest = RTD_UNICAST;
	  rta->nh.gw = IPA_NONE;
	  rta->nh.iface = ifa;
	  rta->nh.next = NULL;
	  rta->hostentry = NULL;
	  rta->nh.labels = 0;
	}
	break;

      case SA_GW_MPLS:
	{
	  if (v1.val.i >= 0x100000)
	    runtime( "Invalid MPLS label" );

	  if (v1.val.i != MPLS_NULL)
	  {
	    rta->nh.label[0] = v1.val.i;
	    rta->nh.labels = 1;
	  }
	  else
	    rta->nh.labels = 0;

	  rta->nh.labels_orig = rta->hostentry ? rta->nh.labels : 0;
	}
	break;

      case SA_GW_MPLS_STACK:
	{
	  int len = int_set_get_size(v1.val.ad);
	  u32 *l = int_set_get_data(v1.val.ad);

	  if (len > MPLS_MAX_LABEL_STACK)
	    runtime("Too many MPLS labels in stack (%d)", len);

	  int i;
	  for (i = 0; i < len; i++)
	  {
	    u32 label = l[i];

	    if (label >= 0x100000)
	      runtime("Invalid MPLS label (%u)", label);

	    /* Ignore rest of label stack if implicit-NULL label (3) is set */
	    if (label == MPLS_NULL)
	      break;

	    rta->nh.label[i] = label;
	  }

	  rta->nh.labels = i;
	  rta->nh.labels_orig = rta->hostentry ? i : 0;
	}
	break;

      case SA_WEIGHT:
        {
	  int i = v1.val.i;
	  if (i < 1 || i > 256)
	    runtime( "Setting weight value out of bounds" );
	  if (rta->dest != RTD_UNICAST)
	    runtime( "Setting weight needs regular nexthop " );

	  /* Set weight on all next hops */
	  for (struct nexthop *nh = &rta->nh; nh; nh = nh->next)
	    nh->weight = i - 1;
        }
	break;

      case SA_PREF:
	rta->pref = v1.val.i;
	break;

      case SA_ONLINK:
	{
	  if (v1.val.i)
	    rta->nh.flags |= RNF_ONLINK;
	  else
	    rta->nh.flags &= ~RNF_ONLINK;
	}
	break;

      default:
	bug("Invalid static attribute access (%u/%u)", sa.f_type, sa.sa_code);
      }
    }
  }

  
  #undef whati
#line 858 "filter/f-inst.c"
  break;
#line 858

#line 858

#line 913 "filter/f-inst.c"
 /* Constructor for FI_EA_GET */
#line 913
  case FI_EA_GET:
#line 913
  #define whati (&(what->i_FI_EA_GET))
#line 913
  if (fstk->vcnt < 1) runtime("Stack underflow");
#line 913
  fstk->vcnt -= 1;
#line 913
  #line 858 "filter/f-inst.c"
 {	/* Access to extended attributes */
    do { if (!fs->rte) runtime("No route to access"); } while (0);
    ACCESS_EATTRS;
    
#line 861 "filter/f-inst.c"
 #line 861 "filter/f-inst.c"
 if (v1.type != (T_ROUTE))
#line 861
  runtime("Argument 1 of %s must be of type %s, got type %s",
#line 861
	   f_instruction_name(what->fi_code), f_type_name(T_ROUTE), f_type_name(v1.type));
#line 861
;
    #line 862 "filter/f-inst.c"
const struct f_dynamic_attr da = whati->da
#line 862
;
     
#line 863 "filter/f-inst.c"
;
    {
      struct ea_list *eal = v1.val.rte ? v1.val.rte->attrs->eattrs : *fs->eattrs;
      eattr *e = ea_find(eal, da.ea_code);

      if (!e) {
	do { res = val_empty(da.f_type); fstk->vcnt++; } while (0);
	break;
      }

      switch (e->type & EAF_TYPE_MASK) {
      case EAF_TYPE_INT:
	do { res =  (struct f_val) { .type = da.f_type, .val.i = e->u.data } ; fstk->vcnt++; } while (0);
	break;
      case EAF_TYPE_ROUTER_ID:
	do { res =  (struct f_val) { .type = T_QUAD, .val.i = e->u.data } ; fstk->vcnt++; } while (0);
	break;
      case EAF_TYPE_OPAQUE:
	if (da.f_type == T_ENUM_EMPTY)
	  do { res =  (struct f_val) { .type = T_ENUM_EMPTY, .val.i = 0 } ; fstk->vcnt++; } while (0);
	else
	  do { res =  (struct f_val) { .type = T_BYTESTRING, .val.ad = e->u.ptr } ; fstk->vcnt++; } while (0);
	break;
      case EAF_TYPE_IP_ADDRESS:
	do { res =  (struct f_val) { .type = T_IP, .val.ip = *((ip_addr *) e->u.ptr->data) } ; fstk->vcnt++; } while (0);
	break;
      case EAF_TYPE_AS_PATH:
	do { res =  (struct f_val) { .type = T_PATH, .val.ad = e->u.ptr } ; fstk->vcnt++; } while (0);
	break;
      case EAF_TYPE_BITFIELD:
	do { res =  (struct f_val) { .type = T_BOOL, .val.i = !!(e->u.data & (1u << da.bit)) } ; fstk->vcnt++; } while (0);
	break;
      case EAF_TYPE_INT_SET:
	do { res =  (struct f_val) { .type = T_CLIST, .val.ad = e->u.ptr } ; fstk->vcnt++; } while (0);
	break;
      case EAF_TYPE_EC_SET:
	do { res =  (struct f_val) { .type = T_ECLIST, .val.ad = e->u.ptr } ; fstk->vcnt++; } while (0);
	break;
      case EAF_TYPE_LC_SET:
	do { res =  (struct f_val) { .type = T_LCLIST, .val.ad = e->u.ptr } ; fstk->vcnt++; } while (0);
	break;
      case EAF_TYPE_STRING:
	do { res =  (struct f_val) { .type = T_STRING, .val.s = (const char *) e->u.ptr->data } ; fstk->vcnt++; } while (0);
	break;
      default:
	bug("Unknown dynamic attribute type");
      }
    }
  }

  
  #undef whati
#line 913 "filter/f-inst.c"
  break;
#line 913

#line 913

#line 989 "filter/f-inst.c"
 /* Constructor for FI_EA_SET */
#line 989
  case FI_EA_SET:
#line 989
  #define whati (&(what->i_FI_EA_SET))
#line 989
  if (fstk->vcnt < 1) runtime("Stack underflow");
#line 989
  fstk->vcnt -= 1;
#line 989
  #line 913 "filter/f-inst.c"
 {
    do { if (!fs->rte) runtime("No route to access"); } while (0);
    ACCESS_EATTRS;
    
#line 916 "filter/f-inst.c"
;
    #line 917 "filter/f-inst.c"
const struct f_dynamic_attr da = whati->da
#line 917
;
    #line 918 "filter/f-inst.c"
 if (v1.type != (da.f_type))
#line 918
  runtime("Argument 1 of %s must be of type %s, got type %s",
#line 918
	   f_instruction_name(what->fi_code), f_type_name(da.f_type), f_type_name(v1.type));
#line 918
;

    ;
#line 925 "filter/f-inst.c"
    {
      struct ea_list *l = lp_alloc(fs->pool, sizeof(struct ea_list) + sizeof(eattr));

      l->next = NULL;
      l->flags = EALF_SORTED;
      l->count = 1;
      l->attrs[0].id = da.ea_code;
      l->attrs[0].flags = da.flags;
      l->attrs[0].type = da.type;
      l->attrs[0].originated = 1;
      l->attrs[0].fresh = 1;
      l->attrs[0].undef = 0;

      switch (da.type) {
      case EAF_TYPE_INT:
      case EAF_TYPE_ROUTER_ID:
	l->attrs[0].u.data = v1.val.i;
	break;

      case EAF_TYPE_IP_ADDRESS:;
	int len = sizeof(ip_addr);
	struct adata *ad = lp_alloc(fs->pool, sizeof(struct adata) + len);
	ad->length = len;
	(* (ip_addr *) ad->data) = v1.val.ip;
	l->attrs[0].u.ptr = ad;
	break;

      case EAF_TYPE_OPAQUE:
      case EAF_TYPE_AS_PATH:
      case EAF_TYPE_INT_SET:
      case EAF_TYPE_EC_SET:
      case EAF_TYPE_LC_SET:
	l->attrs[0].u.ptr = v1.val.ad;
	break;

      case EAF_TYPE_STRING:;
	struct adata *d = lp_alloc_adata(fs->pool, strlen(v1.val.s) + 1);
	memcpy(d->data, v1.val.s, d->length);
	l->attrs[0].u.ptr = d;
	break;

      case EAF_TYPE_BITFIELD:
	{
	  /* First, we have to find the old value */
	  eattr *e = ea_find(*fs->eattrs, da.ea_code);
	  u32 data = e ? e->u.data : 0;

	  if (v1.val.i)
	    l->attrs[0].u.data = data | (1u << da.bit);
	  else
	    l->attrs[0].u.data = data & ~(1u << da.bit);
	}
	break;

      default:
	bug("Unknown dynamic attribute type");
      }

      f_rta_cow(fs);
      l->next = *fs->eattrs;
      *fs->eattrs = l;
    }
  }

  
  #undef whati
#line 989 "filter/f-inst.c"
  break;
#line 989

#line 989

#line 999 "filter/f-inst.c"
 /* Constructor for FI_EA_UNSET */
#line 999
  case FI_EA_UNSET:
#line 999
  #define whati (&(what->i_FI_EA_UNSET))
#line 999
  
#line 999
  #line 989 "filter/f-inst.c"
 {
    #line 990 "filter/f-inst.c"
const struct f_dynamic_attr da = whati->da
#line 990
;
    do { if (!fs->rte) runtime("No route to access"); } while (0);
    ACCESS_EATTRS;

    f_rta_cow(fs);
    ea_unset_attr(fs->eattrs, fs->pool, 1, da.ea_code);
  }

  /* Get length of */
  
  #undef whati
#line 999 "filter/f-inst.c"
  break;
#line 999

#line 999

#line 1000 "filter/f-inst.c"
 /* Constructor for FI_METHOD__T_NET__len */
#line 1000
  case FI_METHOD__T_NET__len:
#line 1000
  #define whati (&(what->i_FI_METHOD__T_NET__len))
#line 1000
  if (fstk->vcnt < 1) runtime("Stack underflow");
#line 1000
  fstk->vcnt -= 1;
#line 1000
  #line 999 "filter/f-inst.c"
 {
#line 999
  
#line 999 "filter/f-inst.c"
 #line 999 "filter/f-inst.c"
 if (v1.type != (T_NET))
#line 999
  runtime("Argument 1 of %s must be of type %s, got type %s",
#line 999
	   f_instruction_name(what->fi_code), f_type_name(T_NET), f_type_name(v1.type));
#line 999
;
#line 999
    
#line 999 "filter/f-inst.c"
 do { res =  (struct f_val) { .type = T_INT, .val.i = net_pxlen(v1.val.net) } ; fstk->vcnt++; } while (0) 
#line 999
  #line 999 "filter/f-inst.c"
;
#line 999
};
  
  #undef whati
#line 1000 "filter/f-inst.c"
  break;
#line 1000

#line 1000

#line 1001 "filter/f-inst.c"
 /* Constructor for FI_METHOD__T_PATH__len */
#line 1001
  case FI_METHOD__T_PATH__len:
#line 1001
  #define whati (&(what->i_FI_METHOD__T_PATH__len))
#line 1001
  if (fstk->vcnt < 1) runtime("Stack underflow");
#line 1001
  fstk->vcnt -= 1;
#line 1001
  #line 1000 "filter/f-inst.c"
 {
#line 1000
  
#line 1000 "filter/f-inst.c"
 #line 1000 "filter/f-inst.c"
 if (v1.type != (T_PATH))
#line 1000
  runtime("Argument 1 of %s must be of type %s, got type %s",
#line 1000
	   f_instruction_name(what->fi_code), f_type_name(T_PATH), f_type_name(v1.type));
#line 1000
;
#line 1000
    
#line 1000 "filter/f-inst.c"
 do { res =  (struct f_val) { .type = T_INT, .val.i = as_path_getlen(v1.val.ad) } ; fstk->vcnt++; } while (0) 
#line 1000
  #line 1000 "filter/f-inst.c"
;
#line 1000
};
  
  #undef whati
#line 1001 "filter/f-inst.c"
  break;
#line 1001

#line 1001

#line 1002 "filter/f-inst.c"
 /* Constructor for FI_METHOD__T_CLIST__len */
#line 1002
  case FI_METHOD__T_CLIST__len:
#line 1002
  #define whati (&(what->i_FI_METHOD__T_CLIST__len))
#line 1002
  if (fstk->vcnt < 1) runtime("Stack underflow");
#line 1002
  fstk->vcnt -= 1;
#line 1002
  #line 1001 "filter/f-inst.c"
 {
#line 1001
  
#line 1001 "filter/f-inst.c"
 #line 1001 "filter/f-inst.c"
 if (v1.type != (T_CLIST))
#line 1001
  runtime("Argument 1 of %s must be of type %s, got type %s",
#line 1001
	   f_instruction_name(what->fi_code), f_type_name(T_CLIST), f_type_name(v1.type));
#line 1001
;
#line 1001
    
#line 1001 "filter/f-inst.c"
 do { res =  (struct f_val) { .type = T_INT, .val.i = int_set_get_size(v1.val.ad) } ; fstk->vcnt++; } while (0) 
#line 1001
  #line 1001 "filter/f-inst.c"
;
#line 1001
};
  
  #undef whati
#line 1002 "filter/f-inst.c"
  break;
#line 1002

#line 1002

#line 1003 "filter/f-inst.c"
 /* Constructor for FI_METHOD__T_ECLIST__len */
#line 1003
  case FI_METHOD__T_ECLIST__len:
#line 1003
  #define whati (&(what->i_FI_METHOD__T_ECLIST__len))
#line 1003
  if (fstk->vcnt < 1) runtime("Stack underflow");
#line 1003
  fstk->vcnt -= 1;
#line 1003
  #line 1002 "filter/f-inst.c"
 {
#line 1002
  
#line 1002 "filter/f-inst.c"
 #line 1002 "filter/f-inst.c"
 if (v1.type != (T_ECLIST))
#line 1002
  runtime("Argument 1 of %s must be of type %s, got type %s",
#line 1002
	   f_instruction_name(what->fi_code), f_type_name(T_ECLIST), f_type_name(v1.type));
#line 1002
;
#line 1002
    
#line 1002 "filter/f-inst.c"
 do { res =  (struct f_val) { .type = T_INT, .val.i = ec_set_get_size(v1.val.ad) } ; fstk->vcnt++; } while (0) 
#line 1002
  #line 1002 "filter/f-inst.c"
;
#line 1002
};
  
  #undef whati
#line 1003 "filter/f-inst.c"
  break;
#line 1003

#line 1003

#line 1005 "filter/f-inst.c"
 /* Constructor for FI_METHOD__T_LCLIST__len */
#line 1005
  case FI_METHOD__T_LCLIST__len:
#line 1005
  #define whati (&(what->i_FI_METHOD__T_LCLIST__len))
#line 1005
  if (fstk->vcnt < 1) runtime("Stack underflow");
#line 1005
  fstk->vcnt -= 1;
#line 1005
  #line 1003 "filter/f-inst.c"
 {
#line 1003
  
#line 1003 "filter/f-inst.c"
 #line 1003 "filter/f-inst.c"
 if (v1.type != (T_LCLIST))
#line 1003
  runtime("Argument 1 of %s must be of type %s, got type %s",
#line 1003
	   f_instruction_name(what->fi_code), f_type_name(T_LCLIST), f_type_name(v1.type));
#line 1003
;
#line 1003
    
#line 1003 "filter/f-inst.c"
 do { res =  (struct f_val) { .type = T_INT, .val.i = lc_set_get_size(v1.val.ad) } ; fstk->vcnt++; } while (0) 
#line 1003
  #line 1003 "filter/f-inst.c"
;
#line 1003
};

  
  #undef whati
#line 1005 "filter/f-inst.c"
  break;
#line 1005

#line 1005

#line 1041 "filter/f-inst.c"
 /* Constructor for FI_NET_SRC */
#line 1041
  case FI_NET_SRC:
#line 1041
  #define whati (&(what->i_FI_NET_SRC))
#line 1041
  if (fstk->vcnt < 1) runtime("Stack underflow");
#line 1041
  fstk->vcnt -= 1;
#line 1041
  #line 1005 "filter/f-inst.c"
 { 	/* Get src prefix */
    
#line 1006 "filter/f-inst.c"
 #line 1006 "filter/f-inst.c"
 if (v1.type != (T_NET))
#line 1006
  runtime("Argument 1 of %s must be of type %s, got type %s",
#line 1006
	   f_instruction_name(what->fi_code), f_type_name(T_NET), f_type_name(v1.type));
#line 1006
;
    #line 1007 "filter/f-inst.c"
;

    net_addr_union *net = (void *) v1.val.net;
    net_addr *src = falloc(sizeof(net_addr_ip6));
    const byte *part;

    switch(v1.val.net->type) {
    case NET_FLOW4:
      part = flow4_get_part(&net->flow4, FLOW_TYPE_SRC_PREFIX);
      if (part)
	net_fill_ip4(src, flow_read_ip4_part(part), flow_read_pxlen(part));
      else
	net_fill_ip4(src, IP4_NONE, 0);
      break;

    case NET_FLOW6:
      part = flow6_get_part(&net->flow6, FLOW_TYPE_SRC_PREFIX);
      if (part)
	net_fill_ip6(src, flow_read_ip6_part(part), flow_read_pxlen(part));
      else
	net_fill_ip6(src, IP6_NONE, 0);
      break;

    case NET_IP6_SADR:
      net_fill_ip6(src, net->ip6_sadr.src_prefix, net->ip6_sadr.src_pxlen);
      break;

    default:
      runtime( "Flow or SADR expected" );
    }

     
#line 1038 "filter/f-inst.c"
 do { res =  (struct f_val) { .type = T_NET, .val.net = src } ; fstk->vcnt++; } while (0);
  }

  
  #undef whati
#line 1041 "filter/f-inst.c"
  break;
#line 1041

#line 1041

#line 1078 "filter/f-inst.c"
 /* Constructor for FI_NET_DST */
#line 1078
  case FI_NET_DST:
#line 1078
  #define whati (&(what->i_FI_NET_DST))
#line 1078
  if (fstk->vcnt < 1) runtime("Stack underflow");
#line 1078
  fstk->vcnt -= 1;
#line 1078
  #line 1041 "filter/f-inst.c"
 { 	/* Get dst prefix */
    
#line 1042 "filter/f-inst.c"
 #line 1042 "filter/f-inst.c"
 if (v1.type != (T_NET))
#line 1042
  runtime("Argument 1 of %s must be of type %s, got type %s",
#line 1042
	   f_instruction_name(what->fi_code), f_type_name(T_NET), f_type_name(v1.type));
#line 1042
;
    #line 1043 "filter/f-inst.c"
;

    net_addr_union *net = (void *) v1.val.net;
    net_addr *dst = falloc(sizeof(net_addr_ip6));
    const byte *part;

    switch(v1.val.net->type) {
    case NET_FLOW4:
      part = flow4_get_part(&net->flow4, FLOW_TYPE_DST_PREFIX);
      if (part)
	net_fill_ip4(dst, flow_read_ip4_part(part), flow_read_pxlen(part));
      else
	net_fill_ip4(dst, IP4_NONE, 0);
      break;

    case NET_FLOW6:
      part = flow6_get_part(&net->flow6, FLOW_TYPE_DST_PREFIX);
      if (part)
	net_fill_ip6(dst, flow_read_ip6_part(part), flow_read_pxlen(part));
      else
	net_fill_ip6(dst, IP6_NONE, 0);
      break;

    case NET_IP6_SADR:
      net_fill_ip6(dst, net->ip6_sadr.dst_prefix, net->ip6_sadr.dst_pxlen);
      break;

    default:
      runtime( "Flow or SADR expected" );
    }

     
#line 1074 "filter/f-inst.c"
 do { res =  (struct f_val) { .type = T_NET, .val.net = dst } ; fstk->vcnt++; } while (0);
  }

  /* Get ROA max prefix length */
  
  #undef whati
#line 1078 "filter/f-inst.c"
  break;
#line 1078

#line 1078

#line 1088 "filter/f-inst.c"
 /* Constructor for FI_METHOD__T_NET__maxlen */
#line 1088
  case FI_METHOD__T_NET__maxlen:
#line 1088
  #define whati (&(what->i_FI_METHOD__T_NET__maxlen))
#line 1088
  if (fstk->vcnt < 1) runtime("Stack underflow");
#line 1088
  fstk->vcnt -= 1;
#line 1088
  #line 1078 "filter/f-inst.c"
 {
#line 1078
  
#line 1078 "filter/f-inst.c"
 #line 1078 "filter/f-inst.c"
 if (v1.type != (T_NET))
#line 1078
  runtime("Argument 1 of %s must be of type %s, got type %s",
#line 1078
	   f_instruction_name(what->fi_code), f_type_name(T_NET), f_type_name(v1.type));
#line 1078
;
#line 1078
  
#line 1078
    if (!net_is_roa(v1.val.net))
#line 1078
      runtime( "ROA expected" );
#line 1078

#line 1078
     
#line 1078 "filter/f-inst.c"
 do { res =  (struct f_val) { .type = T_INT, .val.i = (v1.val.net->type == NET_ROA4) ?
#line 1078
      ((net_addr_roa4 *) v1.val.net)->max_pxlen :
#line 1078
      ((net_addr_roa6 *) v1.val.net)->max_pxlen } ; fstk->vcnt++; } while (0);
#line 1078
  
#line 1078
  #line 1078 "filter/f-inst.c"
;
#line 1078
};
#line 1086

  /* Get ROA ASN */
  
  #undef whati
#line 1088 "filter/f-inst.c"
  break;
#line 1088

#line 1088

#line 1098 "filter/f-inst.c"
 /* Constructor for FI_METHOD__T_NET__asn */
#line 1098
  case FI_METHOD__T_NET__asn:
#line 1098
  #define whati (&(what->i_FI_METHOD__T_NET__asn))
#line 1098
  if (fstk->vcnt < 1) runtime("Stack underflow");
#line 1098
  fstk->vcnt -= 1;
#line 1098
  #line 1088 "filter/f-inst.c"
 {
#line 1088
  
#line 1088 "filter/f-inst.c"
 #line 1088 "filter/f-inst.c"
 if (v1.type != (T_NET))
#line 1088
  runtime("Argument 1 of %s must be of type %s, got type %s",
#line 1088
	   f_instruction_name(what->fi_code), f_type_name(T_NET), f_type_name(v1.type));
#line 1088
;
#line 1088
  
#line 1088
        if (!net_is_roa(v1.val.net))
#line 1088
          runtime( "ROA expected" );
#line 1088

#line 1088
         
#line 1088 "filter/f-inst.c"
 do { res =  (struct f_val) { .type = T_INT, .val.i = (v1.val.net->type == NET_ROA4) ?
#line 1088
          ((net_addr_roa4 *) v1.val.net)->asn :
#line 1088
          ((net_addr_roa6 *) v1.val.net)->asn } ; fstk->vcnt++; } while (0);
#line 1088
  
#line 1088
  #line 1088 "filter/f-inst.c"
;
#line 1088
};
#line 1096

  /* Convert prefix to IP */
  
  #undef whati
#line 1098 "filter/f-inst.c"
  break;
#line 1098

#line 1098

#line 1100 "filter/f-inst.c"
 /* Constructor for FI_METHOD__T_NET__ip */
#line 1100
  case FI_METHOD__T_NET__ip:
#line 1100
  #define whati (&(what->i_FI_METHOD__T_NET__ip))
#line 1100
  if (fstk->vcnt < 1) runtime("Stack underflow");
#line 1100
  fstk->vcnt -= 1;
#line 1100
  #line 1098 "filter/f-inst.c"
 {
#line 1098
  
#line 1098 "filter/f-inst.c"
 #line 1098 "filter/f-inst.c"
 if (v1.type != (T_NET))
#line 1098
  runtime("Argument 1 of %s must be of type %s, got type %s",
#line 1098
	   f_instruction_name(what->fi_code), f_type_name(T_NET), f_type_name(v1.type));
#line 1098
;
#line 1098
    
#line 1098 "filter/f-inst.c"
 do { res =  (struct f_val) { .type = T_IP, .val.ip = net_prefix(v1.val.net) } ; fstk->vcnt++; } while (0) 
#line 1098
  #line 1098 "filter/f-inst.c"
;
#line 1098
};

  
  #undef whati
#line 1100 "filter/f-inst.c"
  break;
#line 1100

#line 1100

#line 1109 "filter/f-inst.c"
 /* Constructor for FI_ROUTE_DISTINGUISHER */
#line 1109
  case FI_ROUTE_DISTINGUISHER:
#line 1109
  #define whati (&(what->i_FI_ROUTE_DISTINGUISHER))
#line 1109
  if (fstk->vcnt < 1) runtime("Stack underflow");
#line 1109
  fstk->vcnt -= 1;
#line 1109
  #line 1100 "filter/f-inst.c"
 {
    
#line 1101 "filter/f-inst.c"
 #line 1101 "filter/f-inst.c"
 if (v1.type != (T_NET))
#line 1101
  runtime("Argument 1 of %s must be of type %s, got type %s",
#line 1101
	   f_instruction_name(what->fi_code), f_type_name(T_NET), f_type_name(v1.type));
#line 1101
;
    #line 1102 "filter/f-inst.c"
;
    if (!net_is_vpn(v1.val.net))
      runtime( "VPN address expected" );
     
#line 1105 "filter/f-inst.c"
 do { res =  (struct f_val) { .type = T_RD, .val.rd = net_rd(v1.val.net) } ; fstk->vcnt++; } while (0);
  }

  /* Get first ASN from AS PATH */
  
  #undef whati
#line 1109 "filter/f-inst.c"
  break;
#line 1109

#line 1109

#line 1112 "filter/f-inst.c"
 /* Constructor for FI_METHOD__T_PATH__first */
#line 1112
  case FI_METHOD__T_PATH__first:
#line 1112
  #define whati (&(what->i_FI_METHOD__T_PATH__first))
#line 1112
  if (fstk->vcnt < 1) runtime("Stack underflow");
#line 1112
  fstk->vcnt -= 1;
#line 1112
  #line 1109 "filter/f-inst.c"
 {
#line 1109
  
#line 1109 "filter/f-inst.c"
 #line 1109 "filter/f-inst.c"
 if (v1.type != (T_PATH))
#line 1109
  runtime("Argument 1 of %s must be of type %s, got type %s",
#line 1109
	   f_instruction_name(what->fi_code), f_type_name(T_PATH), f_type_name(v1.type));
#line 1109
;
#line 1109
    
#line 1109 "filter/f-inst.c"
 do { res =  (struct f_val) { .type = T_INT, .val.i = ({ u32 as = 0; as_path_get_first(v1.val.ad, &as); as; }) } ; fstk->vcnt++; } while (0) 
#line 1109
  #line 1109 "filter/f-inst.c"
;
#line 1109
};

  /* Get last ASN from AS PATH */
  
  #undef whati
#line 1112 "filter/f-inst.c"
  break;
#line 1112

#line 1112

#line 1115 "filter/f-inst.c"
 /* Constructor for FI_METHOD__T_PATH__last */
#line 1115
  case FI_METHOD__T_PATH__last:
#line 1115
  #define whati (&(what->i_FI_METHOD__T_PATH__last))
#line 1115
  if (fstk->vcnt < 1) runtime("Stack underflow");
#line 1115
  fstk->vcnt -= 1;
#line 1115
  #line 1112 "filter/f-inst.c"
 {
#line 1112
  
#line 1112 "filter/f-inst.c"
 #line 1112 "filter/f-inst.c"
 if (v1.type != (T_PATH))
#line 1112
  runtime("Argument 1 of %s must be of type %s, got type %s",
#line 1112
	   f_instruction_name(what->fi_code), f_type_name(T_PATH), f_type_name(v1.type));
#line 1112
;
#line 1112
    
#line 1112 "filter/f-inst.c"
 do { res =  (struct f_val) { .type = T_INT, .val.i = ({ u32 as = 0; as_path_get_last(v1.val.ad, &as); as; }) } ; fstk->vcnt++; } while (0) 
#line 1112
  #line 1112 "filter/f-inst.c"
;
#line 1112
};

  /* Get last ASN from non-aggregated part of AS PATH */
  
  #undef whati
#line 1115 "filter/f-inst.c"
  break;
#line 1115

#line 1115

#line 1118 "filter/f-inst.c"
 /* Constructor for FI_METHOD__T_PATH__last_nonaggregated */
#line 1118
  case FI_METHOD__T_PATH__last_nonaggregated:
#line 1118
  #define whati (&(what->i_FI_METHOD__T_PATH__last_nonaggregated))
#line 1118
  if (fstk->vcnt < 1) runtime("Stack underflow");
#line 1118
  fstk->vcnt -= 1;
#line 1118
  #line 1115 "filter/f-inst.c"
 {
#line 1115
  
#line 1115 "filter/f-inst.c"
 #line 1115 "filter/f-inst.c"
 if (v1.type != (T_PATH))
#line 1115
  runtime("Argument 1 of %s must be of type %s, got type %s",
#line 1115
	   f_instruction_name(what->fi_code), f_type_name(T_PATH), f_type_name(v1.type));
#line 1115
;
#line 1115
    
#line 1115 "filter/f-inst.c"
 do { res =  (struct f_val) { .type = T_INT, .val.i = as_path_get_last_nonaggregated(v1.val.ad) } ; fstk->vcnt++; } while (0) 
#line 1115
  #line 1115 "filter/f-inst.c"
;
#line 1115
};

  /* Get ASN part from the standard community ASN */
  
  #undef whati
#line 1118 "filter/f-inst.c"
  break;
#line 1118

#line 1118

#line 1121 "filter/f-inst.c"
 /* Constructor for FI_METHOD__T_PAIR__asn */
#line 1121
  case FI_METHOD__T_PAIR__asn:
#line 1121
  #define whati (&(what->i_FI_METHOD__T_PAIR__asn))
#line 1121
  if (fstk->vcnt < 1) runtime("Stack underflow");
#line 1121
  fstk->vcnt -= 1;
#line 1121
  #line 1118 "filter/f-inst.c"
 {
#line 1118
  
#line 1118 "filter/f-inst.c"
 #line 1118 "filter/f-inst.c"
 if (v1.type != (T_PAIR))
#line 1118
  runtime("Argument 1 of %s must be of type %s, got type %s",
#line 1118
	   f_instruction_name(what->fi_code), f_type_name(T_PAIR), f_type_name(v1.type));
#line 1118
;
#line 1118
    
#line 1118 "filter/f-inst.c"
 do { res =  (struct f_val) { .type = T_INT, .val.i = v1.val.i >> 16 } ; fstk->vcnt++; } while (0) 
#line 1118
  #line 1118 "filter/f-inst.c"
;
#line 1118
};

  /* Get data part from the standard community */
  
  #undef whati
#line 1121 "filter/f-inst.c"
  break;
#line 1121

#line 1121

#line 1124 "filter/f-inst.c"
 /* Constructor for FI_METHOD__T_PAIR__data */
#line 1124
  case FI_METHOD__T_PAIR__data:
#line 1124
  #define whati (&(what->i_FI_METHOD__T_PAIR__data))
#line 1124
  if (fstk->vcnt < 1) runtime("Stack underflow");
#line 1124
  fstk->vcnt -= 1;
#line 1124
  #line 1121 "filter/f-inst.c"
 {
#line 1121
  
#line 1121 "filter/f-inst.c"
 #line 1121 "filter/f-inst.c"
 if (v1.type != (T_PAIR))
#line 1121
  runtime("Argument 1 of %s must be of type %s, got type %s",
#line 1121
	   f_instruction_name(what->fi_code), f_type_name(T_PAIR), f_type_name(v1.type));
#line 1121
;
#line 1121
    
#line 1121 "filter/f-inst.c"
 do { res =  (struct f_val) { .type = T_INT, .val.i = v1.val.i & 0xFFFF } ; fstk->vcnt++; } while (0) 
#line 1121
  #line 1121 "filter/f-inst.c"
;
#line 1121
};

  /* Get ASN part from the large community */
  
  #undef whati
#line 1124 "filter/f-inst.c"
  break;
#line 1124

#line 1124

#line 1127 "filter/f-inst.c"
 /* Constructor for FI_METHOD__T_LC__asn */
#line 1127
  case FI_METHOD__T_LC__asn:
#line 1127
  #define whati (&(what->i_FI_METHOD__T_LC__asn))
#line 1127
  if (fstk->vcnt < 1) runtime("Stack underflow");
#line 1127
  fstk->vcnt -= 1;
#line 1127
  #line 1124 "filter/f-inst.c"
 {
#line 1124
  
#line 1124 "filter/f-inst.c"
 #line 1124 "filter/f-inst.c"
 if (v1.type != (T_LC))
#line 1124
  runtime("Argument 1 of %s must be of type %s, got type %s",
#line 1124
	   f_instruction_name(what->fi_code), f_type_name(T_LC), f_type_name(v1.type));
#line 1124
;
#line 1124
    
#line 1124 "filter/f-inst.c"
 do { res =  (struct f_val) { .type = T_INT, .val.i = v1.val.lc.asn } ; fstk->vcnt++; } while (0) 
#line 1124
  #line 1124 "filter/f-inst.c"
;
#line 1124
};

  /* Get data1 part from the large community */
  
  #undef whati
#line 1127 "filter/f-inst.c"
  break;
#line 1127

#line 1127

#line 1130 "filter/f-inst.c"
 /* Constructor for FI_METHOD__T_LC__data1 */
#line 1130
  case FI_METHOD__T_LC__data1:
#line 1130
  #define whati (&(what->i_FI_METHOD__T_LC__data1))
#line 1130
  if (fstk->vcnt < 1) runtime("Stack underflow");
#line 1130
  fstk->vcnt -= 1;
#line 1130
  #line 1127 "filter/f-inst.c"
 {
#line 1127
  
#line 1127 "filter/f-inst.c"
 #line 1127 "filter/f-inst.c"
 if (v1.type != (T_LC))
#line 1127
  runtime("Argument 1 of %s must be of type %s, got type %s",
#line 1127
	   f_instruction_name(what->fi_code), f_type_name(T_LC), f_type_name(v1.type));
#line 1127
;
#line 1127
    
#line 1127 "filter/f-inst.c"
 do { res =  (struct f_val) { .type = T_INT, .val.i = v1.val.lc.ldp1 } ; fstk->vcnt++; } while (0) 
#line 1127
  #line 1127 "filter/f-inst.c"
;
#line 1127
};

  /* Get data2 part from the large community */
  
  #undef whati
#line 1130 "filter/f-inst.c"
  break;
#line 1130

#line 1130

#line 1133 "filter/f-inst.c"
 /* Constructor for FI_METHOD__T_LC__data2 */
#line 1133
  case FI_METHOD__T_LC__data2:
#line 1133
  #define whati (&(what->i_FI_METHOD__T_LC__data2))
#line 1133
  if (fstk->vcnt < 1) runtime("Stack underflow");
#line 1133
  fstk->vcnt -= 1;
#line 1133
  #line 1130 "filter/f-inst.c"
 {
#line 1130
  
#line 1130 "filter/f-inst.c"
 #line 1130 "filter/f-inst.c"
 if (v1.type != (T_LC))
#line 1130
  runtime("Argument 1 of %s must be of type %s, got type %s",
#line 1130
	   f_instruction_name(what->fi_code), f_type_name(T_LC), f_type_name(v1.type));
#line 1130
;
#line 1130
    
#line 1130 "filter/f-inst.c"
 do { res =  (struct f_val) { .type = T_INT, .val.i = v1.val.lc.ldp2 } ; fstk->vcnt++; } while (0) 
#line 1130
  #line 1130 "filter/f-inst.c"
;
#line 1130
};

  /* Get minimum element from clist */
  
  #undef whati
#line 1133 "filter/f-inst.c"
  break;
#line 1133

#line 1133

#line 1136 "filter/f-inst.c"
 /* Constructor for FI_METHOD__T_CLIST__min */
#line 1136
  case FI_METHOD__T_CLIST__min:
#line 1136
  #define whati (&(what->i_FI_METHOD__T_CLIST__min))
#line 1136
  if (fstk->vcnt < 1) runtime("Stack underflow");
#line 1136
  fstk->vcnt -= 1;
#line 1136
  #line 1133 "filter/f-inst.c"
 {
#line 1133
  
#line 1133 "filter/f-inst.c"
 #line 1133 "filter/f-inst.c"
 if (v1.type != (T_CLIST))
#line 1133
  runtime("Argument 1 of %s must be of type %s, got type %s",
#line 1133
	   f_instruction_name(what->fi_code), f_type_name(T_CLIST), f_type_name(v1.type));
#line 1133
;
#line 1133
    
#line 1133 "filter/f-inst.c"
 do { res =  (struct f_val) { .type = T_PAIR, .val.i = ({ u32 val = 0; int_set_min(v1.val.ad, &val); val; }) } ; fstk->vcnt++; } while (0) 
#line 1133
  #line 1133 "filter/f-inst.c"
;
#line 1133
};

  /* Get maximum element from clist */
  
  #undef whati
#line 1136 "filter/f-inst.c"
  break;
#line 1136

#line 1136

#line 1139 "filter/f-inst.c"
 /* Constructor for FI_METHOD__T_CLIST__max */
#line 1139
  case FI_METHOD__T_CLIST__max:
#line 1139
  #define whati (&(what->i_FI_METHOD__T_CLIST__max))
#line 1139
  if (fstk->vcnt < 1) runtime("Stack underflow");
#line 1139
  fstk->vcnt -= 1;
#line 1139
  #line 1136 "filter/f-inst.c"
 {
#line 1136
  
#line 1136 "filter/f-inst.c"
 #line 1136 "filter/f-inst.c"
 if (v1.type != (T_CLIST))
#line 1136
  runtime("Argument 1 of %s must be of type %s, got type %s",
#line 1136
	   f_instruction_name(what->fi_code), f_type_name(T_CLIST), f_type_name(v1.type));
#line 1136
;
#line 1136
    
#line 1136 "filter/f-inst.c"
 do { res =  (struct f_val) { .type = T_PAIR, .val.i = ({ u32 val = 0; int_set_max(v1.val.ad, &val); val; }) } ; fstk->vcnt++; } while (0) 
#line 1136
  #line 1136 "filter/f-inst.c"
;
#line 1136
};

  /* Get minimum element from eclist */
  
  #undef whati
#line 1139 "filter/f-inst.c"
  break;
#line 1139

#line 1139

#line 1142 "filter/f-inst.c"
 /* Constructor for FI_METHOD__T_ECLIST__min */
#line 1142
  case FI_METHOD__T_ECLIST__min:
#line 1142
  #define whati (&(what->i_FI_METHOD__T_ECLIST__min))
#line 1142
  if (fstk->vcnt < 1) runtime("Stack underflow");
#line 1142
  fstk->vcnt -= 1;
#line 1142
  #line 1139 "filter/f-inst.c"
 {
#line 1139
  
#line 1139 "filter/f-inst.c"
 #line 1139 "filter/f-inst.c"
 if (v1.type != (T_ECLIST))
#line 1139
  runtime("Argument 1 of %s must be of type %s, got type %s",
#line 1139
	   f_instruction_name(what->fi_code), f_type_name(T_ECLIST), f_type_name(v1.type));
#line 1139
;
#line 1139
    
#line 1139 "filter/f-inst.c"
 do { res =  (struct f_val) { .type = T_EC, .val.ec = ({ u64 val = 0; ec_set_min(v1.val.ad, &val); val; }) } ; fstk->vcnt++; } while (0) 
#line 1139
  #line 1139 "filter/f-inst.c"
;
#line 1139
};

  /* Get maximum element from eclist */
  
  #undef whati
#line 1142 "filter/f-inst.c"
  break;
#line 1142

#line 1142

#line 1145 "filter/f-inst.c"
 /* Constructor for FI_METHOD__T_ECLIST__max */
#line 1145
  case FI_METHOD__T_ECLIST__max:
#line 1145
  #define whati (&(what->i_FI_METHOD__T_ECLIST__max))
#line 1145
  if (fstk->vcnt < 1) runtime("Stack underflow");
#line 1145
  fstk->vcnt -= 1;
#line 1145
  #line 1142 "filter/f-inst.c"
 {
#line 1142
  
#line 1142 "filter/f-inst.c"
 #line 1142 "filter/f-inst.c"
 if (v1.type != (T_ECLIST))
#line 1142
  runtime("Argument 1 of %s must be of type %s, got type %s",
#line 1142
	   f_instruction_name(what->fi_code), f_type_name(T_ECLIST), f_type_name(v1.type));
#line 1142
;
#line 1142
    
#line 1142 "filter/f-inst.c"
 do { res =  (struct f_val) { .type = T_EC, .val.ec = ({ u64 val = 0; ec_set_max(v1.val.ad, &val); val; }) } ; fstk->vcnt++; } while (0) 
#line 1142
  #line 1142 "filter/f-inst.c"
;
#line 1142
};

  /* Get minimum element from lclist */
  
  #undef whati
#line 1145 "filter/f-inst.c"
  break;
#line 1145

#line 1145

#line 1148 "filter/f-inst.c"
 /* Constructor for FI_METHOD__T_LCLIST__min */
#line 1148
  case FI_METHOD__T_LCLIST__min:
#line 1148
  #define whati (&(what->i_FI_METHOD__T_LCLIST__min))
#line 1148
  if (fstk->vcnt < 1) runtime("Stack underflow");
#line 1148
  fstk->vcnt -= 1;
#line 1148
  #line 1145 "filter/f-inst.c"
 {
#line 1145
  
#line 1145 "filter/f-inst.c"
 #line 1145 "filter/f-inst.c"
 if (v1.type != (T_LCLIST))
#line 1145
  runtime("Argument 1 of %s must be of type %s, got type %s",
#line 1145
	   f_instruction_name(what->fi_code), f_type_name(T_LCLIST), f_type_name(v1.type));
#line 1145
;
#line 1145
    
#line 1145 "filter/f-inst.c"
 do { res =  (struct f_val) { .type = T_LC, .val.lc = ({ lcomm val = {}; lc_set_min(v1.val.ad, &val); val; }) } ; fstk->vcnt++; } while (0) 
#line 1145
  #line 1145 "filter/f-inst.c"
;
#line 1145
};

  /* Get maximum element from lclist */
  
  #undef whati
#line 1148 "filter/f-inst.c"
  break;
#line 1148

#line 1148

#line 1150 "filter/f-inst.c"
 /* Constructor for FI_METHOD__T_LCLIST__max */
#line 1150
  case FI_METHOD__T_LCLIST__max:
#line 1150
  #define whati (&(what->i_FI_METHOD__T_LCLIST__max))
#line 1150
  if (fstk->vcnt < 1) runtime("Stack underflow");
#line 1150
  fstk->vcnt -= 1;
#line 1150
  #line 1148 "filter/f-inst.c"
 {
#line 1148
  
#line 1148 "filter/f-inst.c"
 #line 1148 "filter/f-inst.c"
 if (v1.type != (T_LCLIST))
#line 1148
  runtime("Argument 1 of %s must be of type %s, got type %s",
#line 1148
	   f_instruction_name(what->fi_code), f_type_name(T_LCLIST), f_type_name(v1.type));
#line 1148
;
#line 1148
    
#line 1148 "filter/f-inst.c"
 do { res =  (struct f_val) { .type = T_LC, .val.lc = ({ lcomm val = {}; lc_set_max(v1.val.ad, &val); val; }) } ; fstk->vcnt++; } while (0) 
#line 1148
  #line 1148 "filter/f-inst.c"
;
#line 1148
};

  
  #undef whati
#line 1150 "filter/f-inst.c"
  break;
#line 1150

#line 1150

#line 1176 "filter/f-inst.c"
 /* Constructor for FI_RETURN */
#line 1176
  case FI_RETURN:
#line 1176
  #define whati (&(what->i_FI_RETURN))
#line 1176
  if (fstk->vcnt < 1) runtime("Stack underflow");
#line 1176
  fstk->vcnt -= 1;
#line 1176
  #line 1150 "filter/f-inst.c"
 {
    ;
    /* Acquire the return value */
    
#line 1153 "filter/f-inst.c"
;
    uint retpos = fstk->vcnt;

    /* Drop every sub-block including ourselves */
    do fstk->ecnt--;
    while ((fstk->ecnt > 0) && !(fstk->estk[fstk->ecnt].emask & FE_RETURN));

    /* Now we are at the caller frame; if no such, try to convert to accept/reject. */
    if (!fstk->ecnt)
    {
      if (fstk->vstk[retpos].type == T_BOOL)
	return (fstk->vstk[retpos].val.i) ? F_ACCEPT :  F_REJECT;
      else
	runtime("Can't return non-bool from non-function");
    }

    /* Set the value stack position, overwriting the former implicit void */
    fstk->vcnt = fstk->estk[fstk->ecnt].ventry - 1;

    /* Copy the return value */
    do { res = fstk->vstk[retpos]; fstk->vcnt++; } while (0);
  }

  
  #undef whati
#line 1176 "filter/f-inst.c"
  break;
#line 1176

#line 1176

#line 1235 "filter/f-inst.c"
 /* Constructor for FI_CALL */
#line 1235
  case FI_CALL:
#line 1235
  #define whati (&(what->i_FI_CALL))
#line 1235
  
#line 1235
  #line 1176 "filter/f-inst.c"
 {
    ;
    
#line 1178 "filter/f-inst.c"

#line 1178

#line 1178
  if (fstk->vcnt < whati->varcount) runtime("Stack underflow");
#line 1178
  fstk->vcnt -= whati->varcount;
#line 1178

#line 1178
;
    #line 1179 "filter/f-inst.c"
const struct symbol * sym = whati->sym
#line 1179
;
     
#line 1180 "filter/f-inst.c"
;

    
#line 1221 "filter/f-inst.c"

    /* Push the body on stack */
    do if (sym->function) {
#line 1223
  fstk->estk[fstk->ecnt].pos = 0;
#line 1223
  fstk->estk[fstk->ecnt].line = sym->function;
#line 1223
  fstk->estk[fstk->ecnt].ventry = fstk->vcnt;
#line 1223
  fstk->estk[fstk->ecnt].vbase = fstk->estk[fstk->ecnt-1].vbase;
#line 1223
  fstk->estk[fstk->ecnt].emask = 0;
#line 1223
  fstk->ecnt++;
#line 1223
} while (0);
#line 1224 "filter/f-inst.c"
    curline.vbase = curline.ventry;
    curline.emask |= FE_RETURN;

    /* Arguments on stack */
    fstk->vcnt += sym->function->args;

    /* Storage for local variables */
    memset(&(fstk->vstk[fstk->vcnt]), 0, sizeof(struct f_val) * sym->function->vars);
    fstk->vcnt += sym->function->vars;
  }

  
  #undef whati
#line 1235 "filter/f-inst.c"
  break;
#line 1235

#line 1235

#line 1240 "filter/f-inst.c"
 /* Constructor for FI_DROP_RESULT */
#line 1240
  case FI_DROP_RESULT:
#line 1240
  #define whati (&(what->i_FI_DROP_RESULT))
#line 1240
  if (fstk->vcnt < 1) runtime("Stack underflow");
#line 1240
  fstk->vcnt -= 1;
#line 1240
  #line 1235 "filter/f-inst.c"
 {
    ;
    
#line 1237 "filter/f-inst.c"
;
  }

  
  #undef whati
#line 1240 "filter/f-inst.c"
  break;
#line 1240

#line 1240

#line 1281 "filter/f-inst.c"
 /* Constructor for FI_SWITCH */
#line 1281
  case FI_SWITCH:
#line 1281
  #define whati (&(what->i_FI_SWITCH))
#line 1281
  if (fstk->vcnt < 1) runtime("Stack underflow");
#line 1281
  fstk->vcnt -= 1;
#line 1281
  #line 1240 "filter/f-inst.c"
 {
    
#line 1241 "filter/f-inst.c"
;

    #line 1243 "filter/f-inst.c"
const struct f_tree * tree = whati->tree
#line 1243
;

    
#line 1267 "filter/f-inst.c"
    /* In parse-time use find_tree_linear(), in runtime use find_tree() */
    const struct f_tree *t = find_tree(tree, &v1);
    if (!t) {
      v1.type = T_VOID;
      t = find_tree(tree, &v1);
      if (!t) {
	debug( "No else statement?\n");
	break;
      }
    }

    do if (t->data) {
#line 1278
  fstk->estk[fstk->ecnt].pos = 0;
#line 1278
  fstk->estk[fstk->ecnt].line = t->data;
#line 1278
  fstk->estk[fstk->ecnt].ventry = fstk->vcnt;
#line 1278
  fstk->estk[fstk->ecnt].vbase = fstk->estk[fstk->ecnt-1].vbase;
#line 1278
  fstk->estk[fstk->ecnt].emask = 0;
#line 1278
  fstk->ecnt++;
#line 1278
} while (0);
#line 1279 "filter/f-inst.c"
  }

  
  #undef whati
#line 1281 "filter/f-inst.c"
  break;
#line 1281

#line 1281

#line 1290 "filter/f-inst.c"
 /* Constructor for FI_IP_MASK */
#line 1290
  case FI_IP_MASK:
#line 1290
  #define whati (&(what->i_FI_IP_MASK))
#line 1290
  if (fstk->vcnt < 2) runtime("Stack underflow");
#line 1290
  fstk->vcnt -= 2;
#line 1290
  #line 1281 "filter/f-inst.c"
 { /* IP.MASK(val) */
    
#line 1282 "filter/f-inst.c"
 #line 1282 "filter/f-inst.c"
 if (v1.type != (T_IP))
#line 1282
  runtime("Argument 1 of %s must be of type %s, got type %s",
#line 1282
	   f_instruction_name(what->fi_code), f_type_name(T_IP), f_type_name(v1.type));
#line 1282
;
    
#line 1283 "filter/f-inst.c"
 #line 1283 "filter/f-inst.c"
 if (v2.type != (T_INT))
#line 1283
  runtime("Argument 2 of %s must be of type %s, got type %s",
#line 1283
	   f_instruction_name(what->fi_code), f_type_name(T_INT), f_type_name(v2.type));
#line 1283
;
    #line 1284 "filter/f-inst.c"
;
     
#line 1285 "filter/f-inst.c"
 do { res =  (struct f_val) { .type = T_IP, .val.ip =  ipa_is_ip4(v1.val.ip) ?
#line 1285
      ipa_from_ip4(ip4_and(ipa_to_ip4(v1.val.ip), ip4_mkmask(v2.val.i))) :
#line 1285
      ipa_from_ip6(ip6_and(ipa_to_ip6(v1.val.ip), ip6_mkmask(v2.val.i)))  } ; fstk->vcnt++; } while (0);
#line 1288
  }

  
  #undef whati
#line 1290 "filter/f-inst.c"
  break;
#line 1290

#line 1290

#line 1298 "filter/f-inst.c"
 /* Constructor for FI_PATH_PREPEND */
#line 1298
  case FI_PATH_PREPEND:
#line 1298
  #define whati (&(what->i_FI_PATH_PREPEND))
#line 1298
  if (fstk->vcnt < 2) runtime("Stack underflow");
#line 1298
  fstk->vcnt -= 2;
#line 1298
  #line 1290 "filter/f-inst.c"
 {	/* Path prepend */
    
#line 1291 "filter/f-inst.c"
 #line 1291 "filter/f-inst.c"
 if (v1.type != (T_PATH))
#line 1291
  runtime("Argument 1 of %s must be of type %s, got type %s",
#line 1291
	   f_instruction_name(what->fi_code), f_type_name(T_PATH), f_type_name(v1.type));
#line 1291
;
    
#line 1292 "filter/f-inst.c"
 #line 1292 "filter/f-inst.c"
 if (v2.type != (T_INT))
#line 1292
  runtime("Argument 2 of %s must be of type %s, got type %s",
#line 1292
	   f_instruction_name(what->fi_code), f_type_name(T_INT), f_type_name(v2.type));
#line 1292
;
    #line 1293 "filter/f-inst.c"
;
     
#line 1294 "filter/f-inst.c"
 do { res =  (struct f_val) { .type = T_PATH, .val.ad =  as_path_prepend(fpool, v1.val.ad, v2.val.i)  } ; fstk->vcnt++; } while (0);
  }

  /* Community list add */
  
  #undef whati
#line 1298 "filter/f-inst.c"
  break;
#line 1298

#line 1298

#line 1306 "filter/f-inst.c"
 /* Constructor for FI_CLIST_ADD_PAIR */
#line 1306
  case FI_CLIST_ADD_PAIR:
#line 1306
  #define whati (&(what->i_FI_CLIST_ADD_PAIR))
#line 1306
  if (fstk->vcnt < 2) runtime("Stack underflow");
#line 1306
  fstk->vcnt -= 2;
#line 1306
  #line 1298 "filter/f-inst.c"
 {
    
#line 1299 "filter/f-inst.c"
 #line 1299 "filter/f-inst.c"
 if (v1.type != (T_CLIST))
#line 1299
  runtime("Argument 1 of %s must be of type %s, got type %s",
#line 1299
	   f_instruction_name(what->fi_code), f_type_name(T_CLIST), f_type_name(v1.type));
#line 1299
;
    
#line 1300 "filter/f-inst.c"
 #line 1300 "filter/f-inst.c"
 if (v2.type != (T_PAIR))
#line 1300
  runtime("Argument 2 of %s must be of type %s, got type %s",
#line 1300
	   f_instruction_name(what->fi_code), f_type_name(T_PAIR), f_type_name(v2.type));
#line 1300
;
    #line 1301 "filter/f-inst.c"
;
     
#line 1302 "filter/f-inst.c"
 do { res =  (struct f_val) { .type = T_CLIST, .val.ad =  int_set_add(fpool, v1.val.ad, v2.val.i)  } ; fstk->vcnt++; } while (0);
  }

  /* Hack for gw_mpls_list */
  
  #undef whati
#line 1306 "filter/f-inst.c"
  break;
#line 1306

#line 1306

#line 1313 "filter/f-inst.c"
 /* Constructor for FI_CLIST_ADD_INT */
#line 1313
  case FI_CLIST_ADD_INT:
#line 1313
  #define whati (&(what->i_FI_CLIST_ADD_INT))
#line 1313
  if (fstk->vcnt < 2) runtime("Stack underflow");
#line 1313
  fstk->vcnt -= 2;
#line 1313
  #line 1306 "filter/f-inst.c"
 {
    
#line 1307 "filter/f-inst.c"
 #line 1307 "filter/f-inst.c"
 if (v1.type != (T_CLIST))
#line 1307
  runtime("Argument 1 of %s must be of type %s, got type %s",
#line 1307
	   f_instruction_name(what->fi_code), f_type_name(T_CLIST), f_type_name(v1.type));
#line 1307
;
    
#line 1308 "filter/f-inst.c"
 #line 1308 "filter/f-inst.c"
 if (v2.type != (T_INT))
#line 1308
  runtime("Argument 2 of %s must be of type %s, got type %s",
#line 1308
	   f_instruction_name(what->fi_code), f_type_name(T_INT), f_type_name(v2.type));
#line 1308
;
    #line 1309 "filter/f-inst.c"
;
     
#line 1310 "filter/f-inst.c"
 do { res =  (struct f_val) { .type = T_CLIST, .val.ad =  int_set_add(fpool, v1.val.ad, v2.val.i)  } ; fstk->vcnt++; } while (0);
  }

  
  #undef whati
#line 1313 "filter/f-inst.c"
  break;
#line 1313

#line 1313

#line 1327 "filter/f-inst.c"
 /* Constructor for FI_CLIST_ADD_IP */
#line 1327
  case FI_CLIST_ADD_IP:
#line 1327
  #define whati (&(what->i_FI_CLIST_ADD_IP))
#line 1327
  if (fstk->vcnt < 2) runtime("Stack underflow");
#line 1327
  fstk->vcnt -= 2;
#line 1327
  #line 1313 "filter/f-inst.c"
 {
    
#line 1314 "filter/f-inst.c"
 #line 1314 "filter/f-inst.c"
 if (v1.type != (T_CLIST))
#line 1314
  runtime("Argument 1 of %s must be of type %s, got type %s",
#line 1314
	   f_instruction_name(what->fi_code), f_type_name(T_CLIST), f_type_name(v1.type));
#line 1314
;
    
#line 1315 "filter/f-inst.c"
 #line 1315 "filter/f-inst.c"
 if (v2.type != (T_IP))
#line 1315
  runtime("Argument 2 of %s must be of type %s, got type %s",
#line 1315
	   f_instruction_name(what->fi_code), f_type_name(T_IP), f_type_name(v2.type));
#line 1315
;
    #line 1316 "filter/f-inst.c"
;

    ;
#line 1323 "filter/f-inst.c"
    if (!val_is_ip4(&v2)) runtime("Mismatched IP type");
     
#line 1324 "filter/f-inst.c"
 do { res =  (struct f_val) { .type = T_CLIST, .val.ad =  int_set_add(fpool, v1.val.ad, ipa_to_u32(v2.val.ip))  } ; fstk->vcnt++; } while (0);
  }

  
  #undef whati
#line 1327 "filter/f-inst.c"
  break;
#line 1327

#line 1327

#line 1334 "filter/f-inst.c"
 /* Constructor for FI_CLIST_ADD_QUAD */
#line 1334
  case FI_CLIST_ADD_QUAD:
#line 1334
  #define whati (&(what->i_FI_CLIST_ADD_QUAD))
#line 1334
  if (fstk->vcnt < 2) runtime("Stack underflow");
#line 1334
  fstk->vcnt -= 2;
#line 1334
  #line 1327 "filter/f-inst.c"
 {
    
#line 1328 "filter/f-inst.c"
 #line 1328 "filter/f-inst.c"
 if (v1.type != (T_CLIST))
#line 1328
  runtime("Argument 1 of %s must be of type %s, got type %s",
#line 1328
	   f_instruction_name(what->fi_code), f_type_name(T_CLIST), f_type_name(v1.type));
#line 1328
;
    
#line 1329 "filter/f-inst.c"
 #line 1329 "filter/f-inst.c"
 if (v2.type != (T_QUAD))
#line 1329
  runtime("Argument 2 of %s must be of type %s, got type %s",
#line 1329
	   f_instruction_name(what->fi_code), f_type_name(T_QUAD), f_type_name(v2.type));
#line 1329
;
    #line 1330 "filter/f-inst.c"
;
     
#line 1331 "filter/f-inst.c"
 do { res =  (struct f_val) { .type = T_CLIST, .val.ad =  int_set_add(fpool, v1.val.ad, v2.val.i)  } ; fstk->vcnt++; } while (0);
  }

  
  #undef whati
#line 1334 "filter/f-inst.c"
  break;
#line 1334

#line 1334

#line 1341 "filter/f-inst.c"
 /* Constructor for FI_CLIST_ADD_CLIST */
#line 1341
  case FI_CLIST_ADD_CLIST:
#line 1341
  #define whati (&(what->i_FI_CLIST_ADD_CLIST))
#line 1341
  if (fstk->vcnt < 2) runtime("Stack underflow");
#line 1341
  fstk->vcnt -= 2;
#line 1341
  #line 1334 "filter/f-inst.c"
 {
    
#line 1335 "filter/f-inst.c"
 #line 1335 "filter/f-inst.c"
 if (v1.type != (T_CLIST))
#line 1335
  runtime("Argument 1 of %s must be of type %s, got type %s",
#line 1335
	   f_instruction_name(what->fi_code), f_type_name(T_CLIST), f_type_name(v1.type));
#line 1335
;
    
#line 1336 "filter/f-inst.c"
 #line 1336 "filter/f-inst.c"
 if (v2.type != (T_CLIST))
#line 1336
  runtime("Argument 2 of %s must be of type %s, got type %s",
#line 1336
	   f_instruction_name(what->fi_code), f_type_name(T_CLIST), f_type_name(v2.type));
#line 1336
;
    #line 1337 "filter/f-inst.c"
;
     
#line 1338 "filter/f-inst.c"
 do { res =  (struct f_val) { .type = T_CLIST, .val.ad =  int_set_union(fpool, v1.val.ad, v2.val.ad)  } ; fstk->vcnt++; } while (0);
  }

  
  #undef whati
#line 1341 "filter/f-inst.c"
  break;
#line 1341

#line 1341

#line 1348 "filter/f-inst.c"
 /* Constructor for FI_ECLIST_ADD_EC */
#line 1348
  case FI_ECLIST_ADD_EC:
#line 1348
  #define whati (&(what->i_FI_ECLIST_ADD_EC))
#line 1348
  if (fstk->vcnt < 2) runtime("Stack underflow");
#line 1348
  fstk->vcnt -= 2;
#line 1348
  #line 1341 "filter/f-inst.c"
 {
    
#line 1342 "filter/f-inst.c"
 #line 1342 "filter/f-inst.c"
 if (v1.type != (T_ECLIST))
#line 1342
  runtime("Argument 1 of %s must be of type %s, got type %s",
#line 1342
	   f_instruction_name(what->fi_code), f_type_name(T_ECLIST), f_type_name(v1.type));
#line 1342
;
    
#line 1343 "filter/f-inst.c"
 #line 1343 "filter/f-inst.c"
 if (v2.type != (T_EC))
#line 1343
  runtime("Argument 2 of %s must be of type %s, got type %s",
#line 1343
	   f_instruction_name(what->fi_code), f_type_name(T_EC), f_type_name(v2.type));
#line 1343
;
    #line 1344 "filter/f-inst.c"
;
     
#line 1345 "filter/f-inst.c"
 do { res =  (struct f_val) { .type = T_ECLIST, .val.ad =  ec_set_add(fpool, v1.val.ad, v2.val.ec)  } ; fstk->vcnt++; } while (0);
  }

  
  #undef whati
#line 1348 "filter/f-inst.c"
  break;
#line 1348

#line 1348

#line 1355 "filter/f-inst.c"
 /* Constructor for FI_ECLIST_ADD_ECLIST */
#line 1355
  case FI_ECLIST_ADD_ECLIST:
#line 1355
  #define whati (&(what->i_FI_ECLIST_ADD_ECLIST))
#line 1355
  if (fstk->vcnt < 2) runtime("Stack underflow");
#line 1355
  fstk->vcnt -= 2;
#line 1355
  #line 1348 "filter/f-inst.c"
 {
    
#line 1349 "filter/f-inst.c"
 #line 1349 "filter/f-inst.c"
 if (v1.type != (T_ECLIST))
#line 1349
  runtime("Argument 1 of %s must be of type %s, got type %s",
#line 1349
	   f_instruction_name(what->fi_code), f_type_name(T_ECLIST), f_type_name(v1.type));
#line 1349
;
    
#line 1350 "filter/f-inst.c"
 #line 1350 "filter/f-inst.c"
 if (v2.type != (T_ECLIST))
#line 1350
  runtime("Argument 2 of %s must be of type %s, got type %s",
#line 1350
	   f_instruction_name(what->fi_code), f_type_name(T_ECLIST), f_type_name(v2.type));
#line 1350
;
    #line 1351 "filter/f-inst.c"
;
     
#line 1352 "filter/f-inst.c"
 do { res =  (struct f_val) { .type = T_ECLIST, .val.ad =  ec_set_union(fpool, v1.val.ad, v2.val.ad)  } ; fstk->vcnt++; } while (0);
  }

  
  #undef whati
#line 1355 "filter/f-inst.c"
  break;
#line 1355

#line 1355

#line 1362 "filter/f-inst.c"
 /* Constructor for FI_LCLIST_ADD_LC */
#line 1362
  case FI_LCLIST_ADD_LC:
#line 1362
  #define whati (&(what->i_FI_LCLIST_ADD_LC))
#line 1362
  if (fstk->vcnt < 2) runtime("Stack underflow");
#line 1362
  fstk->vcnt -= 2;
#line 1362
  #line 1355 "filter/f-inst.c"
 {
    
#line 1356 "filter/f-inst.c"
 #line 1356 "filter/f-inst.c"
 if (v1.type != (T_LCLIST))
#line 1356
  runtime("Argument 1 of %s must be of type %s, got type %s",
#line 1356
	   f_instruction_name(what->fi_code), f_type_name(T_LCLIST), f_type_name(v1.type));
#line 1356
;
    
#line 1357 "filter/f-inst.c"
 #line 1357 "filter/f-inst.c"
 if (v2.type != (T_LC))
#line 1357
  runtime("Argument 2 of %s must be of type %s, got type %s",
#line 1357
	   f_instruction_name(what->fi_code), f_type_name(T_LC), f_type_name(v2.type));
#line 1357
;
    #line 1358 "filter/f-inst.c"
;
     
#line 1359 "filter/f-inst.c"
 do { res =  (struct f_val) { .type = T_LCLIST, .val.ad =  lc_set_add(fpool, v1.val.ad, v2.val.lc)  } ; fstk->vcnt++; } while (0);
  }

  
  #undef whati
#line 1362 "filter/f-inst.c"
  break;
#line 1362

#line 1362

#line 1369 "filter/f-inst.c"
 /* Constructor for FI_LCLIST_ADD_LCLIST */
#line 1369
  case FI_LCLIST_ADD_LCLIST:
#line 1369
  #define whati (&(what->i_FI_LCLIST_ADD_LCLIST))
#line 1369
  if (fstk->vcnt < 2) runtime("Stack underflow");
#line 1369
  fstk->vcnt -= 2;
#line 1369
  #line 1362 "filter/f-inst.c"
 {
    
#line 1363 "filter/f-inst.c"
 #line 1363 "filter/f-inst.c"
 if (v1.type != (T_LCLIST))
#line 1363
  runtime("Argument 1 of %s must be of type %s, got type %s",
#line 1363
	   f_instruction_name(what->fi_code), f_type_name(T_LCLIST), f_type_name(v1.type));
#line 1363
;
    
#line 1364 "filter/f-inst.c"
 #line 1364 "filter/f-inst.c"
 if (v2.type != (T_LCLIST))
#line 1364
  runtime("Argument 2 of %s must be of type %s, got type %s",
#line 1364
	   f_instruction_name(what->fi_code), f_type_name(T_LCLIST), f_type_name(v2.type));
#line 1364
;
    #line 1365 "filter/f-inst.c"
;
     
#line 1366 "filter/f-inst.c"
 do { res =  (struct f_val) { .type = T_LCLIST, .val.ad =  lc_set_union(fpool, v1.val.ad, v2.val.ad)  } ; fstk->vcnt++; } while (0);
  }

  
  #undef whati
#line 1369 "filter/f-inst.c"
  break;
#line 1369

#line 1369

#line 1376 "filter/f-inst.c"
 /* Constructor for FI_PATH_DELETE_INT */
#line 1376
  case FI_PATH_DELETE_INT:
#line 1376
  #define whati (&(what->i_FI_PATH_DELETE_INT))
#line 1376
  if (fstk->vcnt < 2) runtime("Stack underflow");
#line 1376
  fstk->vcnt -= 2;
#line 1376
  #line 1369 "filter/f-inst.c"
 {
    
#line 1370 "filter/f-inst.c"
 #line 1370 "filter/f-inst.c"
 if (v1.type != (T_PATH))
#line 1370
  runtime("Argument 1 of %s must be of type %s, got type %s",
#line 1370
	   f_instruction_name(what->fi_code), f_type_name(T_PATH), f_type_name(v1.type));
#line 1370
;
    
#line 1371 "filter/f-inst.c"
 #line 1371 "filter/f-inst.c"
 if (v2.type != (T_INT))
#line 1371
  runtime("Argument 2 of %s must be of type %s, got type %s",
#line 1371
	   f_instruction_name(what->fi_code), f_type_name(T_INT), f_type_name(v2.type));
#line 1371
;
    #line 1372 "filter/f-inst.c"
;
     
#line 1373 "filter/f-inst.c"
 do { res =  (struct f_val) { .type = T_PATH, .val.ad =  as_path_filter(fpool, v1.val.ad, &v2, 0)  } ; fstk->vcnt++; } while (0);
  }

  
  #undef whati
#line 1376 "filter/f-inst.c"
  break;
#line 1376

#line 1376

#line 1388 "filter/f-inst.c"
 /* Constructor for FI_PATH_DELETE_SET */
#line 1388
  case FI_PATH_DELETE_SET:
#line 1388
  #define whati (&(what->i_FI_PATH_DELETE_SET))
#line 1388
  if (fstk->vcnt < 2) runtime("Stack underflow");
#line 1388
  fstk->vcnt -= 2;
#line 1388
  #line 1376 "filter/f-inst.c"
 {
    
#line 1377 "filter/f-inst.c"
 #line 1377 "filter/f-inst.c"
 if (v1.type != (T_PATH))
#line 1377
  runtime("Argument 1 of %s must be of type %s, got type %s",
#line 1377
	   f_instruction_name(what->fi_code), f_type_name(T_PATH), f_type_name(v1.type));
#line 1377
;
    
#line 1378 "filter/f-inst.c"
 #line 1378 "filter/f-inst.c"
 if (v2.type != (T_SET))
#line 1378
  runtime("Argument 2 of %s must be of type %s, got type %s",
#line 1378
	   f_instruction_name(what->fi_code), f_type_name(T_SET), f_type_name(v2.type));
#line 1378
;
    #line 1379 "filter/f-inst.c"
;

    if (!path_set_type(v2.val.t))
      runtime("Mismatched set type");

     
#line 1384 "filter/f-inst.c"
 do { res =  (struct f_val) { .type = T_PATH, .val.ad =  as_path_filter(fpool, v1.val.ad, &v2, 0)  } ; fstk->vcnt++; } while (0);
  }

  /* Community list delete */
  
  #undef whati
#line 1388 "filter/f-inst.c"
  break;
#line 1388

#line 1388

#line 1396 "filter/f-inst.c"
 /* Constructor for FI_CLIST_DELETE_PAIR */
#line 1396
  case FI_CLIST_DELETE_PAIR:
#line 1396
  #define whati (&(what->i_FI_CLIST_DELETE_PAIR))
#line 1396
  if (fstk->vcnt < 2) runtime("Stack underflow");
#line 1396
  fstk->vcnt -= 2;
#line 1396
  #line 1388 "filter/f-inst.c"
 {
    
#line 1389 "filter/f-inst.c"
 #line 1389 "filter/f-inst.c"
 if (v1.type != (T_CLIST))
#line 1389
  runtime("Argument 1 of %s must be of type %s, got type %s",
#line 1389
	   f_instruction_name(what->fi_code), f_type_name(T_CLIST), f_type_name(v1.type));
#line 1389
;
    
#line 1390 "filter/f-inst.c"
 #line 1390 "filter/f-inst.c"
 if (v2.type != (T_PAIR))
#line 1390
  runtime("Argument 2 of %s must be of type %s, got type %s",
#line 1390
	   f_instruction_name(what->fi_code), f_type_name(T_PAIR), f_type_name(v2.type));
#line 1390
;
    #line 1391 "filter/f-inst.c"
;
     
#line 1392 "filter/f-inst.c"
 do { res =  (struct f_val) { .type = T_CLIST, .val.ad =  int_set_del(fpool, v1.val.ad, v2.val.i)  } ; fstk->vcnt++; } while (0);
  }

  /* Hack for gw_mpls_list */
  
  #undef whati
#line 1396 "filter/f-inst.c"
  break;
#line 1396

#line 1396

#line 1403 "filter/f-inst.c"
 /* Constructor for FI_CLIST_DELETE_INT */
#line 1403
  case FI_CLIST_DELETE_INT:
#line 1403
  #define whati (&(what->i_FI_CLIST_DELETE_INT))
#line 1403
  if (fstk->vcnt < 2) runtime("Stack underflow");
#line 1403
  fstk->vcnt -= 2;
#line 1403
  #line 1396 "filter/f-inst.c"
 {
    
#line 1397 "filter/f-inst.c"
 #line 1397 "filter/f-inst.c"
 if (v1.type != (T_CLIST))
#line 1397
  runtime("Argument 1 of %s must be of type %s, got type %s",
#line 1397
	   f_instruction_name(what->fi_code), f_type_name(T_CLIST), f_type_name(v1.type));
#line 1397
;
    
#line 1398 "filter/f-inst.c"
 #line 1398 "filter/f-inst.c"
 if (v2.type != (T_INT))
#line 1398
  runtime("Argument 2 of %s must be of type %s, got type %s",
#line 1398
	   f_instruction_name(what->fi_code), f_type_name(T_INT), f_type_name(v2.type));
#line 1398
;
    #line 1399 "filter/f-inst.c"
;
     
#line 1400 "filter/f-inst.c"
 do { res =  (struct f_val) { .type = T_CLIST, .val.ad =  int_set_del(fpool, v1.val.ad, v2.val.i)  } ; fstk->vcnt++; } while (0);
  }

  
  #undef whati
#line 1403 "filter/f-inst.c"
  break;
#line 1403

#line 1403

#line 1417 "filter/f-inst.c"
 /* Constructor for FI_CLIST_DELETE_IP */
#line 1417
  case FI_CLIST_DELETE_IP:
#line 1417
  #define whati (&(what->i_FI_CLIST_DELETE_IP))
#line 1417
  if (fstk->vcnt < 2) runtime("Stack underflow");
#line 1417
  fstk->vcnt -= 2;
#line 1417
  #line 1403 "filter/f-inst.c"
 {
    
#line 1404 "filter/f-inst.c"
 #line 1404 "filter/f-inst.c"
 if (v1.type != (T_CLIST))
#line 1404
  runtime("Argument 1 of %s must be of type %s, got type %s",
#line 1404
	   f_instruction_name(what->fi_code), f_type_name(T_CLIST), f_type_name(v1.type));
#line 1404
;
    
#line 1405 "filter/f-inst.c"
 #line 1405 "filter/f-inst.c"
 if (v2.type != (T_IP))
#line 1405
  runtime("Argument 2 of %s must be of type %s, got type %s",
#line 1405
	   f_instruction_name(what->fi_code), f_type_name(T_IP), f_type_name(v2.type));
#line 1405
;
    #line 1406 "filter/f-inst.c"
;

    ;
#line 1413 "filter/f-inst.c"
    if (!val_is_ip4(&v2)) runtime("Mismatched IP type");
     
#line 1414 "filter/f-inst.c"
 do { res =  (struct f_val) { .type = T_CLIST, .val.ad =  int_set_del(fpool, v1.val.ad, ipa_to_u32(v2.val.ip))  } ; fstk->vcnt++; } while (0);
  }

  
  #undef whati
#line 1417 "filter/f-inst.c"
  break;
#line 1417

#line 1417

#line 1424 "filter/f-inst.c"
 /* Constructor for FI_CLIST_DELETE_QUAD */
#line 1424
  case FI_CLIST_DELETE_QUAD:
#line 1424
  #define whati (&(what->i_FI_CLIST_DELETE_QUAD))
#line 1424
  if (fstk->vcnt < 2) runtime("Stack underflow");
#line 1424
  fstk->vcnt -= 2;
#line 1424
  #line 1417 "filter/f-inst.c"
 {
    
#line 1418 "filter/f-inst.c"
 #line 1418 "filter/f-inst.c"
 if (v1.type != (T_CLIST))
#line 1418
  runtime("Argument 1 of %s must be of type %s, got type %s",
#line 1418
	   f_instruction_name(what->fi_code), f_type_name(T_CLIST), f_type_name(v1.type));
#line 1418
;
    
#line 1419 "filter/f-inst.c"
 #line 1419 "filter/f-inst.c"
 if (v2.type != (T_QUAD))
#line 1419
  runtime("Argument 2 of %s must be of type %s, got type %s",
#line 1419
	   f_instruction_name(what->fi_code), f_type_name(T_QUAD), f_type_name(v2.type));
#line 1419
;
    #line 1420 "filter/f-inst.c"
;
     
#line 1421 "filter/f-inst.c"
 do { res =  (struct f_val) { .type = T_CLIST, .val.ad =  int_set_del(fpool, v1.val.ad, v2.val.i)  } ; fstk->vcnt++; } while (0);
  }

  
  #undef whati
#line 1424 "filter/f-inst.c"
  break;
#line 1424

#line 1424

#line 1431 "filter/f-inst.c"
 /* Constructor for FI_CLIST_DELETE_CLIST */
#line 1431
  case FI_CLIST_DELETE_CLIST:
#line 1431
  #define whati (&(what->i_FI_CLIST_DELETE_CLIST))
#line 1431
  if (fstk->vcnt < 2) runtime("Stack underflow");
#line 1431
  fstk->vcnt -= 2;
#line 1431
  #line 1424 "filter/f-inst.c"
 {
    
#line 1425 "filter/f-inst.c"
 #line 1425 "filter/f-inst.c"
 if (v1.type != (T_CLIST))
#line 1425
  runtime("Argument 1 of %s must be of type %s, got type %s",
#line 1425
	   f_instruction_name(what->fi_code), f_type_name(T_CLIST), f_type_name(v1.type));
#line 1425
;
    
#line 1426 "filter/f-inst.c"
 #line 1426 "filter/f-inst.c"
 if (v2.type != (T_CLIST))
#line 1426
  runtime("Argument 2 of %s must be of type %s, got type %s",
#line 1426
	   f_instruction_name(what->fi_code), f_type_name(T_CLIST), f_type_name(v2.type));
#line 1426
;
    #line 1427 "filter/f-inst.c"
;
     
#line 1428 "filter/f-inst.c"
 do { res =  (struct f_val) { .type = T_CLIST, .val.ad =  clist_filter(fpool, v1.val.ad, &v2, 0)  } ; fstk->vcnt++; } while (0);
  }

  
  #undef whati
#line 1431 "filter/f-inst.c"
  break;
#line 1431

#line 1431

#line 1442 "filter/f-inst.c"
 /* Constructor for FI_CLIST_DELETE_SET */
#line 1442
  case FI_CLIST_DELETE_SET:
#line 1442
  #define whati (&(what->i_FI_CLIST_DELETE_SET))
#line 1442
  if (fstk->vcnt < 2) runtime("Stack underflow");
#line 1442
  fstk->vcnt -= 2;
#line 1442
  #line 1431 "filter/f-inst.c"
 {
    
#line 1432 "filter/f-inst.c"
 #line 1432 "filter/f-inst.c"
 if (v1.type != (T_CLIST))
#line 1432
  runtime("Argument 1 of %s must be of type %s, got type %s",
#line 1432
	   f_instruction_name(what->fi_code), f_type_name(T_CLIST), f_type_name(v1.type));
#line 1432
;
    
#line 1433 "filter/f-inst.c"
 #line 1433 "filter/f-inst.c"
 if (v2.type != (T_SET))
#line 1433
  runtime("Argument 2 of %s must be of type %s, got type %s",
#line 1433
	   f_instruction_name(what->fi_code), f_type_name(T_SET), f_type_name(v2.type));
#line 1433
;
    #line 1434 "filter/f-inst.c"
;

    if (!clist_set_type(v2.val.t, &(struct f_val){}))
      runtime("Mismatched set type");

     
#line 1439 "filter/f-inst.c"
 do { res =  (struct f_val) { .type = T_CLIST, .val.ad =  clist_filter(fpool, v1.val.ad, &v2, 0)  } ; fstk->vcnt++; } while (0);
  }

  
  #undef whati
#line 1442 "filter/f-inst.c"
  break;
#line 1442

#line 1442

#line 1449 "filter/f-inst.c"
 /* Constructor for FI_ECLIST_DELETE_EC */
#line 1449
  case FI_ECLIST_DELETE_EC:
#line 1449
  #define whati (&(what->i_FI_ECLIST_DELETE_EC))
#line 1449
  if (fstk->vcnt < 2) runtime("Stack underflow");
#line 1449
  fstk->vcnt -= 2;
#line 1449
  #line 1442 "filter/f-inst.c"
 {
    
#line 1443 "filter/f-inst.c"
 #line 1443 "filter/f-inst.c"
 if (v1.type != (T_ECLIST))
#line 1443
  runtime("Argument 1 of %s must be of type %s, got type %s",
#line 1443
	   f_instruction_name(what->fi_code), f_type_name(T_ECLIST), f_type_name(v1.type));
#line 1443
;
    
#line 1444 "filter/f-inst.c"
 #line 1444 "filter/f-inst.c"
 if (v2.type != (T_EC))
#line 1444
  runtime("Argument 2 of %s must be of type %s, got type %s",
#line 1444
	   f_instruction_name(what->fi_code), f_type_name(T_EC), f_type_name(v2.type));
#line 1444
;
    #line 1445 "filter/f-inst.c"
;
     
#line 1446 "filter/f-inst.c"
 do { res =  (struct f_val) { .type = T_ECLIST, .val.ad =  ec_set_del(fpool, v1.val.ad, v2.val.ec)  } ; fstk->vcnt++; } while (0);
  }

  
  #undef whati
#line 1449 "filter/f-inst.c"
  break;
#line 1449

#line 1449

#line 1456 "filter/f-inst.c"
 /* Constructor for FI_ECLIST_DELETE_ECLIST */
#line 1456
  case FI_ECLIST_DELETE_ECLIST:
#line 1456
  #define whati (&(what->i_FI_ECLIST_DELETE_ECLIST))
#line 1456
  if (fstk->vcnt < 2) runtime("Stack underflow");
#line 1456
  fstk->vcnt -= 2;
#line 1456
  #line 1449 "filter/f-inst.c"
 {
    
#line 1450 "filter/f-inst.c"
 #line 1450 "filter/f-inst.c"
 if (v1.type != (T_ECLIST))
#line 1450
  runtime("Argument 1 of %s must be of type %s, got type %s",
#line 1450
	   f_instruction_name(what->fi_code), f_type_name(T_ECLIST), f_type_name(v1.type));
#line 1450
;
    
#line 1451 "filter/f-inst.c"
 #line 1451 "filter/f-inst.c"
 if (v2.type != (T_ECLIST))
#line 1451
  runtime("Argument 2 of %s must be of type %s, got type %s",
#line 1451
	   f_instruction_name(what->fi_code), f_type_name(T_ECLIST), f_type_name(v2.type));
#line 1451
;
    #line 1452 "filter/f-inst.c"
;
     
#line 1453 "filter/f-inst.c"
 do { res =  (struct f_val) { .type = T_ECLIST, .val.ad =  eclist_filter(fpool, v1.val.ad, &v2, 0)  } ; fstk->vcnt++; } while (0);
  }

  
  #undef whati
#line 1456 "filter/f-inst.c"
  break;
#line 1456

#line 1456

#line 1467 "filter/f-inst.c"
 /* Constructor for FI_ECLIST_DELETE_SET */
#line 1467
  case FI_ECLIST_DELETE_SET:
#line 1467
  #define whati (&(what->i_FI_ECLIST_DELETE_SET))
#line 1467
  if (fstk->vcnt < 2) runtime("Stack underflow");
#line 1467
  fstk->vcnt -= 2;
#line 1467
  #line 1456 "filter/f-inst.c"
 {
    
#line 1457 "filter/f-inst.c"
 #line 1457 "filter/f-inst.c"
 if (v1.type != (T_ECLIST))
#line 1457
  runtime("Argument 1 of %s must be of type %s, got type %s",
#line 1457
	   f_instruction_name(what->fi_code), f_type_name(T_ECLIST), f_type_name(v1.type));
#line 1457
;
    
#line 1458 "filter/f-inst.c"
 #line 1458 "filter/f-inst.c"
 if (v2.type != (T_SET))
#line 1458
  runtime("Argument 2 of %s must be of type %s, got type %s",
#line 1458
	   f_instruction_name(what->fi_code), f_type_name(T_SET), f_type_name(v2.type));
#line 1458
;
    #line 1459 "filter/f-inst.c"
;

    if (!eclist_set_type(v2.val.t))
      runtime("Mismatched set type");

     
#line 1464 "filter/f-inst.c"
 do { res =  (struct f_val) { .type = T_ECLIST, .val.ad =  eclist_filter(fpool, v1.val.ad, &v2, 0)  } ; fstk->vcnt++; } while (0);
  }

  
  #undef whati
#line 1467 "filter/f-inst.c"
  break;
#line 1467

#line 1467

#line 1474 "filter/f-inst.c"
 /* Constructor for FI_LCLIST_DELETE_LC */
#line 1474
  case FI_LCLIST_DELETE_LC:
#line 1474
  #define whati (&(what->i_FI_LCLIST_DELETE_LC))
#line 1474
  if (fstk->vcnt < 2) runtime("Stack underflow");
#line 1474
  fstk->vcnt -= 2;
#line 1474
  #line 1467 "filter/f-inst.c"
 {
    
#line 1468 "filter/f-inst.c"
 #line 1468 "filter/f-inst.c"
 if (v1.type != (T_LCLIST))
#line 1468
  runtime("Argument 1 of %s must be of type %s, got type %s",
#line 1468
	   f_instruction_name(what->fi_code), f_type_name(T_LCLIST), f_type_name(v1.type));
#line 1468
;
    
#line 1469 "filter/f-inst.c"
 #line 1469 "filter/f-inst.c"
 if (v2.type != (T_LC))
#line 1469
  runtime("Argument 2 of %s must be of type %s, got type %s",
#line 1469
	   f_instruction_name(what->fi_code), f_type_name(T_LC), f_type_name(v2.type));
#line 1469
;
    #line 1470 "filter/f-inst.c"
;
     
#line 1471 "filter/f-inst.c"
 do { res =  (struct f_val) { .type = T_LCLIST, .val.ad =  lc_set_del(fpool, v1.val.ad, v2.val.lc)  } ; fstk->vcnt++; } while (0);
  }

  
  #undef whati
#line 1474 "filter/f-inst.c"
  break;
#line 1474

#line 1474

#line 1481 "filter/f-inst.c"
 /* Constructor for FI_LCLIST_DELETE_LCLIST */
#line 1481
  case FI_LCLIST_DELETE_LCLIST:
#line 1481
  #define whati (&(what->i_FI_LCLIST_DELETE_LCLIST))
#line 1481
  if (fstk->vcnt < 2) runtime("Stack underflow");
#line 1481
  fstk->vcnt -= 2;
#line 1481
  #line 1474 "filter/f-inst.c"
 {
    
#line 1475 "filter/f-inst.c"
 #line 1475 "filter/f-inst.c"
 if (v1.type != (T_LCLIST))
#line 1475
  runtime("Argument 1 of %s must be of type %s, got type %s",
#line 1475
	   f_instruction_name(what->fi_code), f_type_name(T_LCLIST), f_type_name(v1.type));
#line 1475
;
    
#line 1476 "filter/f-inst.c"
 #line 1476 "filter/f-inst.c"
 if (v2.type != (T_LCLIST))
#line 1476
  runtime("Argument 2 of %s must be of type %s, got type %s",
#line 1476
	   f_instruction_name(what->fi_code), f_type_name(T_LCLIST), f_type_name(v2.type));
#line 1476
;
    #line 1477 "filter/f-inst.c"
;
     
#line 1478 "filter/f-inst.c"
 do { res =  (struct f_val) { .type = T_LCLIST, .val.ad =  lclist_filter(fpool, v1.val.ad, &v2, 0)  } ; fstk->vcnt++; } while (0);
  }

  
  #undef whati
#line 1481 "filter/f-inst.c"
  break;
#line 1481

#line 1481

#line 1492 "filter/f-inst.c"
 /* Constructor for FI_LCLIST_DELETE_SET */
#line 1492
  case FI_LCLIST_DELETE_SET:
#line 1492
  #define whati (&(what->i_FI_LCLIST_DELETE_SET))
#line 1492
  if (fstk->vcnt < 2) runtime("Stack underflow");
#line 1492
  fstk->vcnt -= 2;
#line 1492
  #line 1481 "filter/f-inst.c"
 {
    
#line 1482 "filter/f-inst.c"
 #line 1482 "filter/f-inst.c"
 if (v1.type != (T_LCLIST))
#line 1482
  runtime("Argument 1 of %s must be of type %s, got type %s",
#line 1482
	   f_instruction_name(what->fi_code), f_type_name(T_LCLIST), f_type_name(v1.type));
#line 1482
;
    
#line 1483 "filter/f-inst.c"
 #line 1483 "filter/f-inst.c"
 if (v2.type != (T_SET))
#line 1483
  runtime("Argument 2 of %s must be of type %s, got type %s",
#line 1483
	   f_instruction_name(what->fi_code), f_type_name(T_SET), f_type_name(v2.type));
#line 1483
;
    #line 1484 "filter/f-inst.c"
;

    if (!lclist_set_type(v2.val.t))
      runtime("Mismatched set type");

     
#line 1489 "filter/f-inst.c"
 do { res =  (struct f_val) { .type = T_LCLIST, .val.ad =  lclist_filter(fpool, v1.val.ad, &v2, 0)  } ; fstk->vcnt++; } while (0);
  }

  
  #undef whati
#line 1492 "filter/f-inst.c"
  break;
#line 1492

#line 1492

#line 1503 "filter/f-inst.c"
 /* Constructor for FI_PATH_FILTER_SET */
#line 1503
  case FI_PATH_FILTER_SET:
#line 1503
  #define whati (&(what->i_FI_PATH_FILTER_SET))
#line 1503
  if (fstk->vcnt < 2) runtime("Stack underflow");
#line 1503
  fstk->vcnt -= 2;
#line 1503
  #line 1492 "filter/f-inst.c"
 {
    
#line 1493 "filter/f-inst.c"
 #line 1493 "filter/f-inst.c"
 if (v1.type != (T_PATH))
#line 1493
  runtime("Argument 1 of %s must be of type %s, got type %s",
#line 1493
	   f_instruction_name(what->fi_code), f_type_name(T_PATH), f_type_name(v1.type));
#line 1493
;
    
#line 1494 "filter/f-inst.c"
 #line 1494 "filter/f-inst.c"
 if (v2.type != (T_SET))
#line 1494
  runtime("Argument 2 of %s must be of type %s, got type %s",
#line 1494
	   f_instruction_name(what->fi_code), f_type_name(T_SET), f_type_name(v2.type));
#line 1494
;
    #line 1495 "filter/f-inst.c"
;

    if (!path_set_type(v2.val.t))
      runtime("Mismatched set type");

     
#line 1500 "filter/f-inst.c"
 do { res =  (struct f_val) { .type = T_PATH, .val.ad =  as_path_filter(fpool, v1.val.ad, &v2, 1)  } ; fstk->vcnt++; } while (0);
  }

  
  #undef whati
#line 1503 "filter/f-inst.c"
  break;
#line 1503

#line 1503

#line 1510 "filter/f-inst.c"
 /* Constructor for FI_CLIST_FILTER_CLIST */
#line 1510
  case FI_CLIST_FILTER_CLIST:
#line 1510
  #define whati (&(what->i_FI_CLIST_FILTER_CLIST))
#line 1510
  if (fstk->vcnt < 2) runtime("Stack underflow");
#line 1510
  fstk->vcnt -= 2;
#line 1510
  #line 1503 "filter/f-inst.c"
 {
    
#line 1504 "filter/f-inst.c"
 #line 1504 "filter/f-inst.c"
 if (v1.type != (T_CLIST))
#line 1504
  runtime("Argument 1 of %s must be of type %s, got type %s",
#line 1504
	   f_instruction_name(what->fi_code), f_type_name(T_CLIST), f_type_name(v1.type));
#line 1504
;
    
#line 1505 "filter/f-inst.c"
 #line 1505 "filter/f-inst.c"
 if (v2.type != (T_CLIST))
#line 1505
  runtime("Argument 2 of %s must be of type %s, got type %s",
#line 1505
	   f_instruction_name(what->fi_code), f_type_name(T_CLIST), f_type_name(v2.type));
#line 1505
;
    #line 1506 "filter/f-inst.c"
;
     
#line 1507 "filter/f-inst.c"
 do { res =  (struct f_val) { .type = T_CLIST, .val.ad =  clist_filter(fpool, v1.val.ad, &v2, 1)  } ; fstk->vcnt++; } while (0);
  }

  
  #undef whati
#line 1510 "filter/f-inst.c"
  break;
#line 1510

#line 1510

#line 1521 "filter/f-inst.c"
 /* Constructor for FI_CLIST_FILTER_SET */
#line 1521
  case FI_CLIST_FILTER_SET:
#line 1521
  #define whati (&(what->i_FI_CLIST_FILTER_SET))
#line 1521
  if (fstk->vcnt < 2) runtime("Stack underflow");
#line 1521
  fstk->vcnt -= 2;
#line 1521
  #line 1510 "filter/f-inst.c"
 {
    
#line 1511 "filter/f-inst.c"
 #line 1511 "filter/f-inst.c"
 if (v1.type != (T_CLIST))
#line 1511
  runtime("Argument 1 of %s must be of type %s, got type %s",
#line 1511
	   f_instruction_name(what->fi_code), f_type_name(T_CLIST), f_type_name(v1.type));
#line 1511
;
    
#line 1512 "filter/f-inst.c"
 #line 1512 "filter/f-inst.c"
 if (v2.type != (T_SET))
#line 1512
  runtime("Argument 2 of %s must be of type %s, got type %s",
#line 1512
	   f_instruction_name(what->fi_code), f_type_name(T_SET), f_type_name(v2.type));
#line 1512
;
    #line 1513 "filter/f-inst.c"
;

    if (!clist_set_type(v2.val.t, &(struct f_val){}))
      runtime("Mismatched set type");

     
#line 1518 "filter/f-inst.c"
 do { res =  (struct f_val) { .type = T_CLIST, .val.ad =  clist_filter(fpool, v1.val.ad, &v2, 1)  } ; fstk->vcnt++; } while (0);
  }

  
  #undef whati
#line 1521 "filter/f-inst.c"
  break;
#line 1521

#line 1521

#line 1528 "filter/f-inst.c"
 /* Constructor for FI_ECLIST_FILTER_ECLIST */
#line 1528
  case FI_ECLIST_FILTER_ECLIST:
#line 1528
  #define whati (&(what->i_FI_ECLIST_FILTER_ECLIST))
#line 1528
  if (fstk->vcnt < 2) runtime("Stack underflow");
#line 1528
  fstk->vcnt -= 2;
#line 1528
  #line 1521 "filter/f-inst.c"
 {
    
#line 1522 "filter/f-inst.c"
 #line 1522 "filter/f-inst.c"
 if (v1.type != (T_ECLIST))
#line 1522
  runtime("Argument 1 of %s must be of type %s, got type %s",
#line 1522
	   f_instruction_name(what->fi_code), f_type_name(T_ECLIST), f_type_name(v1.type));
#line 1522
;
    
#line 1523 "filter/f-inst.c"
 #line 1523 "filter/f-inst.c"
 if (v2.type != (T_ECLIST))
#line 1523
  runtime("Argument 2 of %s must be of type %s, got type %s",
#line 1523
	   f_instruction_name(what->fi_code), f_type_name(T_ECLIST), f_type_name(v2.type));
#line 1523
;
    #line 1524 "filter/f-inst.c"
;
     
#line 1525 "filter/f-inst.c"
 do { res =  (struct f_val) { .type = T_ECLIST, .val.ad =  eclist_filter(fpool, v1.val.ad, &v2, 1)  } ; fstk->vcnt++; } while (0);
  }

  
  #undef whati
#line 1528 "filter/f-inst.c"
  break;
#line 1528

#line 1528

#line 1539 "filter/f-inst.c"
 /* Constructor for FI_ECLIST_FILTER_SET */
#line 1539
  case FI_ECLIST_FILTER_SET:
#line 1539
  #define whati (&(what->i_FI_ECLIST_FILTER_SET))
#line 1539
  if (fstk->vcnt < 2) runtime("Stack underflow");
#line 1539
  fstk->vcnt -= 2;
#line 1539
  #line 1528 "filter/f-inst.c"
 {
    
#line 1529 "filter/f-inst.c"
 #line 1529 "filter/f-inst.c"
 if (v1.type != (T_ECLIST))
#line 1529
  runtime("Argument 1 of %s must be of type %s, got type %s",
#line 1529
	   f_instruction_name(what->fi_code), f_type_name(T_ECLIST), f_type_name(v1.type));
#line 1529
;
    
#line 1530 "filter/f-inst.c"
 #line 1530 "filter/f-inst.c"
 if (v2.type != (T_SET))
#line 1530
  runtime("Argument 2 of %s must be of type %s, got type %s",
#line 1530
	   f_instruction_name(what->fi_code), f_type_name(T_SET), f_type_name(v2.type));
#line 1530
;
    #line 1531 "filter/f-inst.c"
;

    if (!eclist_set_type(v2.val.t))
      runtime("Mismatched set type");

     
#line 1536 "filter/f-inst.c"
 do { res =  (struct f_val) { .type = T_ECLIST, .val.ad =  eclist_filter(fpool, v1.val.ad, &v2, 1)  } ; fstk->vcnt++; } while (0);
  }

  
  #undef whati
#line 1539 "filter/f-inst.c"
  break;
#line 1539

#line 1539

#line 1546 "filter/f-inst.c"
 /* Constructor for FI_LCLIST_FILTER_LCLIST */
#line 1546
  case FI_LCLIST_FILTER_LCLIST:
#line 1546
  #define whati (&(what->i_FI_LCLIST_FILTER_LCLIST))
#line 1546
  if (fstk->vcnt < 2) runtime("Stack underflow");
#line 1546
  fstk->vcnt -= 2;
#line 1546
  #line 1539 "filter/f-inst.c"
 {
    
#line 1540 "filter/f-inst.c"
 #line 1540 "filter/f-inst.c"
 if (v1.type != (T_LCLIST))
#line 1540
  runtime("Argument 1 of %s must be of type %s, got type %s",
#line 1540
	   f_instruction_name(what->fi_code), f_type_name(T_LCLIST), f_type_name(v1.type));
#line 1540
;
    
#line 1541 "filter/f-inst.c"
 #line 1541 "filter/f-inst.c"
 if (v2.type != (T_LCLIST))
#line 1541
  runtime("Argument 2 of %s must be of type %s, got type %s",
#line 1541
	   f_instruction_name(what->fi_code), f_type_name(T_LCLIST), f_type_name(v2.type));
#line 1541
;
    #line 1542 "filter/f-inst.c"
;
     
#line 1543 "filter/f-inst.c"
 do { res =  (struct f_val) { .type = T_LCLIST, .val.ad =  lclist_filter(fpool, v1.val.ad, &v2, 1)  } ; fstk->vcnt++; } while (0);
  }

  
  #undef whati
#line 1546 "filter/f-inst.c"
  break;
#line 1546

#line 1546

#line 1557 "filter/f-inst.c"
 /* Constructor for FI_LCLIST_FILTER_SET */
#line 1557
  case FI_LCLIST_FILTER_SET:
#line 1557
  #define whati (&(what->i_FI_LCLIST_FILTER_SET))
#line 1557
  if (fstk->vcnt < 2) runtime("Stack underflow");
#line 1557
  fstk->vcnt -= 2;
#line 1557
  #line 1546 "filter/f-inst.c"
 {
    
#line 1547 "filter/f-inst.c"
 #line 1547 "filter/f-inst.c"
 if (v1.type != (T_LCLIST))
#line 1547
  runtime("Argument 1 of %s must be of type %s, got type %s",
#line 1547
	   f_instruction_name(what->fi_code), f_type_name(T_LCLIST), f_type_name(v1.type));
#line 1547
;
    
#line 1548 "filter/f-inst.c"
 #line 1548 "filter/f-inst.c"
 if (v2.type != (T_SET))
#line 1548
  runtime("Argument 2 of %s must be of type %s, got type %s",
#line 1548
	   f_instruction_name(what->fi_code), f_type_name(T_SET), f_type_name(v2.type));
#line 1548
;
    #line 1549 "filter/f-inst.c"
;

    if (!lclist_set_type(v2.val.t))
      runtime("Mismatched set type");

     
#line 1554 "filter/f-inst.c"
 do { res =  (struct f_val) { .type = T_LCLIST, .val.ad =  lclist_filter(fpool, v1.val.ad, &v2, 1)  } ; fstk->vcnt++; } while (0);
  }

  
  #undef whati
#line 1557 "filter/f-inst.c"
  break;
#line 1557

#line 1557

#line 1587 "filter/f-inst.c"
 /* Constructor for FI_ROA_CHECK_IMPLICIT */
#line 1587
  case FI_ROA_CHECK_IMPLICIT:
#line 1587
  #define whati (&(what->i_FI_ROA_CHECK_IMPLICIT))
#line 1587
  
#line 1587
  #line 1557 "filter/f-inst.c"
 {	/* ROA Check */
    ;
    #line 1559 "filter/f-inst.c"
const struct rtable_config * rtc = whati->rtc
#line 1559
;
    struct rtable *table = rtc->table;
    do { if (!fs->rte) runtime("No route to access"); } while (0);
    ACCESS_EATTRS;
    const net_addr *net = (*fs->rte)->net->n.addr;

    /* We ignore temporary attributes, probably not a problem here */
    /* 0x02 is a value of BA_AS_PATH, we don't want to include BGP headers */
    eattr *e = ea_find(*fs->eattrs, EA_CODE(PROTOCOL_BGP, 0x02));

    if (!e || ((e->type & EAF_TYPE_MASK) != EAF_TYPE_AS_PATH))
      runtime("Missing AS_PATH attribute");

    u32 as = 0;
    as_path_get_last(e->u.ptr, &as);

    if (!table)
      runtime("Missing ROA table");

    if (table->addr_type != NET_ROA4 && table->addr_type != NET_ROA6)
      runtime("Table type must be either ROA4 or ROA6");

    if (table->addr_type != (net->type == NET_IP4 ? NET_ROA4 : NET_ROA6))
       
#line 1582 "filter/f-inst.c"
 do { res =  (struct f_val) { .type = T_ENUM_ROA, .val.i = ROA_UNKNOWN } ; fstk->vcnt++; } while (0); /* Prefix and table type mismatch */
    else
       do { res =  (struct f_val) { .type = T_ENUM_ROA, .val.i =  net_roa_check(table, net, as)  } ; fstk->vcnt++; } while (0);
  }

  
  #undef whati
#line 1587 "filter/f-inst.c"
  break;
#line 1587

#line 1587

#line 1609 "filter/f-inst.c"
 /* Constructor for FI_ROA_CHECK_EXPLICIT */
#line 1609
  case FI_ROA_CHECK_EXPLICIT:
#line 1609
  #define whati (&(what->i_FI_ROA_CHECK_EXPLICIT))
#line 1609
  if (fstk->vcnt < 2) runtime("Stack underflow");
#line 1609
  fstk->vcnt -= 2;
#line 1609
  #line 1587 "filter/f-inst.c"
 {	/* ROA Check */
    ;
    
#line 1589 "filter/f-inst.c"
 #line 1589 "filter/f-inst.c"
 if (v1.type != (T_NET))
#line 1589
  runtime("Argument 1 of %s must be of type %s, got type %s",
#line 1589
	   f_instruction_name(what->fi_code), f_type_name(T_NET), f_type_name(v1.type));
#line 1589
;
    
#line 1590 "filter/f-inst.c"
 #line 1590 "filter/f-inst.c"
 if (v2.type != (T_INT))
#line 1590
  runtime("Argument 2 of %s must be of type %s, got type %s",
#line 1590
	   f_instruction_name(what->fi_code), f_type_name(T_INT), f_type_name(v2.type));
#line 1590
;
    #line 1591 "filter/f-inst.c"
const struct rtable_config * rtc = whati->rtc
#line 1591
;
    struct rtable *table = rtc->table;

    u32 as = v2.val.i;

    if (!table)
      runtime("Missing ROA table");

    if (table->addr_type != NET_ROA4 && table->addr_type != NET_ROA6)
      runtime("Table type must be either ROA4 or ROA6");

    if (table->addr_type != (v1.val.net->type == NET_IP4 ? NET_ROA4 : NET_ROA6))
       
#line 1603 "filter/f-inst.c"
 do { res =  (struct f_val) { .type = T_ENUM_ROA, .val.i = ROA_UNKNOWN } ; fstk->vcnt++; } while (0); /* Prefix and table type mismatch */
    else
       do { res =  (struct f_val) { .type = T_ENUM_ROA, .val.i =  net_roa_check(table, v1.val.net, as)  } ; fstk->vcnt++; } while (0);

  }

  
  #undef whati
#line 1609 "filter/f-inst.c"
  break;
#line 1609

#line 1609

#line 1625 "filter/f-inst.c"
 /* Constructor for FI_ASPA_CHECK_EXPLICIT */
#line 1625
  case FI_ASPA_CHECK_EXPLICIT:
#line 1625
  #define whati (&(what->i_FI_ASPA_CHECK_EXPLICIT))
#line 1625
  if (fstk->vcnt < 2) runtime("Stack underflow");
#line 1625
  fstk->vcnt -= 2;
#line 1625
  #line 1609 "filter/f-inst.c"
 {	/* ASPA Check */
    ;
    
#line 1611 "filter/f-inst.c"
 #line 1611 "filter/f-inst.c"
 if (v1.type != (T_PATH))
#line 1611
  runtime("Argument 1 of %s must be of type %s, got type %s",
#line 1611
	   f_instruction_name(what->fi_code), f_type_name(T_PATH), f_type_name(v1.type));
#line 1611
;
    
#line 1612 "filter/f-inst.c"
 #line 1612 "filter/f-inst.c"
 if (v2.type != (T_BOOL))
#line 1612
  runtime("Argument 2 of %s must be of type %s, got type %s",
#line 1612
	   f_instruction_name(what->fi_code), f_type_name(T_BOOL), f_type_name(v2.type));
#line 1612
;
    #line 1613 "filter/f-inst.c"
const struct rtable_config * rtc = whati->rtc
#line 1613
;
    struct rtable *table = rtc->table;

    if (!table)
      runtime("Missing ASPA table");

    if (table->addr_type != NET_ASPA)
      runtime("Table type must be ASPA");

     
#line 1622 "filter/f-inst.c"
 do { res =  (struct f_val) { .type = T_ENUM_ASPA, .val.i =  aspa_check(table, v1.val.ad, v2.val.i)  } ; fstk->vcnt++; } while (0);
  }

  
  #undef whati
#line 1625 "filter/f-inst.c"
  break;
#line 1625

#line 1625

#line 1640 "filter/f-inst.c"
 /* Constructor for FI_FROM_HEX */
#line 1640
  case FI_FROM_HEX:
#line 1640
  #define whati (&(what->i_FI_FROM_HEX))
#line 1640
  if (fstk->vcnt < 1) runtime("Stack underflow");
#line 1640
  fstk->vcnt -= 1;
#line 1640
  #line 1625 "filter/f-inst.c"
 {	/* Convert hex text to bytestring */
    
#line 1626 "filter/f-inst.c"
 #line 1626 "filter/f-inst.c"
 if (v1.type != (T_STRING))
#line 1626
  runtime("Argument 1 of %s must be of type %s, got type %s",
#line 1626
	   f_instruction_name(what->fi_code), f_type_name(T_STRING), f_type_name(v1.type));
#line 1626
;

    int len = bstrhextobin(v1.val.s, NULL);
    if (len < 0)
      runtime("Invalid hex string");

    struct adata *bs;
    bs = falloc(sizeof(struct adata) + len);
    bs->length = bstrhextobin(v1.val.s, bs->data);
    ASSERT(bs->length == (size_t) len);

     
#line 1637 "filter/f-inst.c"
 do { res =  (struct f_val) { .type = T_BYTESTRING, .val.bs = bs } ; fstk->vcnt++; } while (0);
  }

  
  #undef whati
#line 1640 "filter/f-inst.c"
  break;
#line 1640

#line 1640

#line 1645 "filter/f-inst.c"
 /* Constructor for FI_FORMAT */
#line 1645
  case FI_FORMAT:
#line 1645
  #define whati (&(what->i_FI_FORMAT))
#line 1645
  if (fstk->vcnt < 1) runtime("Stack underflow");
#line 1645
  fstk->vcnt -= 1;
#line 1645
  #line 1640 "filter/f-inst.c"
 {	/* Format */
    
#line 1641 "filter/f-inst.c"
;
     
#line 1642 "filter/f-inst.c"
 do { res =  (struct f_val) { .type = T_STRING, .val.s = val_format_str(fpool, &v1) } ; fstk->vcnt++; } while (0);
  }

  
  #undef whati
#line 1645 "filter/f-inst.c"
  break;
#line 1645

#line 1645

#line 825 "filter/decl.m4"
 /* Constructor for FI_ASSERT */
#line 825
  case FI_ASSERT:
#line 825
  #define whati (&(what->i_FI_ASSERT))
#line 825
  if (fstk->vcnt < 1) runtime("Stack underflow");
#line 825
  fstk->vcnt -= 1;
#line 825
  #line 1645 "filter/f-inst.c"
 {	/* Birdtest Assert */
    ;
    
#line 1647 "filter/f-inst.c"
 #line 1647 "filter/f-inst.c"
 if (v1.type != (T_BOOL))
#line 1647
  runtime("Argument 1 of %s must be of type %s, got type %s",
#line 1647
	   f_instruction_name(what->fi_code), f_type_name(T_BOOL), f_type_name(v1.type));
#line 1647
;

    #line 1649 "filter/f-inst.c"
const char * s = whati->s
#line 1649
;

    ASSERT(s);

    if (!bt_assert_hook)
      runtime("No bt_assert hook registered, can't assert");

    bt_assert_hook(v1.val.i, what);
  }
#line 825 "filter/decl.m4"

  #undef whati
#line 825 "filter/decl.m4"
  break;
#line 825

#line 825

#line 532 "filter/decl.m4"


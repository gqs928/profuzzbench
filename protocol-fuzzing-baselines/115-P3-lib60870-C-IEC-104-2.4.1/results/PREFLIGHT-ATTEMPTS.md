# Preflight attempts — lib60870-C 2.4.1

## Attempt 1: upstream virtual-destructor function-type check

The seed gate stopped before a fuzz campaign. Seven of 83 inputs replayed cleanly; 76 exited because UBSan's `function` check reported an indirect call through the `InformationObject` vtable at `cs101_information_objects.c:194`. Each concrete destructor is stored through an explicit cast to the common destructor callback signature. This reproduced across otherwise valid decoded objects; no AddressSanitizer report or out-of-bounds diagnostic was emitted.

The failed replay logs and TSV are retained in `preflight-attempt-01-function-type-ubsan/`. No formal fuzz time was consumed.

## Attempt 2: source option was not propagated

The same 7/83 versus 76/83 split occurred. Inspection of the generated `flags.make` showed that `-fno-sanitize=function` was missing because source properties set in the parent CMake directory did not reach the imported library target. The replay evidence is retained in `preflight-attempt-02-ubsan-flag-not-applied/`. Moving the property before `add_subdirectory` also left the nested compile rule unchanged. CMake 3.28 confirms that the property must be set in the target's directory scope; the profile now uses `TARGET_DIRECTORY lib60870`. The resulting per-source compile rule is being checked before another seed replay. No formal fuzz time was consumed in either attempt.

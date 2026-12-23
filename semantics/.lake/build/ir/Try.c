// Lean compiler output
// Module: Try
// Imports: public import Init public meta import Init public import Derive
#include <lean/lean.h>
#if defined(__clang__)
#pragma clang diagnostic ignored "-Wunused-parameter"
#pragma clang diagnostic ignored "-Wunused-label"
#elif defined(__GNUC__) && !defined(__CLANG__)
#pragma GCC diagnostic ignored "-Wunused-parameter"
#pragma GCC diagnostic ignored "-Wunused-label"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#endif
#ifdef __cplusplus
extern "C" {
#endif
lean_object* l_List_range(lean_object*);
lean_object* l_List_reverse___redArg(lean_object*);
lean_object* l_Nat_reprFast(lean_object*);
lean_object* lean_string_append(lean_object*, lean_object*);
lean_object* l_stdNext(lean_object*);
lean_object* lean_nat_div(lean_object*, lean_object*);
lean_object* lean_nat_mod(lean_object*, lean_object*);
uint8_t lean_nat_dec_eq(lean_object*, lean_object*);
lean_object* l_List_get_x3fInternal___redArg(lean_object*, lean_object*);
uint8_t lp_semantics_PS_wellFormed(lean_object*);
uint8_t lp_semantics_PS_mayStart(lean_object*, lean_object*, lean_object*, lean_object*);
lean_object* lean_nat_add(lean_object*, lean_object*);
lean_object* lp_semantics_PS_ending(lean_object*, lean_object*);
lean_object* lp_semantics_PS_Ending_order(lean_object*);
uint8_t lp_semantics_List_beq___at___00List_elem___at___00PS_derive_spec__4_spec__4(lean_object*, lean_object*);
lean_object* lp_semantics_PS_Told_read(lean_object*, lean_object*);
uint8_t lean_string_dec_eq(lean_object*, lean_object*);
lean_object* lp_semantics_PS_derive(lean_object*, lean_object*);
lean_object* l_List_lengthTR___redArg(lean_object*);
lean_object* lean_nat_sub(lean_object*, lean_object*);
lean_object* l_List_drop___redArg(lean_object*, lean_object*);
lean_object* lean_mk_empty_array_with_capacity(lean_object*);
lean_object* lean_array_to_list(lean_object*);
lean_object* l_List_foldl___at___00Array_appendList_spec__0___redArg(lean_object*, lean_object*);
lean_object* lp_semantics_PS_derive___boxed(lean_object*, lean_object*);
lean_object* lean_get_stdout();
lean_object* l_mkStdGen(lean_object*);
lean_object* lp_semantics_PS_instReprStep_repr___redArg(lean_object*);
lean_object* lean_string_length(lean_object*);
lean_object* lean_nat_to_int(lean_object*);
lean_object* l_Std_Format_pretty(lean_object*, lean_object*, lean_object*, lean_object*);
lean_object* lean_string_push(lean_object*, uint32_t);
lean_object* lp_semantics_PS_instReprTold_repr(lean_object*, lean_object*);
lean_object* lp_semantics_PS_instReprEnding_repr(lean_object*, lean_object*);
lean_object* l_String_decEq___boxed(lean_object*, lean_object*);
lean_object* l_List_eraseDupsBy___redArg(lean_object*, lean_object*);
uint8_t lp_semantics_List_elem___at___00PS_meet_spec__0(lean_object*, lean_object*);
uint8_t lp_semantics_PS_Step_excludes(lean_object*, lean_object*);
lean_object* l___private_Init_Data_List_Impl_0__List_takeTR_go___redArg(lean_object*, lean_object*, lean_object*, lean_object*);
uint8_t lean_nat_dec_lt(lean_object*, lean_object*);
lean_object* l_List_appendTR___redArg(lean_object*, lean_object*);
lean_object* l_List_getLast_x3f___redArg(lean_object*);
lean_object* l_List_head_x3f___redArg(lean_object*);
lean_object* lean_string_utf8_byte_size(lean_object*);
lean_object* l_String_Slice_toNat_x3f(lean_object*);
LEAN_EXPORT lean_object* lp_semantics_Try_below(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_Try_below___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_Try_oneIn(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_Try_oneIn___boxed(lean_object*, lean_object*);
static const lean_string_object lp_semantics_Try_cases___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 2, .m_capacity = 2, .m_length = 1, .m_data = "A"};
static const lean_object* lp_semantics_Try_cases___closed__0 = (const lean_object*)&lp_semantics_Try_cases___closed__0_value;
static const lean_string_object lp_semantics_Try_cases___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 2, .m_capacity = 2, .m_length = 1, .m_data = "x"};
static const lean_object* lp_semantics_Try_cases___closed__1 = (const lean_object*)&lp_semantics_Try_cases___closed__1_value;
static const lean_ctor_object lp_semantics_Try_cases___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 0}, .m_objs = {((lean_object*)&lp_semantics_Try_cases___closed__0_value),((lean_object*)&lp_semantics_Try_cases___closed__1_value)}};
static const lean_object* lp_semantics_Try_cases___closed__2 = (const lean_object*)&lp_semantics_Try_cases___closed__2_value;
static const lean_string_object lp_semantics_Try_cases___closed__3_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 2, .m_capacity = 2, .m_length = 1, .m_data = "y"};
static const lean_object* lp_semantics_Try_cases___closed__3 = (const lean_object*)&lp_semantics_Try_cases___closed__3_value;
static const lean_ctor_object lp_semantics_Try_cases___closed__4_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 0}, .m_objs = {((lean_object*)&lp_semantics_Try_cases___closed__0_value),((lean_object*)&lp_semantics_Try_cases___closed__3_value)}};
static const lean_object* lp_semantics_Try_cases___closed__4 = (const lean_object*)&lp_semantics_Try_cases___closed__4_value;
static const lean_string_object lp_semantics_Try_cases___closed__5_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 2, .m_capacity = 2, .m_length = 1, .m_data = "B"};
static const lean_object* lp_semantics_Try_cases___closed__5 = (const lean_object*)&lp_semantics_Try_cases___closed__5_value;
static const lean_ctor_object lp_semantics_Try_cases___closed__6_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 0}, .m_objs = {((lean_object*)&lp_semantics_Try_cases___closed__5_value),((lean_object*)&lp_semantics_Try_cases___closed__1_value)}};
static const lean_object* lp_semantics_Try_cases___closed__6 = (const lean_object*)&lp_semantics_Try_cases___closed__6_value;
static const lean_ctor_object lp_semantics_Try_cases___closed__7_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)&lp_semantics_Try_cases___closed__6_value),((lean_object*)(((size_t)(0) << 1) | 1))}};
static const lean_object* lp_semantics_Try_cases___closed__7 = (const lean_object*)&lp_semantics_Try_cases___closed__7_value;
static const lean_ctor_object lp_semantics_Try_cases___closed__8_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)&lp_semantics_Try_cases___closed__4_value),((lean_object*)&lp_semantics_Try_cases___closed__7_value)}};
static const lean_object* lp_semantics_Try_cases___closed__8 = (const lean_object*)&lp_semantics_Try_cases___closed__8_value;
static const lean_ctor_object lp_semantics_Try_cases___closed__9_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)&lp_semantics_Try_cases___closed__2_value),((lean_object*)&lp_semantics_Try_cases___closed__8_value)}};
static const lean_object* lp_semantics_Try_cases___closed__9 = (const lean_object*)&lp_semantics_Try_cases___closed__9_value;
LEAN_EXPORT const lean_object* lp_semantics_Try_cases = (const lean_object*)&lp_semantics_Try_cases___closed__9_value;
LEAN_EXPORT lean_object* lp_semantics_List_mapTR_loop___at___00Try_worlds_spec__0___lam__0(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_List_mapTR_loop___at___00Try_worlds_spec__0___lam__0___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_List_mapTR_loop___at___00Try_worlds_spec__0(lean_object*, lean_object*);
static const lean_ctor_object lp_semantics_Try_worlds___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 0}, .m_objs = {((lean_object*)&lp_semantics_Try_cases___closed__1_value),((lean_object*)&lp_semantics_Try_cases___closed__1_value)}};
static const lean_object* lp_semantics_Try_worlds___closed__0 = (const lean_object*)&lp_semantics_Try_worlds___closed__0_value;
static const lean_ctor_object lp_semantics_Try_worlds___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 0}, .m_objs = {((lean_object*)&lp_semantics_Try_cases___closed__1_value),((lean_object*)&lp_semantics_Try_cases___closed__3_value)}};
static const lean_object* lp_semantics_Try_worlds___closed__1 = (const lean_object*)&lp_semantics_Try_worlds___closed__1_value;
static const lean_ctor_object lp_semantics_Try_worlds___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 0}, .m_objs = {((lean_object*)&lp_semantics_Try_cases___closed__3_value),((lean_object*)&lp_semantics_Try_cases___closed__1_value)}};
static const lean_object* lp_semantics_Try_worlds___closed__2 = (const lean_object*)&lp_semantics_Try_worlds___closed__2_value;
static const lean_ctor_object lp_semantics_Try_worlds___closed__3_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 0}, .m_objs = {((lean_object*)&lp_semantics_Try_cases___closed__3_value),((lean_object*)&lp_semantics_Try_cases___closed__3_value)}};
static const lean_object* lp_semantics_Try_worlds___closed__3 = (const lean_object*)&lp_semantics_Try_worlds___closed__3_value;
static const lean_ctor_object lp_semantics_Try_worlds___closed__4_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)&lp_semantics_Try_worlds___closed__3_value),((lean_object*)(((size_t)(0) << 1) | 1))}};
static const lean_object* lp_semantics_Try_worlds___closed__4 = (const lean_object*)&lp_semantics_Try_worlds___closed__4_value;
static const lean_ctor_object lp_semantics_Try_worlds___closed__5_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)&lp_semantics_Try_worlds___closed__2_value),((lean_object*)&lp_semantics_Try_worlds___closed__4_value)}};
static const lean_object* lp_semantics_Try_worlds___closed__5 = (const lean_object*)&lp_semantics_Try_worlds___closed__5_value;
static const lean_ctor_object lp_semantics_Try_worlds___closed__6_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)&lp_semantics_Try_worlds___closed__1_value),((lean_object*)&lp_semantics_Try_worlds___closed__5_value)}};
static const lean_object* lp_semantics_Try_worlds___closed__6 = (const lean_object*)&lp_semantics_Try_worlds___closed__6_value;
static const lean_ctor_object lp_semantics_Try_worlds___closed__7_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)&lp_semantics_Try_worlds___closed__0_value),((lean_object*)&lp_semantics_Try_worlds___closed__6_value)}};
static const lean_object* lp_semantics_Try_worlds___closed__7 = (const lean_object*)&lp_semantics_Try_worlds___closed__7_value;
static lean_once_cell_t lp_semantics_Try_worlds___closed__8_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_semantics_Try_worlds___closed__8;
LEAN_EXPORT lean_object* lp_semantics_Try_worlds;
static const lean_closure_object lp_semantics_List_eraseDups___at___00Try_step_spec__1___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_closure_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 245}, .m_fun = (void*)l_String_decEq___boxed, .m_arity = 2, .m_num_fixed = 0, .m_objs = {} };
static const lean_object* lp_semantics_List_eraseDups___at___00Try_step_spec__1___closed__0 = (const lean_object*)&lp_semantics_List_eraseDups___at___00Try_step_spec__1___closed__0_value;
LEAN_EXPORT lean_object* lp_semantics_List_eraseDups___at___00Try_step_spec__1(lean_object*);
LEAN_EXPORT uint8_t lp_semantics_List_beq___at___00Try_step_spec__6(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_List_beq___at___00Try_step_spec__6___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_List_filterTR_loop___at___00Try_step_spec__7(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_List_filterTR_loop___at___00Try_step_spec__7___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics___private_Init_Data_List_Impl_0__List_flatMapTR_go___at___00Try_step_spec__0(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_List_forIn_x27_loop___at___00Try_step_spec__2___redArg(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_List_forIn_x27_loop___at___00Try_step_spec__2___redArg___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_semantics_List_all___at___00Try_step_spec__4(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_List_all___at___00Try_step_spec__4___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_List_filterTR_loop___at___00Try_step_spec__3(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_List_filterTR_loop___at___00Try_step_spec__3___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_List_filterTR_loop___at___00Try_step_spec__5(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_List_filterTR_loop___at___00Try_step_spec__5___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_string_object lp_semantics_Try_step___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 2, .m_capacity = 2, .m_length = 1, .m_data = "s"};
static const lean_object* lp_semantics_Try_step___closed__0 = (const lean_object*)&lp_semantics_Try_step___closed__0_value;
static const lean_array_object lp_semantics_Try_step___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 246}, .m_size = 0, .m_capacity = 0, .m_data = {}};
static const lean_object* lp_semantics_Try_step___closed__1 = (const lean_object*)&lp_semantics_Try_step___closed__1_value;
static const lean_string_object lp_semantics_Try_step___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 2, .m_capacity = 2, .m_length = 1, .m_data = "F"};
static const lean_object* lp_semantics_Try_step___closed__2 = (const lean_object*)&lp_semantics_Try_step___closed__2_value;
LEAN_EXPORT lean_object* lp_semantics_Try_step(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_List_forIn_x27_loop___at___00Try_step_spec__2(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_List_forIn_x27_loop___at___00Try_step_spec__2___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_List_foldlM___at___00Try_process_spec__0(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_Try_process(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_List_filterAuxM___at___00Try_some_x3f_spec__0(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_List_filterAuxM___at___00Try_some_x3f_spec__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_Try_some_x3f(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_Try_some_x3f___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_List_mapTR_loop___at___00Try_wildStep_spec__0(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_Try_wildStep(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_List_mapM_loop___at___00Try_wild_spec__0(lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_ctor_object lp_semantics_List_forIn_x27_loop___at___00Try_wild_spec__1___redArg___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 0}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)(((size_t)(0) << 1) | 1))}};
static const lean_object* lp_semantics_List_forIn_x27_loop___at___00Try_wild_spec__1___redArg___closed__0 = (const lean_object*)&lp_semantics_List_forIn_x27_loop___at___00Try_wild_spec__1___redArg___closed__0_value;
LEAN_EXPORT lean_object* lp_semantics_List_forIn_x27_loop___at___00Try_wild_spec__1___redArg(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_List_forIn_x27_loop___at___00Try_wild_spec__1___redArg___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
static lean_once_cell_t lp_semantics_Try_wild___closed__0_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_semantics_Try_wild___closed__0;
LEAN_EXPORT lean_object* lp_semantics_Try_wild(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_List_forIn_x27_loop___at___00Try_wild_spec__1(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_List_forIn_x27_loop___at___00Try_wild_spec__1___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_List_filterTR_loop___at___00Try_histories_spec__0(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_List_filterTR_loop___at___00Try_histories_spec__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_array_object lp_semantics_Try_histories___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 246}, .m_size = 0, .m_capacity = 0, .m_data = {}};
static const lean_object* lp_semantics_Try_histories___closed__0 = (const lean_object*)&lp_semantics_Try_histories___closed__0_value;
LEAN_EXPORT lean_object* lp_semantics___private_Init_Data_List_Impl_0__List_flatMapTR_go___at___00Try_histories_spec__1(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_Try_histories(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_Try_histories___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics___private_Init_Data_List_Impl_0__List_flatMapTR_go___at___00Try_histories_spec__1___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_semantics_instBEqOption_beq___at___00Try_check_spec__1(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_instBEqOption_beq___at___00Try_check_spec__1___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_List_forIn_x27_loop___at___00Try_check_spec__2___redArg(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_List_forIn_x27_loop___at___00Try_check_spec__2___redArg___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_List_forIn_x27_loop___at___00Try_check_spec__3___redArg(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_List_forIn_x27_loop___at___00Try_check_spec__3___redArg___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_List_forIn_x27_loop___at___00Try_check_spec__4___redArg(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_List_forIn_x27_loop___at___00Try_check_spec__4___redArg___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_List_mapTR_loop___at___00Try_check_spec__0(lean_object*, lean_object*, lean_object*);
static const lean_ctor_object lp_semantics_Try_check___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 0}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)(((size_t)(0) << 1) | 1))}};
static const lean_object* lp_semantics_Try_check___closed__0 = (const lean_object*)&lp_semantics_Try_check___closed__0_value;
LEAN_EXPORT lean_object* lp_semantics_Try_check(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_List_forIn_x27_loop___at___00Try_check_spec__2(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_List_forIn_x27_loop___at___00Try_check_spec__2___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_List_forIn_x27_loop___at___00Try_check_spec__3(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_List_forIn_x27_loop___at___00Try_check_spec__3___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_List_forIn_x27_loop___at___00Try_check_spec__4(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_List_forIn_x27_loop___at___00Try_check_spec__4___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_List_mapTR_loop___at___00Try_deriveWrongly_spec__0(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_List_mapTR_loop___at___00Try_deriveWrongly_spec__1(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_Try_deriveWrongly(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_Try_deriveWrongly___boxed(lean_object*, lean_object*);
static const lean_string_object lp_semantics_List_foldl___at___00List_toString___at___00Try_run_spec__2_spec__4___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 3, .m_capacity = 3, .m_length = 2, .m_data = ", "};
static const lean_object* lp_semantics_List_foldl___at___00List_toString___at___00Try_run_spec__2_spec__4___closed__0 = (const lean_object*)&lp_semantics_List_foldl___at___00List_toString___at___00Try_run_spec__2_spec__4___closed__0_value;
LEAN_EXPORT lean_object* lp_semantics_List_foldl___at___00List_toString___at___00Try_run_spec__2_spec__4(lean_object*, lean_object*);
static const lean_string_object lp_semantics_List_toString___at___00Try_run_spec__2___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 3, .m_capacity = 3, .m_length = 2, .m_data = "[]"};
static const lean_object* lp_semantics_List_toString___at___00Try_run_spec__2___closed__0 = (const lean_object*)&lp_semantics_List_toString___at___00Try_run_spec__2___closed__0_value;
static const lean_string_object lp_semantics_List_toString___at___00Try_run_spec__2___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 2, .m_capacity = 2, .m_length = 1, .m_data = "["};
static const lean_object* lp_semantics_List_toString___at___00Try_run_spec__2___closed__1 = (const lean_object*)&lp_semantics_List_toString___at___00Try_run_spec__2___closed__1_value;
static const lean_string_object lp_semantics_List_toString___at___00Try_run_spec__2___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 2, .m_capacity = 2, .m_length = 1, .m_data = "]"};
static const lean_object* lp_semantics_List_toString___at___00Try_run_spec__2___closed__2 = (const lean_object*)&lp_semantics_List_toString___at___00Try_run_spec__2___closed__2_value;
LEAN_EXPORT lean_object* lp_semantics_List_toString___at___00Try_run_spec__2(lean_object*);
LEAN_EXPORT lean_object* lp_semantics_List_foldl___at___00List_foldl___at___00Std_Format_joinSep___at___00List_repr___at___00Try_run_spec__0_spec__0_spec__1_spec__6(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_List_foldl___at___00Std_Format_joinSep___at___00List_repr___at___00Try_run_spec__0_spec__0_spec__1(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_Std_Format_joinSep___at___00List_repr___at___00Try_run_spec__0_spec__0(lean_object*, lean_object*);
static const lean_ctor_object lp_semantics_List_repr___at___00Try_run_spec__0___redArg___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 3}, .m_objs = {((lean_object*)&lp_semantics_List_toString___at___00Try_run_spec__2___closed__0_value)}};
static const lean_object* lp_semantics_List_repr___at___00Try_run_spec__0___redArg___closed__0 = (const lean_object*)&lp_semantics_List_repr___at___00Try_run_spec__0___redArg___closed__0_value;
static const lean_string_object lp_semantics_List_repr___at___00Try_run_spec__0___redArg___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 2, .m_capacity = 2, .m_length = 1, .m_data = ","};
static const lean_object* lp_semantics_List_repr___at___00Try_run_spec__0___redArg___closed__1 = (const lean_object*)&lp_semantics_List_repr___at___00Try_run_spec__0___redArg___closed__1_value;
static const lean_ctor_object lp_semantics_List_repr___at___00Try_run_spec__0___redArg___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 3}, .m_objs = {((lean_object*)&lp_semantics_List_repr___at___00Try_run_spec__0___redArg___closed__1_value)}};
static const lean_object* lp_semantics_List_repr___at___00Try_run_spec__0___redArg___closed__2 = (const lean_object*)&lp_semantics_List_repr___at___00Try_run_spec__0___redArg___closed__2_value;
static const lean_ctor_object lp_semantics_List_repr___at___00Try_run_spec__0___redArg___closed__3_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 5}, .m_objs = {((lean_object*)&lp_semantics_List_repr___at___00Try_run_spec__0___redArg___closed__2_value),((lean_object*)(((size_t)(1) << 1) | 1))}};
static const lean_object* lp_semantics_List_repr___at___00Try_run_spec__0___redArg___closed__3 = (const lean_object*)&lp_semantics_List_repr___at___00Try_run_spec__0___redArg___closed__3_value;
static lean_once_cell_t lp_semantics_List_repr___at___00Try_run_spec__0___redArg___closed__4_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_semantics_List_repr___at___00Try_run_spec__0___redArg___closed__4;
static lean_once_cell_t lp_semantics_List_repr___at___00Try_run_spec__0___redArg___closed__5_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_semantics_List_repr___at___00Try_run_spec__0___redArg___closed__5;
static const lean_ctor_object lp_semantics_List_repr___at___00Try_run_spec__0___redArg___closed__6_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 3}, .m_objs = {((lean_object*)&lp_semantics_List_toString___at___00Try_run_spec__2___closed__1_value)}};
static const lean_object* lp_semantics_List_repr___at___00Try_run_spec__0___redArg___closed__6 = (const lean_object*)&lp_semantics_List_repr___at___00Try_run_spec__0___redArg___closed__6_value;
static const lean_ctor_object lp_semantics_List_repr___at___00Try_run_spec__0___redArg___closed__7_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 3}, .m_objs = {((lean_object*)&lp_semantics_List_toString___at___00Try_run_spec__2___closed__2_value)}};
static const lean_object* lp_semantics_List_repr___at___00Try_run_spec__0___redArg___closed__7 = (const lean_object*)&lp_semantics_List_repr___at___00Try_run_spec__0___redArg___closed__7_value;
LEAN_EXPORT lean_object* lp_semantics_List_repr___at___00Try_run_spec__0___redArg(lean_object*);
LEAN_EXPORT lean_object* lp_semantics_IO_print___at___00IO_println___at___00Try_run_spec__1_spec__2(lean_object*);
LEAN_EXPORT lean_object* lp_semantics_IO_print___at___00IO_println___at___00Try_run_spec__1_spec__2___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_IO_println___at___00Try_run_spec__1(lean_object*);
LEAN_EXPORT lean_object* lp_semantics_IO_println___at___00Try_run_spec__1___boxed(lean_object*, lean_object*);
static const lean_string_object lp_semantics_List_forIn_x27_loop___at___00Try_run_spec__3___redArg___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 6, .m_capacity = 6, .m_length = 5, .m_data = "seed "};
static const lean_object* lp_semantics_List_forIn_x27_loop___at___00Try_run_spec__3___redArg___closed__0 = (const lean_object*)&lp_semantics_List_forIn_x27_loop___at___00Try_run_spec__3___redArg___closed__0_value;
static const lean_string_object lp_semantics_List_forIn_x27_loop___at___00Try_run_spec__3___redArg___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 22, .m_capacity = 22, .m_length = 21, .m_data = " is not well-formed: "};
static const lean_object* lp_semantics_List_forIn_x27_loop___at___00Try_run_spec__3___redArg___closed__1 = (const lean_object*)&lp_semantics_List_forIn_x27_loop___at___00Try_run_spec__3___redArg___closed__1_value;
static const lean_string_object lp_semantics_List_forIn_x27_loop___at___00Try_run_spec__3___redArg___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 3, .m_capacity = 3, .m_length = 2, .m_data = ": "};
static const lean_object* lp_semantics_List_forIn_x27_loop___at___00Try_run_spec__3___redArg___closed__2 = (const lean_object*)&lp_semantics_List_forIn_x27_loop___at___00Try_run_spec__3___redArg___closed__2_value;
static const lean_string_object lp_semantics_List_forIn_x27_loop___at___00Try_run_spec__3___redArg___closed__3_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 14, .m_capacity = 14, .m_length = 13, .m_data = " fails after "};
static const lean_object* lp_semantics_List_forIn_x27_loop___at___00Try_run_spec__3___redArg___closed__3 = (const lean_object*)&lp_semantics_List_forIn_x27_loop___at___00Try_run_spec__3___redArg___closed__3_value;
static const lean_string_object lp_semantics_List_forIn_x27_loop___at___00Try_run_spec__3___redArg___closed__4_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 2, .m_capacity = 2, .m_length = 1, .m_data = "\n"};
static const lean_object* lp_semantics_List_forIn_x27_loop___at___00Try_run_spec__3___redArg___closed__4 = (const lean_object*)&lp_semantics_List_forIn_x27_loop___at___00Try_run_spec__3___redArg___closed__4_value;
static const lean_string_object lp_semantics_List_forIn_x27_loop___at___00Try_run_spec__3___redArg___closed__5_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 7, .m_capacity = 7, .m_length = 6, .m_data = "\ntold "};
static const lean_object* lp_semantics_List_forIn_x27_loop___at___00Try_run_spec__3___redArg___closed__5 = (const lean_object*)&lp_semantics_List_forIn_x27_loop___at___00Try_run_spec__3___redArg___closed__5_value;
static const lean_string_object lp_semantics_List_forIn_x27_loop___at___00Try_run_spec__3___redArg___closed__6_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 7, .m_capacity = 7, .m_length = 6, .m_data = "\ndone "};
static const lean_object* lp_semantics_List_forIn_x27_loop___at___00Try_run_spec__3___redArg___closed__6 = (const lean_object*)&lp_semantics_List_forIn_x27_loop___at___00Try_run_spec__3___redArg___closed__6_value;
LEAN_EXPORT lean_object* lp_semantics_List_forIn_x27_loop___at___00Try_run_spec__3___redArg(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_List_forIn_x27_loop___at___00Try_run_spec__3___redArg___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_ctor_object lp_semantics_Try_run___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 0}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)(((size_t)(0) << 1) | 1))}};
static const lean_object* lp_semantics_Try_run___closed__0 = (const lean_object*)&lp_semantics_Try_run___closed__0_value;
LEAN_EXPORT lean_object* lp_semantics_Try_run(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_Try_run___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_List_repr___at___00Try_run_spec__0(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_List_repr___at___00Try_run_spec__0___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_List_forIn_x27_loop___at___00Try_run_spec__3(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_List_forIn_x27_loop___at___00Try_run_spec__3___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_ctor_object lp_semantics_List_forIn_x27_loop___at___00main_spec__0___redArg___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 0}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)(((size_t)(0) << 1) | 1))}};
static const lean_object* lp_semantics_List_forIn_x27_loop___at___00main_spec__0___redArg___closed__0 = (const lean_object*)&lp_semantics_List_forIn_x27_loop___at___00main_spec__0___redArg___closed__0_value;
static const lean_closure_object lp_semantics_List_forIn_x27_loop___at___00main_spec__0___redArg___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_closure_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 245}, .m_fun = (void*)lp_semantics_PS_derive___boxed, .m_arity = 2, .m_num_fixed = 0, .m_objs = {} };
static const lean_object* lp_semantics_List_forIn_x27_loop___at___00main_spec__0___redArg___closed__1 = (const lean_object*)&lp_semantics_List_forIn_x27_loop___at___00main_spec__0___redArg___closed__1_value;
LEAN_EXPORT lean_object* lp_semantics_List_forIn_x27_loop___at___00main_spec__0___redArg___closed__2___boxed__const__1;
static lean_once_cell_t lp_semantics_List_forIn_x27_loop___at___00main_spec__0___redArg___closed__2_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_semantics_List_forIn_x27_loop___at___00main_spec__0___redArg___closed__2;
static lean_once_cell_t lp_semantics_List_forIn_x27_loop___at___00main_spec__0___redArg___closed__3_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_semantics_List_forIn_x27_loop___at___00main_spec__0___redArg___closed__3;
static const lean_string_object lp_semantics_List_forIn_x27_loop___at___00main_spec__0___redArg___closed__4_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 2, .m_capacity = 2, .m_length = 1, .m_data = " "};
static const lean_object* lp_semantics_List_forIn_x27_loop___at___00main_spec__0___redArg___closed__4 = (const lean_object*)&lp_semantics_List_forIn_x27_loop___at___00main_spec__0___redArg___closed__4_value;
static const lean_string_object lp_semantics_List_forIn_x27_loop___at___00main_spec__0___redArg___closed__5_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 13, .m_capacity = 13, .m_length = 12, .m_data = " processes, "};
static const lean_object* lp_semantics_List_forIn_x27_loop___at___00main_spec__0___redArg___closed__5 = (const lean_object*)&lp_semantics_List_forIn_x27_loop___at___00main_spec__0___redArg___closed__5_value;
static const lean_string_object lp_semantics_List_forIn_x27_loop___at___00main_spec__0___redArg___closed__6_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 50, .m_capacity = 50, .m_length = 49, .m_data = " failures: the reader is always told what is done"};
static const lean_object* lp_semantics_List_forIn_x27_loop___at___00main_spec__0___redArg___closed__6 = (const lean_object*)&lp_semantics_List_forIn_x27_loop___at___00main_spec__0___redArg___closed__6_value;
LEAN_EXPORT lean_object* lp_semantics_List_forIn_x27_loop___at___00main_spec__0___redArg(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_List_forIn_x27_loop___at___00main_spec__0___redArg___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_string_object lp_semantics_main___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 7, .m_capacity = 7, .m_length = 6, .m_data = "likely"};
static const lean_object* lp_semantics_main___closed__0 = (const lean_object*)&lp_semantics_main___closed__0_value;
static const lean_closure_object lp_semantics_main___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_closure_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 245}, .m_fun = (void*)lp_semantics_Try_process, .m_arity = 2, .m_num_fixed = 0, .m_objs = {} };
static const lean_object* lp_semantics_main___closed__1 = (const lean_object*)&lp_semantics_main___closed__1_value;
static const lean_ctor_object lp_semantics_main___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 0}, .m_objs = {((lean_object*)&lp_semantics_main___closed__0_value),((lean_object*)&lp_semantics_main___closed__1_value)}};
static const lean_object* lp_semantics_main___closed__2 = (const lean_object*)&lp_semantics_main___closed__2_value;
static const lean_string_object lp_semantics_main___closed__3_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 5, .m_capacity = 5, .m_length = 4, .m_data = "wild"};
static const lean_object* lp_semantics_main___closed__3 = (const lean_object*)&lp_semantics_main___closed__3_value;
static const lean_closure_object lp_semantics_main___closed__4_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_closure_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 245}, .m_fun = (void*)lp_semantics_Try_wild, .m_arity = 2, .m_num_fixed = 0, .m_objs = {} };
static const lean_object* lp_semantics_main___closed__4 = (const lean_object*)&lp_semantics_main___closed__4_value;
static const lean_ctor_object lp_semantics_main___closed__5_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 0}, .m_objs = {((lean_object*)&lp_semantics_main___closed__3_value),((lean_object*)&lp_semantics_main___closed__4_value)}};
static const lean_object* lp_semantics_main___closed__5 = (const lean_object*)&lp_semantics_main___closed__5_value;
static const lean_ctor_object lp_semantics_main___closed__6_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)&lp_semantics_main___closed__5_value),((lean_object*)(((size_t)(0) << 1) | 1))}};
static const lean_object* lp_semantics_main___closed__6 = (const lean_object*)&lp_semantics_main___closed__6_value;
static const lean_ctor_object lp_semantics_main___closed__7_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)&lp_semantics_main___closed__2_value),((lean_object*)&lp_semantics_main___closed__6_value)}};
static const lean_object* lp_semantics_main___closed__7 = (const lean_object*)&lp_semantics_main___closed__7_value;
static const lean_closure_object lp_semantics_main___closed__8_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_closure_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 245}, .m_fun = (void*)lp_semantics_Try_deriveWrongly___boxed, .m_arity = 2, .m_num_fixed = 0, .m_objs = {} };
static const lean_object* lp_semantics_main___closed__8 = (const lean_object*)&lp_semantics_main___closed__8_value;
static const lean_string_object lp_semantics_main___closed__9_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 53, .m_capacity = 53, .m_length = 52, .m_data = "(above: a wrong derivation, found out as it must be)"};
static const lean_object* lp_semantics_main___closed__9 = (const lean_object*)&lp_semantics_main___closed__9_value;
static const lean_string_object lp_semantics_main___closed__10_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 37, .m_capacity = 37, .m_length = 36, .m_data = "a wrong derivation was not found out"};
static const lean_object* lp_semantics_main___closed__10 = (const lean_object*)&lp_semantics_main___closed__10_value;
LEAN_EXPORT lean_object* lp_semantics_main___boxed__const__1;
LEAN_EXPORT lean_object* _lean_main(lean_object*);
LEAN_EXPORT lean_object* lp_semantics_main___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_List_forIn_x27_loop___at___00main_spec__0(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_List_forIn_x27_loop___at___00main_spec__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_Try_below(lean_object* v_n_1_, lean_object* v_a_2_){
_start:
{
lean_object* v___x_3_; lean_object* v_fst_4_; lean_object* v_snd_5_; lean_object* v___x_7_; uint8_t v_isShared_8_; uint8_t v_isSharedCheck_15_; 
v___x_3_ = l_stdNext(v_a_2_);
v_fst_4_ = lean_ctor_get(v___x_3_, 0);
v_snd_5_ = lean_ctor_get(v___x_3_, 1);
v_isSharedCheck_15_ = !lean_is_exclusive(v___x_3_);
if (v_isSharedCheck_15_ == 0)
{
v___x_7_ = v___x_3_;
v_isShared_8_ = v_isSharedCheck_15_;
goto v_resetjp_6_;
}
else
{
lean_inc(v_snd_5_);
lean_inc(v_fst_4_);
lean_dec(v___x_3_);
v___x_7_ = lean_box(0);
v_isShared_8_ = v_isSharedCheck_15_;
goto v_resetjp_6_;
}
v_resetjp_6_:
{
lean_object* v___x_9_; lean_object* v___x_10_; lean_object* v___x_11_; lean_object* v___x_13_; 
v___x_9_ = lean_unsigned_to_nat(7u);
v___x_10_ = lean_nat_div(v_fst_4_, v___x_9_);
lean_dec(v_fst_4_);
v___x_11_ = lean_nat_mod(v___x_10_, v_n_1_);
lean_dec(v___x_10_);
if (v_isShared_8_ == 0)
{
lean_ctor_set(v___x_7_, 0, v___x_11_);
v___x_13_ = v___x_7_;
goto v_reusejp_12_;
}
else
{
lean_object* v_reuseFailAlloc_14_; 
v_reuseFailAlloc_14_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_14_, 0, v___x_11_);
lean_ctor_set(v_reuseFailAlloc_14_, 1, v_snd_5_);
v___x_13_ = v_reuseFailAlloc_14_;
goto v_reusejp_12_;
}
v_reusejp_12_:
{
return v___x_13_;
}
}
}
}
LEAN_EXPORT lean_object* lp_semantics_Try_below___boxed(lean_object* v_n_16_, lean_object* v_a_17_){
_start:
{
lean_object* v_res_18_; 
v_res_18_ = lp_semantics_Try_below(v_n_16_, v_a_17_);
lean_dec(v_n_16_);
return v_res_18_;
}
}
LEAN_EXPORT lean_object* lp_semantics_Try_oneIn(lean_object* v_n_19_, lean_object* v_a_20_){
_start:
{
lean_object* v___x_21_; lean_object* v_fst_22_; lean_object* v_snd_23_; lean_object* v___x_25_; uint8_t v_isShared_26_; uint8_t v_isSharedCheck_33_; 
v___x_21_ = lp_semantics_Try_below(v_n_19_, v_a_20_);
v_fst_22_ = lean_ctor_get(v___x_21_, 0);
v_snd_23_ = lean_ctor_get(v___x_21_, 1);
v_isSharedCheck_33_ = !lean_is_exclusive(v___x_21_);
if (v_isSharedCheck_33_ == 0)
{
v___x_25_ = v___x_21_;
v_isShared_26_ = v_isSharedCheck_33_;
goto v_resetjp_24_;
}
else
{
lean_inc(v_snd_23_);
lean_inc(v_fst_22_);
lean_dec(v___x_21_);
v___x_25_ = lean_box(0);
v_isShared_26_ = v_isSharedCheck_33_;
goto v_resetjp_24_;
}
v_resetjp_24_:
{
lean_object* v___x_27_; uint8_t v___x_28_; lean_object* v___x_29_; lean_object* v___x_31_; 
v___x_27_ = lean_unsigned_to_nat(0u);
v___x_28_ = lean_nat_dec_eq(v_fst_22_, v___x_27_);
lean_dec(v_fst_22_);
v___x_29_ = lean_box(v___x_28_);
if (v_isShared_26_ == 0)
{
lean_ctor_set(v___x_25_, 0, v___x_29_);
v___x_31_ = v___x_25_;
goto v_reusejp_30_;
}
else
{
lean_object* v_reuseFailAlloc_32_; 
v_reuseFailAlloc_32_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_32_, 0, v___x_29_);
lean_ctor_set(v_reuseFailAlloc_32_, 1, v_snd_23_);
v___x_31_ = v_reuseFailAlloc_32_;
goto v_reusejp_30_;
}
v_reusejp_30_:
{
return v___x_31_;
}
}
}
}
LEAN_EXPORT lean_object* lp_semantics_Try_oneIn___boxed(lean_object* v_n_34_, lean_object* v_a_35_){
_start:
{
lean_object* v_res_36_; 
v_res_36_ = lp_semantics_Try_oneIn(v_n_34_, v_a_35_);
lean_dec(v_n_34_);
return v_res_36_;
}
}
LEAN_EXPORT lean_object* lp_semantics_List_mapTR_loop___at___00Try_worlds_spec__0___lam__0(lean_object* v_head_60_, lean_object* v___y_61_){
_start:
{
lean_object* v_fst_62_; lean_object* v_snd_63_; lean_object* v___x_64_; uint8_t v___x_65_; 
v_fst_62_ = lean_ctor_get(v_head_60_, 0);
v_snd_63_ = lean_ctor_get(v_head_60_, 1);
v___x_64_ = ((lean_object*)(lp_semantics_Try_cases___closed__0));
v___x_65_ = lean_string_dec_eq(v___y_61_, v___x_64_);
if (v___x_65_ == 0)
{
lean_inc(v_snd_63_);
return v_snd_63_;
}
else
{
lean_inc(v_fst_62_);
return v_fst_62_;
}
}
}
LEAN_EXPORT lean_object* lp_semantics_List_mapTR_loop___at___00Try_worlds_spec__0___lam__0___boxed(lean_object* v_head_66_, lean_object* v___y_67_){
_start:
{
lean_object* v_res_68_; 
v_res_68_ = lp_semantics_List_mapTR_loop___at___00Try_worlds_spec__0___lam__0(v_head_66_, v___y_67_);
lean_dec_ref(v___y_67_);
lean_dec_ref(v_head_66_);
return v_res_68_;
}
}
LEAN_EXPORT lean_object* lp_semantics_List_mapTR_loop___at___00Try_worlds_spec__0(lean_object* v_a_69_, lean_object* v_a_70_){
_start:
{
if (lean_obj_tag(v_a_69_) == 0)
{
lean_object* v___x_71_; 
v___x_71_ = l_List_reverse___redArg(v_a_70_);
return v___x_71_;
}
else
{
lean_object* v_head_72_; lean_object* v_tail_73_; lean_object* v___x_75_; uint8_t v_isShared_76_; uint8_t v_isSharedCheck_82_; 
v_head_72_ = lean_ctor_get(v_a_69_, 0);
v_tail_73_ = lean_ctor_get(v_a_69_, 1);
v_isSharedCheck_82_ = !lean_is_exclusive(v_a_69_);
if (v_isSharedCheck_82_ == 0)
{
v___x_75_ = v_a_69_;
v_isShared_76_ = v_isSharedCheck_82_;
goto v_resetjp_74_;
}
else
{
lean_inc(v_tail_73_);
lean_inc(v_head_72_);
lean_dec(v_a_69_);
v___x_75_ = lean_box(0);
v_isShared_76_ = v_isSharedCheck_82_;
goto v_resetjp_74_;
}
v_resetjp_74_:
{
lean_object* v___f_77_; lean_object* v___x_79_; 
v___f_77_ = lean_alloc_closure((void*)(lp_semantics_List_mapTR_loop___at___00Try_worlds_spec__0___lam__0___boxed), 2, 1);
lean_closure_set(v___f_77_, 0, v_head_72_);
if (v_isShared_76_ == 0)
{
lean_ctor_set(v___x_75_, 1, v_a_70_);
lean_ctor_set(v___x_75_, 0, v___f_77_);
v___x_79_ = v___x_75_;
goto v_reusejp_78_;
}
else
{
lean_object* v_reuseFailAlloc_81_; 
v_reuseFailAlloc_81_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v_reuseFailAlloc_81_, 0, v___f_77_);
lean_ctor_set(v_reuseFailAlloc_81_, 1, v_a_70_);
v___x_79_ = v_reuseFailAlloc_81_;
goto v_reusejp_78_;
}
v_reusejp_78_:
{
v_a_69_ = v_tail_73_;
v_a_70_ = v___x_79_;
goto _start;
}
}
}
}
}
static lean_object* _init_lp_semantics_Try_worlds___closed__8(void){
_start:
{
lean_object* v___x_105_; lean_object* v___x_106_; lean_object* v___x_107_; 
v___x_105_ = lean_box(0);
v___x_106_ = ((lean_object*)(lp_semantics_Try_worlds___closed__7));
v___x_107_ = lp_semantics_List_mapTR_loop___at___00Try_worlds_spec__0(v___x_106_, v___x_105_);
return v___x_107_;
}
}
static lean_object* _init_lp_semantics_Try_worlds(void){
_start:
{
lean_object* v___x_108_; 
v___x_108_ = lean_obj_once(&lp_semantics_Try_worlds___closed__8, &lp_semantics_Try_worlds___closed__8_once, _init_lp_semantics_Try_worlds___closed__8);
return v___x_108_;
}
}
LEAN_EXPORT lean_object* lp_semantics_List_eraseDups___at___00Try_step_spec__1(lean_object* v_as_110_){
_start:
{
lean_object* v___f_111_; lean_object* v___x_112_; 
v___f_111_ = ((lean_object*)(lp_semantics_List_eraseDups___at___00Try_step_spec__1___closed__0));
v___x_112_ = l_List_eraseDupsBy___redArg(v___f_111_, v_as_110_);
return v___x_112_;
}
}
LEAN_EXPORT uint8_t lp_semantics_List_beq___at___00Try_step_spec__6(lean_object* v_x_113_, lean_object* v_x_114_){
_start:
{
if (lean_obj_tag(v_x_113_) == 0)
{
if (lean_obj_tag(v_x_114_) == 0)
{
uint8_t v___x_115_; 
v___x_115_ = 1;
return v___x_115_;
}
else
{
uint8_t v___x_116_; 
v___x_116_ = 0;
return v___x_116_;
}
}
else
{
if (lean_obj_tag(v_x_114_) == 0)
{
uint8_t v___x_117_; 
v___x_117_ = 0;
return v___x_117_;
}
else
{
lean_object* v_head_118_; lean_object* v_tail_119_; lean_object* v_head_120_; lean_object* v_tail_121_; uint8_t v___x_122_; 
v_head_118_ = lean_ctor_get(v_x_113_, 0);
v_tail_119_ = lean_ctor_get(v_x_113_, 1);
v_head_120_ = lean_ctor_get(v_x_114_, 0);
v_tail_121_ = lean_ctor_get(v_x_114_, 1);
v___x_122_ = lean_string_dec_eq(v_head_118_, v_head_120_);
if (v___x_122_ == 0)
{
return v___x_122_;
}
else
{
v_x_113_ = v_tail_119_;
v_x_114_ = v_tail_121_;
goto _start;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_semantics_List_beq___at___00Try_step_spec__6___boxed(lean_object* v_x_124_, lean_object* v_x_125_){
_start:
{
uint8_t v_res_126_; lean_object* v_r_127_; 
v_res_126_ = lp_semantics_List_beq___at___00Try_step_spec__6(v_x_124_, v_x_125_);
lean_dec(v_x_125_);
lean_dec(v_x_124_);
v_r_127_ = lean_box(v_res_126_);
return v_r_127_;
}
}
LEAN_EXPORT lean_object* lp_semantics_List_filterTR_loop___at___00Try_step_spec__7(lean_object* v_val_128_, lean_object* v_a_129_, lean_object* v_a_130_){
_start:
{
if (lean_obj_tag(v_a_129_) == 0)
{
lean_object* v___x_131_; 
v___x_131_ = l_List_reverse___redArg(v_a_130_);
return v___x_131_;
}
else
{
lean_object* v_head_132_; lean_object* v_tail_133_; lean_object* v___x_135_; uint8_t v_isShared_136_; uint8_t v_isSharedCheck_145_; 
v_head_132_ = lean_ctor_get(v_a_129_, 0);
v_tail_133_ = lean_ctor_get(v_a_129_, 1);
v_isSharedCheck_145_ = !lean_is_exclusive(v_a_129_);
if (v_isSharedCheck_145_ == 0)
{
v___x_135_ = v_a_129_;
v_isShared_136_ = v_isSharedCheck_145_;
goto v_resetjp_134_;
}
else
{
lean_inc(v_tail_133_);
lean_inc(v_head_132_);
lean_dec(v_a_129_);
v___x_135_ = lean_box(0);
v_isShared_136_ = v_isSharedCheck_145_;
goto v_resetjp_134_;
}
v_resetjp_134_:
{
lean_object* v_gives_137_; lean_object* v_gives_138_; uint8_t v___x_139_; 
v_gives_137_ = lean_ctor_get(v_head_132_, 2);
v_gives_138_ = lean_ctor_get(v_val_128_, 2);
v___x_139_ = lp_semantics_List_beq___at___00Try_step_spec__6(v_gives_137_, v_gives_138_);
if (v___x_139_ == 0)
{
lean_del_object(v___x_135_);
lean_dec(v_head_132_);
v_a_129_ = v_tail_133_;
goto _start;
}
else
{
lean_object* v___x_142_; 
if (v_isShared_136_ == 0)
{
lean_ctor_set(v___x_135_, 1, v_a_130_);
v___x_142_ = v___x_135_;
goto v_reusejp_141_;
}
else
{
lean_object* v_reuseFailAlloc_144_; 
v_reuseFailAlloc_144_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v_reuseFailAlloc_144_, 0, v_head_132_);
lean_ctor_set(v_reuseFailAlloc_144_, 1, v_a_130_);
v___x_142_ = v_reuseFailAlloc_144_;
goto v_reusejp_141_;
}
v_reusejp_141_:
{
v_a_129_ = v_tail_133_;
v_a_130_ = v___x_142_;
goto _start;
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_semantics_List_filterTR_loop___at___00Try_step_spec__7___boxed(lean_object* v_val_146_, lean_object* v_a_147_, lean_object* v_a_148_){
_start:
{
lean_object* v_res_149_; 
v_res_149_ = lp_semantics_List_filterTR_loop___at___00Try_step_spec__7(v_val_146_, v_a_147_, v_a_148_);
lean_dec_ref(v_val_146_);
return v_res_149_;
}
}
LEAN_EXPORT lean_object* lp_semantics___private_Init_Data_List_Impl_0__List_flatMapTR_go___at___00Try_step_spec__0(lean_object* v_a_150_, lean_object* v_a_151_){
_start:
{
if (lean_obj_tag(v_a_150_) == 0)
{
lean_object* v___x_152_; 
v___x_152_ = lean_array_to_list(v_a_151_);
return v___x_152_;
}
else
{
lean_object* v_head_153_; lean_object* v_tail_154_; lean_object* v_gives_155_; lean_object* v___x_156_; 
v_head_153_ = lean_ctor_get(v_a_150_, 0);
lean_inc(v_head_153_);
v_tail_154_ = lean_ctor_get(v_a_150_, 1);
lean_inc(v_tail_154_);
lean_dec_ref_known(v_a_150_, 2);
v_gives_155_ = lean_ctor_get(v_head_153_, 2);
lean_inc(v_gives_155_);
lean_dec(v_head_153_);
v___x_156_ = l_List_foldl___at___00Array_appendList_spec__0___redArg(v_a_151_, v_gives_155_);
v_a_150_ = v_tail_154_;
v_a_151_ = v___x_156_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_semantics_List_forIn_x27_loop___at___00Try_step_spec__2___redArg(lean_object* v___y_158_, lean_object* v_fst_159_, lean_object* v_as_x27_160_, lean_object* v_b_161_, lean_object* v___y_162_){
_start:
{
if (lean_obj_tag(v_as_x27_160_) == 0)
{
lean_object* v___x_163_; 
v___x_163_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_163_, 0, v_b_161_);
lean_ctor_set(v___x_163_, 1, v___y_162_);
return v___x_163_;
}
else
{
lean_object* v_head_164_; lean_object* v_tail_165_; lean_object* v___x_166_; lean_object* v___x_167_; lean_object* v_fst_168_; lean_object* v_snd_169_; lean_object* v___x_171_; uint8_t v_isShared_172_; uint8_t v_isSharedCheck_183_; 
v_head_164_ = lean_ctor_get(v_as_x27_160_, 0);
v_tail_165_ = lean_ctor_get(v_as_x27_160_, 1);
v___x_166_ = lean_unsigned_to_nat(4u);
v___x_167_ = lp_semantics_Try_below(v___x_166_, v___y_162_);
v_fst_168_ = lean_ctor_get(v___x_167_, 0);
v_snd_169_ = lean_ctor_get(v___x_167_, 1);
v_isSharedCheck_183_ = !lean_is_exclusive(v___x_167_);
if (v_isSharedCheck_183_ == 0)
{
v___x_171_ = v___x_167_;
v_isShared_172_ = v_isSharedCheck_183_;
goto v_resetjp_170_;
}
else
{
lean_inc(v_snd_169_);
lean_inc(v_fst_168_);
lean_dec(v___x_167_);
v___x_171_ = lean_box(0);
v_isShared_172_ = v_isSharedCheck_183_;
goto v_resetjp_170_;
}
v_resetjp_170_:
{
uint8_t v___x_173_; 
v___x_173_ = lp_semantics_List_elem___at___00PS_meet_spec__0(v_head_164_, v___y_158_);
if (v___x_173_ == 0)
{
uint8_t v___x_174_; 
v___x_174_ = lean_nat_dec_lt(v_fst_168_, v_fst_159_);
lean_dec(v_fst_168_);
if (v___x_174_ == 0)
{
lean_del_object(v___x_171_);
v_as_x27_160_ = v_tail_165_;
v___y_162_ = v_snd_169_;
goto _start;
}
else
{
lean_object* v___x_176_; lean_object* v___x_178_; 
v___x_176_ = lean_box(0);
lean_inc(v_head_164_);
if (v_isShared_172_ == 0)
{
lean_ctor_set_tag(v___x_171_, 1);
lean_ctor_set(v___x_171_, 1, v___x_176_);
lean_ctor_set(v___x_171_, 0, v_head_164_);
v___x_178_ = v___x_171_;
goto v_reusejp_177_;
}
else
{
lean_object* v_reuseFailAlloc_181_; 
v_reuseFailAlloc_181_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v_reuseFailAlloc_181_, 0, v_head_164_);
lean_ctor_set(v_reuseFailAlloc_181_, 1, v___x_176_);
v___x_178_ = v_reuseFailAlloc_181_;
goto v_reusejp_177_;
}
v_reusejp_177_:
{
lean_object* v___x_179_; 
v___x_179_ = l_List_appendTR___redArg(v_b_161_, v___x_178_);
v_as_x27_160_ = v_tail_165_;
v_b_161_ = v___x_179_;
v___y_162_ = v_snd_169_;
goto _start;
}
}
}
else
{
lean_del_object(v___x_171_);
lean_dec(v_fst_168_);
v_as_x27_160_ = v_tail_165_;
v___y_162_ = v_snd_169_;
goto _start;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_semantics_List_forIn_x27_loop___at___00Try_step_spec__2___redArg___boxed(lean_object* v___y_184_, lean_object* v_fst_185_, lean_object* v_as_x27_186_, lean_object* v_b_187_, lean_object* v___y_188_){
_start:
{
lean_object* v_res_189_; 
v_res_189_ = lp_semantics_List_forIn_x27_loop___at___00Try_step_spec__2___redArg(v___y_184_, v_fst_185_, v_as_x27_186_, v_b_187_, v___y_188_);
lean_dec(v_as_x27_186_);
lean_dec(v_fst_185_);
lean_dec(v___y_184_);
return v_res_189_;
}
}
LEAN_EXPORT uint8_t lp_semantics_List_all___at___00Try_step_spec__4(lean_object* v___x_190_, lean_object* v_x_191_){
_start:
{
if (lean_obj_tag(v_x_191_) == 0)
{
uint8_t v___x_192_; 
v___x_192_ = 1;
return v___x_192_;
}
else
{
lean_object* v_head_193_; lean_object* v_tail_194_; uint8_t v___x_195_; 
v_head_193_ = lean_ctor_get(v_x_191_, 0);
v_tail_194_ = lean_ctor_get(v_x_191_, 1);
v___x_195_ = lp_semantics_PS_Step_excludes(v___x_190_, v_head_193_);
if (v___x_195_ == 0)
{
return v___x_195_;
}
else
{
v_x_191_ = v_tail_194_;
goto _start;
}
}
}
}
LEAN_EXPORT lean_object* lp_semantics_List_all___at___00Try_step_spec__4___boxed(lean_object* v___x_197_, lean_object* v_x_198_){
_start:
{
uint8_t v_res_199_; lean_object* v_r_200_; 
v_res_199_ = lp_semantics_List_all___at___00Try_step_spec__4(v___x_197_, v_x_198_);
lean_dec(v_x_198_);
lean_dec_ref(v___x_197_);
v_r_200_ = lean_box(v_res_199_);
return v_r_200_;
}
}
LEAN_EXPORT lean_object* lp_semantics_List_filterTR_loop___at___00Try_step_spec__3(lean_object* v_x_201_, lean_object* v_a_202_, lean_object* v_a_203_){
_start:
{
if (lean_obj_tag(v_a_202_) == 0)
{
lean_object* v___x_204_; 
v___x_204_ = l_List_reverse___redArg(v_a_203_);
return v___x_204_;
}
else
{
lean_object* v_head_205_; lean_object* v_tail_206_; lean_object* v___x_208_; uint8_t v_isShared_209_; uint8_t v_isSharedCheck_217_; 
v_head_205_ = lean_ctor_get(v_a_202_, 0);
v_tail_206_ = lean_ctor_get(v_a_202_, 1);
v_isSharedCheck_217_ = !lean_is_exclusive(v_a_202_);
if (v_isSharedCheck_217_ == 0)
{
v___x_208_ = v_a_202_;
v_isShared_209_ = v_isSharedCheck_217_;
goto v_resetjp_207_;
}
else
{
lean_inc(v_tail_206_);
lean_inc(v_head_205_);
lean_dec(v_a_202_);
v___x_208_ = lean_box(0);
v_isShared_209_ = v_isSharedCheck_217_;
goto v_resetjp_207_;
}
v_resetjp_207_:
{
lean_object* v_replaces_210_; uint8_t v___x_211_; 
v_replaces_210_ = lean_ctor_get(v_head_205_, 3);
v___x_211_ = lp_semantics_List_elem___at___00PS_meet_spec__0(v_x_201_, v_replaces_210_);
if (v___x_211_ == 0)
{
lean_del_object(v___x_208_);
lean_dec(v_head_205_);
v_a_202_ = v_tail_206_;
goto _start;
}
else
{
lean_object* v___x_214_; 
if (v_isShared_209_ == 0)
{
lean_ctor_set(v___x_208_, 1, v_a_203_);
v___x_214_ = v___x_208_;
goto v_reusejp_213_;
}
else
{
lean_object* v_reuseFailAlloc_216_; 
v_reuseFailAlloc_216_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v_reuseFailAlloc_216_, 0, v_head_205_);
lean_ctor_set(v_reuseFailAlloc_216_, 1, v_a_203_);
v___x_214_ = v_reuseFailAlloc_216_;
goto v_reusejp_213_;
}
v_reusejp_213_:
{
v_a_202_ = v_tail_206_;
v_a_203_ = v___x_214_;
goto _start;
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_semantics_List_filterTR_loop___at___00Try_step_spec__3___boxed(lean_object* v_x_218_, lean_object* v_a_219_, lean_object* v_a_220_){
_start:
{
lean_object* v_res_221_; 
v_res_221_ = lp_semantics_List_filterTR_loop___at___00Try_step_spec__3(v_x_218_, v_a_219_, v_a_220_);
lean_dec_ref(v_x_218_);
return v_res_221_;
}
}
LEAN_EXPORT lean_object* lp_semantics_List_filterTR_loop___at___00Try_step_spec__5(lean_object* v_earlier_222_, lean_object* v___x_223_, lean_object* v_a_224_, lean_object* v_a_225_){
_start:
{
if (lean_obj_tag(v_a_224_) == 0)
{
lean_object* v___x_226_; 
lean_dec(v_earlier_222_);
v___x_226_ = l_List_reverse___redArg(v_a_225_);
return v___x_226_;
}
else
{
lean_object* v_head_227_; lean_object* v_tail_228_; lean_object* v___x_230_; uint8_t v_isShared_231_; uint8_t v_isSharedCheck_240_; 
v_head_227_ = lean_ctor_get(v_a_224_, 0);
v_tail_228_ = lean_ctor_get(v_a_224_, 1);
v_isSharedCheck_240_ = !lean_is_exclusive(v_a_224_);
if (v_isSharedCheck_240_ == 0)
{
v___x_230_ = v_a_224_;
v_isShared_231_ = v_isSharedCheck_240_;
goto v_resetjp_229_;
}
else
{
lean_inc(v_tail_228_);
lean_inc(v_head_227_);
lean_dec(v_a_224_);
v___x_230_ = lean_box(0);
v_isShared_231_ = v_isSharedCheck_240_;
goto v_resetjp_229_;
}
v_resetjp_229_:
{
lean_object* v___x_232_; lean_object* v___x_233_; uint8_t v___x_234_; 
v___x_232_ = lean_box(0);
lean_inc(v_earlier_222_);
v___x_233_ = lp_semantics_List_filterTR_loop___at___00Try_step_spec__3(v_head_227_, v_earlier_222_, v___x_232_);
v___x_234_ = lp_semantics_List_all___at___00Try_step_spec__4(v___x_223_, v___x_233_);
lean_dec(v___x_233_);
if (v___x_234_ == 0)
{
lean_del_object(v___x_230_);
lean_dec(v_head_227_);
v_a_224_ = v_tail_228_;
goto _start;
}
else
{
lean_object* v___x_237_; 
if (v_isShared_231_ == 0)
{
lean_ctor_set(v___x_230_, 1, v_a_225_);
v___x_237_ = v___x_230_;
goto v_reusejp_236_;
}
else
{
lean_object* v_reuseFailAlloc_239_; 
v_reuseFailAlloc_239_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v_reuseFailAlloc_239_, 0, v_head_227_);
lean_ctor_set(v_reuseFailAlloc_239_, 1, v_a_225_);
v___x_237_ = v_reuseFailAlloc_239_;
goto v_reusejp_236_;
}
v_reusejp_236_:
{
v_a_224_ = v_tail_228_;
v_a_225_ = v___x_237_;
goto _start;
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_semantics_List_filterTR_loop___at___00Try_step_spec__5___boxed(lean_object* v_earlier_241_, lean_object* v___x_242_, lean_object* v_a_243_, lean_object* v_a_244_){
_start:
{
lean_object* v_res_245_; 
v_res_245_ = lp_semantics_List_filterTR_loop___at___00Try_step_spec__5(v_earlier_241_, v___x_242_, v_a_243_, v_a_244_);
lean_dec_ref(v___x_242_);
return v_res_245_;
}
}
LEAN_EXPORT lean_object* lp_semantics_Try_step(lean_object* v_i_250_, lean_object* v_earlier_251_, lean_object* v_a_252_){
_start:
{
lean_object* v___y_254_; lean_object* v___y_255_; lean_object* v___y_256_; lean_object* v___y_257_; lean_object* v___y_258_; lean_object* v___y_259_; lean_object* v___y_260_; lean_object* v___y_265_; lean_object* v___y_266_; lean_object* v___y_267_; lean_object* v___y_268_; lean_object* v___y_269_; lean_object* v___y_270_; lean_object* v___y_271_; lean_object* v___y_272_; lean_object* v___y_273_; lean_object* v___y_274_; lean_object* v___y_275_; lean_object* v___y_305_; lean_object* v___y_306_; lean_object* v___y_307_; lean_object* v___y_308_; lean_object* v___y_309_; lean_object* v___y_310_; lean_object* v_condition_311_; lean_object* v___y_312_; lean_object* v___y_327_; lean_object* v___y_328_; lean_object* v___y_329_; lean_object* v___y_330_; lean_object* v___y_331_; lean_object* v___y_332_; lean_object* v___y_333_; lean_object* v___y_334_; lean_object* v___y_346_; lean_object* v___y_347_; lean_object* v___y_348_; lean_object* v___y_349_; lean_object* v___y_350_; lean_object* v___y_351_; lean_object* v___y_352_; lean_object* v___y_353_; lean_object* v___y_354_; lean_object* v___y_358_; lean_object* v___y_359_; lean_object* v___y_360_; lean_object* v___y_361_; lean_object* v___y_388_; lean_object* v___y_389_; lean_object* v___y_390_; lean_object* v___y_397_; lean_object* v___x_410_; 
v___x_410_ = l_List_getLast_x3f___redArg(v_earlier_251_);
if (lean_obj_tag(v___x_410_) == 0)
{
v___y_397_ = v___x_410_;
goto v___jp_396_;
}
else
{
lean_object* v_val_411_; lean_object* v_condition_412_; 
v_val_411_ = lean_ctor_get(v___x_410_, 0);
v_condition_412_ = lean_ctor_get(v_val_411_, 5);
if (lean_obj_tag(v_condition_412_) == 0)
{
lean_dec_ref_known(v___x_410_, 1);
goto v___jp_408_;
}
else
{
lean_object* v_val_413_; lean_object* v_fact_414_; lean_object* v___x_415_; uint8_t v___x_416_; 
v_val_413_ = lean_ctor_get(v_condition_412_, 0);
v_fact_414_ = lean_ctor_get(v_val_413_, 0);
v___x_415_ = ((lean_object*)(lp_semantics_Try_cases___closed__0));
v___x_416_ = lean_string_dec_eq(v_fact_414_, v___x_415_);
if (v___x_416_ == 0)
{
lean_dec_ref_known(v___x_410_, 1);
goto v___jp_408_;
}
else
{
lean_object* v___x_417_; lean_object* v___x_418_; lean_object* v___x_419_; lean_object* v___x_420_; uint8_t v___x_421_; 
v___x_417_ = lean_box(0);
lean_inc(v_earlier_251_);
v___x_418_ = lp_semantics_List_filterTR_loop___at___00Try_step_spec__7(v_val_411_, v_earlier_251_, v___x_417_);
v___x_419_ = l_List_lengthTR___redArg(v___x_418_);
lean_dec(v___x_418_);
v___x_420_ = lean_unsigned_to_nat(1u);
v___x_421_ = lean_nat_dec_eq(v___x_419_, v___x_420_);
lean_dec(v___x_419_);
if (v___x_421_ == 0)
{
lean_dec_ref_known(v___x_410_, 1);
goto v___jp_408_;
}
else
{
v___y_397_ = v___x_410_;
goto v___jp_396_;
}
}
}
}
v___jp_253_:
{
lean_object* v___x_261_; lean_object* v___x_262_; lean_object* v___x_263_; 
v___x_261_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_261_, 0, v___y_260_);
v___x_262_ = lean_alloc_ctor(0, 6, 0);
lean_ctor_set(v___x_262_, 0, v___y_258_);
lean_ctor_set(v___x_262_, 1, v___y_255_);
lean_ctor_set(v___x_262_, 2, v___y_257_);
lean_ctor_set(v___x_262_, 3, v___y_256_);
lean_ctor_set(v___x_262_, 4, v___x_261_);
lean_ctor_set(v___x_262_, 5, v___y_254_);
v___x_263_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_263_, 0, v___x_262_);
lean_ctor_set(v___x_263_, 1, v___y_259_);
return v___x_263_;
}
v___jp_264_:
{
lean_object* v___x_276_; lean_object* v___x_277_; lean_object* v_fst_278_; lean_object* v_snd_279_; lean_object* v___x_281_; uint8_t v_isShared_282_; uint8_t v_isSharedCheck_303_; 
v___x_276_ = lean_unsigned_to_nat(8u);
v___x_277_ = lp_semantics_Try_below(v___x_276_, v___y_273_);
v_fst_278_ = lean_ctor_get(v___x_277_, 0);
v_snd_279_ = lean_ctor_get(v___x_277_, 1);
v_isSharedCheck_303_ = !lean_is_exclusive(v___x_277_);
if (v_isSharedCheck_303_ == 0)
{
v___x_281_ = v___x_277_;
v_isShared_282_ = v_isSharedCheck_303_;
goto v_resetjp_280_;
}
else
{
lean_inc(v_snd_279_);
lean_inc(v_fst_278_);
lean_dec(v___x_277_);
v___x_281_ = lean_box(0);
v_isShared_282_ = v_isSharedCheck_303_;
goto v_resetjp_280_;
}
v_resetjp_280_:
{
uint8_t v___x_283_; 
v___x_283_ = lean_nat_dec_eq(v_fst_278_, v___y_272_);
if (v___x_283_ == 0)
{
lean_object* v___x_284_; uint8_t v___x_285_; 
v___x_284_ = lean_unsigned_to_nat(1u);
v___x_285_ = lean_nat_dec_eq(v_fst_278_, v___x_284_);
if (v___x_285_ == 0)
{
uint8_t v___x_286_; 
lean_dec_ref(v___y_267_);
v___x_286_ = lean_nat_dec_eq(v_fst_278_, v___y_274_);
lean_dec(v_fst_278_);
if (v___x_286_ == 0)
{
lean_object* v___x_287_; lean_object* v_fst_288_; uint8_t v___x_289_; 
lean_del_object(v___x_281_);
v___x_287_ = lp_semantics_Try_oneIn(v___y_269_, v_snd_279_);
v_fst_288_ = lean_ctor_get(v___x_287_, 0);
v___x_289_ = lean_unbox(v_fst_288_);
if (v___x_289_ == 0)
{
lean_object* v_snd_290_; 
lean_dec(v___y_268_);
v_snd_290_ = lean_ctor_get(v___x_287_, 1);
lean_inc(v_snd_290_);
lean_dec_ref(v___x_287_);
lean_inc(v___y_275_);
v___y_254_ = v___y_265_;
v___y_255_ = v___y_266_;
v___y_256_ = v___y_275_;
v___y_257_ = v___y_270_;
v___y_258_ = v___y_271_;
v___y_259_ = v_snd_290_;
v___y_260_ = v___y_275_;
goto v___jp_253_;
}
else
{
lean_object* v_snd_291_; 
v_snd_291_ = lean_ctor_get(v___x_287_, 1);
lean_inc(v_snd_291_);
lean_dec_ref(v___x_287_);
v___y_254_ = v___y_265_;
v___y_255_ = v___y_266_;
v___y_256_ = v___y_275_;
v___y_257_ = v___y_270_;
v___y_258_ = v___y_271_;
v___y_259_ = v_snd_291_;
v___y_260_ = v___y_268_;
goto v___jp_253_;
}
}
else
{
lean_object* v___x_292_; lean_object* v___x_293_; lean_object* v___x_295_; 
lean_dec(v___y_268_);
v___x_292_ = lean_box(2);
v___x_293_ = lean_alloc_ctor(0, 6, 0);
lean_ctor_set(v___x_293_, 0, v___y_271_);
lean_ctor_set(v___x_293_, 1, v___y_266_);
lean_ctor_set(v___x_293_, 2, v___y_270_);
lean_ctor_set(v___x_293_, 3, v___y_275_);
lean_ctor_set(v___x_293_, 4, v___x_292_);
lean_ctor_set(v___x_293_, 5, v___y_265_);
if (v_isShared_282_ == 0)
{
lean_ctor_set(v___x_281_, 0, v___x_293_);
v___x_295_ = v___x_281_;
goto v_reusejp_294_;
}
else
{
lean_object* v_reuseFailAlloc_296_; 
v_reuseFailAlloc_296_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_296_, 0, v___x_293_);
lean_ctor_set(v_reuseFailAlloc_296_, 1, v_snd_279_);
v___x_295_ = v_reuseFailAlloc_296_;
goto v_reusejp_294_;
}
v_reusejp_294_:
{
return v___x_295_;
}
}
}
else
{
lean_object* v___x_298_; 
lean_dec(v_fst_278_);
lean_dec(v___y_275_);
lean_dec_ref(v___y_271_);
lean_dec(v___y_270_);
lean_dec(v___y_268_);
lean_dec(v___y_266_);
lean_dec(v___y_265_);
if (v_isShared_282_ == 0)
{
lean_ctor_set(v___x_281_, 0, v___y_267_);
v___x_298_ = v___x_281_;
goto v_reusejp_297_;
}
else
{
lean_object* v_reuseFailAlloc_299_; 
v_reuseFailAlloc_299_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_299_, 0, v___y_267_);
lean_ctor_set(v_reuseFailAlloc_299_, 1, v_snd_279_);
v___x_298_ = v_reuseFailAlloc_299_;
goto v_reusejp_297_;
}
v_reusejp_297_:
{
return v___x_298_;
}
}
}
else
{
lean_object* v___x_301_; 
lean_dec(v_fst_278_);
lean_dec(v___y_275_);
lean_dec_ref(v___y_271_);
lean_dec(v___y_270_);
lean_dec(v___y_268_);
lean_dec(v___y_266_);
lean_dec(v___y_265_);
if (v_isShared_282_ == 0)
{
lean_ctor_set(v___x_281_, 0, v___y_267_);
v___x_301_ = v___x_281_;
goto v_reusejp_300_;
}
else
{
lean_object* v_reuseFailAlloc_302_; 
v_reuseFailAlloc_302_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_302_, 0, v___y_267_);
lean_ctor_set(v_reuseFailAlloc_302_, 1, v_snd_279_);
v___x_301_ = v_reuseFailAlloc_302_;
goto v_reusejp_300_;
}
v_reusejp_300_:
{
return v___x_301_;
}
}
}
}
v___jp_304_:
{
lean_object* v___x_313_; lean_object* v___x_314_; lean_object* v_fst_315_; lean_object* v_snd_316_; lean_object* v___x_317_; lean_object* v___x_318_; lean_object* v___x_319_; lean_object* v___x_320_; lean_object* v___x_321_; uint8_t v___x_322_; 
v___x_313_ = lean_unsigned_to_nat(2u);
v___x_314_ = lp_semantics_Try_oneIn(v___x_313_, v___y_312_);
v_fst_315_ = lean_ctor_get(v___x_314_, 0);
lean_inc(v_fst_315_);
v_snd_316_ = lean_ctor_get(v___x_314_, 1);
lean_inc(v_snd_316_);
lean_dec_ref(v___x_314_);
v___x_317_ = ((lean_object*)(lp_semantics_Try_step___closed__0));
v___x_318_ = l_Nat_reprFast(v_i_250_);
v___x_319_ = lean_string_append(v___x_317_, v___x_318_);
lean_dec_ref(v___x_318_);
v___x_320_ = lean_box(0);
lean_inc(v_condition_311_);
lean_inc(v___y_308_);
lean_inc(v___y_309_);
lean_inc(v___y_305_);
lean_inc_ref(v___x_319_);
v___x_321_ = lean_alloc_ctor(0, 6, 0);
lean_ctor_set(v___x_321_, 0, v___x_319_);
lean_ctor_set(v___x_321_, 1, v___y_305_);
lean_ctor_set(v___x_321_, 2, v___y_309_);
lean_ctor_set(v___x_321_, 3, v___y_308_);
lean_ctor_set(v___x_321_, 4, v___x_320_);
lean_ctor_set(v___x_321_, 5, v_condition_311_);
v___x_322_ = lean_unbox(v_fst_315_);
lean_dec(v_fst_315_);
if (v___x_322_ == 0)
{
lean_dec_ref(v___y_306_);
lean_dec(v_earlier_251_);
lean_inc(v___y_308_);
v___y_265_ = v_condition_311_;
v___y_266_ = v___y_305_;
v___y_267_ = v___x_321_;
v___y_268_ = v___y_308_;
v___y_269_ = v___y_307_;
v___y_270_ = v___y_309_;
v___y_271_ = v___x_319_;
v___y_272_ = v___y_310_;
v___y_273_ = v_snd_316_;
v___y_274_ = v___x_313_;
v___y_275_ = v___y_308_;
goto v___jp_264_;
}
else
{
lean_object* v___x_323_; lean_object* v___x_324_; lean_object* v___x_325_; 
lean_inc(v___y_308_);
lean_inc(v___y_305_);
v___x_323_ = lp_semantics_List_filterTR_loop___at___00Try_step_spec__5(v_earlier_251_, v___x_321_, v___y_305_, v___y_308_);
v___x_324_ = lean_unsigned_to_nat(1u);
lean_inc(v___x_323_);
v___x_325_ = l___private_Init_Data_List_Impl_0__List_takeTR_go___redArg(v___x_323_, v___x_323_, v___x_324_, v___y_306_);
lean_dec(v___x_323_);
v___y_265_ = v_condition_311_;
v___y_266_ = v___y_305_;
v___y_267_ = v___x_321_;
v___y_268_ = v___y_308_;
v___y_269_ = v___y_307_;
v___y_270_ = v___y_309_;
v___y_271_ = v___x_319_;
v___y_272_ = v___y_310_;
v___y_273_ = v_snd_316_;
v___y_274_ = v___x_313_;
v___y_275_ = v___x_325_;
goto v___jp_264_;
}
}
v___jp_326_:
{
lean_object* v___x_335_; lean_object* v_fst_336_; uint8_t v___x_337_; 
v___x_335_ = lp_semantics_Try_oneIn(v___y_331_, v___y_328_);
v_fst_336_ = lean_ctor_get(v___x_335_, 0);
v___x_337_ = lean_unbox(v_fst_336_);
if (v___x_337_ == 0)
{
lean_object* v_snd_338_; 
v_snd_338_ = lean_ctor_get(v___x_335_, 1);
lean_inc(v_snd_338_);
lean_dec_ref(v___x_335_);
v___y_305_ = v___y_327_;
v___y_306_ = v___y_329_;
v___y_307_ = v___y_331_;
v___y_308_ = v___y_330_;
v___y_309_ = v___y_332_;
v___y_310_ = v___y_333_;
v_condition_311_ = v___y_334_;
v___y_312_ = v_snd_338_;
goto v___jp_304_;
}
else
{
lean_object* v_snd_339_; lean_object* v___x_340_; lean_object* v_fst_341_; lean_object* v_snd_342_; lean_object* v___x_343_; lean_object* v___x_344_; 
lean_dec(v___y_334_);
v_snd_339_ = lean_ctor_get(v___x_335_, 1);
lean_inc(v_snd_339_);
lean_dec_ref(v___x_335_);
v___x_340_ = lp_semantics_Try_below(v___y_331_, v_snd_339_);
v_fst_341_ = lean_ctor_get(v___x_340_, 0);
lean_inc(v_fst_341_);
v_snd_342_ = lean_ctor_get(v___x_340_, 1);
lean_inc(v_snd_342_);
lean_dec_ref(v___x_340_);
v___x_343_ = ((lean_object*)(lp_semantics_Try_cases));
v___x_344_ = l_List_get_x3fInternal___redArg(v___x_343_, v_fst_341_);
v___y_305_ = v___y_327_;
v___y_306_ = v___y_329_;
v___y_307_ = v___y_331_;
v___y_308_ = v___y_330_;
v___y_309_ = v___y_332_;
v___y_310_ = v___y_333_;
v_condition_311_ = v___x_344_;
v___y_312_ = v_snd_342_;
goto v___jp_304_;
}
}
v___jp_345_:
{
lean_object* v___x_355_; lean_object* v___x_356_; 
lean_inc_ref(v___y_354_);
v___x_355_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_355_, 0, v___y_353_);
lean_ctor_set(v___x_355_, 1, v___y_354_);
v___x_356_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_356_, 0, v___x_355_);
v___y_305_ = v___y_346_;
v___y_306_ = v___y_348_;
v___y_307_ = v___y_350_;
v___y_308_ = v___y_349_;
v___y_309_ = v___y_351_;
v___y_310_ = v___y_352_;
v_condition_311_ = v___x_356_;
v___y_312_ = v___y_347_;
goto v___jp_304_;
}
v___jp_357_:
{
lean_object* v___x_362_; lean_object* v___x_363_; lean_object* v_fst_364_; lean_object* v_snd_365_; lean_object* v___x_366_; lean_object* v___x_367_; lean_object* v___x_368_; lean_object* v___x_369_; lean_object* v___x_370_; lean_object* v___x_371_; 
v___x_362_ = lean_unsigned_to_nat(5u);
v___x_363_ = lp_semantics_Try_below(v___x_362_, v___y_358_);
v_fst_364_ = lean_ctor_get(v___x_363_, 0);
lean_inc(v_fst_364_);
v_snd_365_ = lean_ctor_get(v___x_363_, 1);
lean_inc(v_snd_365_);
lean_dec_ref(v___x_363_);
v___x_366_ = lean_box(0);
v___x_367_ = lean_unsigned_to_nat(0u);
v___x_368_ = ((lean_object*)(lp_semantics_Try_step___closed__1));
lean_inc(v_earlier_251_);
v___x_369_ = lp_semantics___private_Init_Data_List_Impl_0__List_flatMapTR_go___at___00Try_step_spec__0(v_earlier_251_, v___x_368_);
v___x_370_ = lp_semantics_List_eraseDups___at___00Try_step_spec__1(v___x_369_);
v___x_371_ = lp_semantics_List_forIn_x27_loop___at___00Try_step_spec__2___redArg(v___y_361_, v_fst_364_, v___x_370_, v___x_366_, v_snd_365_);
lean_dec(v___x_370_);
lean_dec(v_fst_364_);
if (lean_obj_tag(v___y_360_) == 0)
{
lean_object* v_fst_372_; lean_object* v_snd_373_; lean_object* v___x_374_; 
v_fst_372_ = lean_ctor_get(v___x_371_, 0);
lean_inc(v_fst_372_);
v_snd_373_ = lean_ctor_get(v___x_371_, 1);
lean_inc(v_snd_373_);
lean_dec_ref(v___x_371_);
v___x_374_ = lean_box(0);
v___y_327_ = v_fst_372_;
v___y_328_ = v_snd_373_;
v___y_329_ = v___x_368_;
v___y_330_ = v___x_366_;
v___y_331_ = v___y_359_;
v___y_332_ = v___y_361_;
v___y_333_ = v___x_367_;
v___y_334_ = v___x_374_;
goto v___jp_326_;
}
else
{
lean_object* v_val_375_; lean_object* v_condition_376_; 
v_val_375_ = lean_ctor_get(v___y_360_, 0);
lean_inc(v_val_375_);
lean_dec_ref_known(v___y_360_, 1);
v_condition_376_ = lean_ctor_get(v_val_375_, 5);
lean_inc(v_condition_376_);
lean_dec(v_val_375_);
if (lean_obj_tag(v_condition_376_) == 0)
{
lean_object* v_fst_377_; lean_object* v_snd_378_; 
v_fst_377_ = lean_ctor_get(v___x_371_, 0);
lean_inc(v_fst_377_);
v_snd_378_ = lean_ctor_get(v___x_371_, 1);
lean_inc(v_snd_378_);
lean_dec_ref(v___x_371_);
v___y_327_ = v_fst_377_;
v___y_328_ = v_snd_378_;
v___y_329_ = v___x_368_;
v___y_330_ = v___x_366_;
v___y_331_ = v___y_359_;
v___y_332_ = v___y_361_;
v___y_333_ = v___x_367_;
v___y_334_ = v_condition_376_;
goto v___jp_326_;
}
else
{
lean_object* v_val_379_; lean_object* v_fst_380_; lean_object* v_snd_381_; lean_object* v_fact_382_; lean_object* v_case_383_; lean_object* v___x_384_; uint8_t v___x_385_; 
v_val_379_ = lean_ctor_get(v_condition_376_, 0);
lean_inc(v_val_379_);
lean_dec_ref_known(v_condition_376_, 1);
v_fst_380_ = lean_ctor_get(v___x_371_, 0);
lean_inc(v_fst_380_);
v_snd_381_ = lean_ctor_get(v___x_371_, 1);
lean_inc(v_snd_381_);
lean_dec_ref(v___x_371_);
v_fact_382_ = lean_ctor_get(v_val_379_, 0);
lean_inc_ref(v_fact_382_);
v_case_383_ = lean_ctor_get(v_val_379_, 1);
lean_inc_ref(v_case_383_);
lean_dec(v_val_379_);
v___x_384_ = ((lean_object*)(lp_semantics_Try_cases___closed__1));
v___x_385_ = lean_string_dec_eq(v_case_383_, v___x_384_);
lean_dec_ref(v_case_383_);
if (v___x_385_ == 0)
{
v___y_346_ = v_fst_380_;
v___y_347_ = v_snd_381_;
v___y_348_ = v___x_368_;
v___y_349_ = v___x_366_;
v___y_350_ = v___y_359_;
v___y_351_ = v___y_361_;
v___y_352_ = v___x_367_;
v___y_353_ = v_fact_382_;
v___y_354_ = v___x_384_;
goto v___jp_345_;
}
else
{
lean_object* v___x_386_; 
v___x_386_ = ((lean_object*)(lp_semantics_Try_cases___closed__3));
v___y_346_ = v_fst_380_;
v___y_347_ = v_snd_381_;
v___y_348_ = v___x_368_;
v___y_349_ = v___x_366_;
v___y_350_ = v___y_359_;
v___y_351_ = v___y_361_;
v___y_352_ = v___x_367_;
v___y_353_ = v_fact_382_;
v___y_354_ = v___x_386_;
goto v___jp_345_;
}
}
}
}
v___jp_387_:
{
lean_object* v___x_391_; lean_object* v___x_392_; lean_object* v___x_393_; lean_object* v___x_394_; lean_object* v___x_395_; 
v___x_391_ = ((lean_object*)(lp_semantics_Try_step___closed__2));
lean_inc(v_i_250_);
v___x_392_ = l_Nat_reprFast(v_i_250_);
v___x_393_ = lean_string_append(v___x_391_, v___x_392_);
lean_dec_ref(v___x_392_);
v___x_394_ = lean_box(0);
v___x_395_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_395_, 0, v___x_393_);
lean_ctor_set(v___x_395_, 1, v___x_394_);
v___y_358_ = v___y_388_;
v___y_359_ = v___y_389_;
v___y_360_ = v___y_390_;
v___y_361_ = v___x_395_;
goto v___jp_357_;
}
v___jp_396_:
{
lean_object* v___x_398_; lean_object* v___x_399_; lean_object* v_fst_400_; uint8_t v___x_401_; 
v___x_398_ = lean_unsigned_to_nat(3u);
v___x_399_ = lp_semantics_Try_oneIn(v___x_398_, v_a_252_);
v_fst_400_ = lean_ctor_get(v___x_399_, 0);
v___x_401_ = lean_unbox(v_fst_400_);
if (v___x_401_ == 0)
{
lean_object* v_snd_402_; lean_object* v___x_403_; 
lean_dec(v___y_397_);
v_snd_402_ = lean_ctor_get(v___x_399_, 1);
lean_inc(v_snd_402_);
lean_dec_ref(v___x_399_);
v___x_403_ = lean_box(0);
v___y_388_ = v_snd_402_;
v___y_389_ = v___x_398_;
v___y_390_ = v___x_403_;
goto v___jp_387_;
}
else
{
if (lean_obj_tag(v___y_397_) == 0)
{
lean_object* v_snd_404_; 
v_snd_404_ = lean_ctor_get(v___x_399_, 1);
lean_inc(v_snd_404_);
lean_dec_ref(v___x_399_);
v___y_388_ = v_snd_404_;
v___y_389_ = v___x_398_;
v___y_390_ = v___y_397_;
goto v___jp_387_;
}
else
{
lean_object* v_val_405_; lean_object* v_snd_406_; lean_object* v_gives_407_; 
v_val_405_ = lean_ctor_get(v___y_397_, 0);
v_snd_406_ = lean_ctor_get(v___x_399_, 1);
lean_inc(v_snd_406_);
lean_dec_ref(v___x_399_);
v_gives_407_ = lean_ctor_get(v_val_405_, 2);
lean_inc(v_gives_407_);
v___y_358_ = v_snd_406_;
v___y_359_ = v___x_398_;
v___y_360_ = v___y_397_;
v___y_361_ = v_gives_407_;
goto v___jp_357_;
}
}
}
v___jp_408_:
{
lean_object* v___x_409_; 
v___x_409_ = lean_box(0);
v___y_397_ = v___x_409_;
goto v___jp_396_;
}
}
}
LEAN_EXPORT lean_object* lp_semantics_List_forIn_x27_loop___at___00Try_step_spec__2(lean_object* v___y_422_, lean_object* v_fst_423_, lean_object* v_as_424_, lean_object* v_as_x27_425_, lean_object* v_b_426_, lean_object* v_a_427_, lean_object* v___y_428_){
_start:
{
lean_object* v___x_429_; 
v___x_429_ = lp_semantics_List_forIn_x27_loop___at___00Try_step_spec__2___redArg(v___y_422_, v_fst_423_, v_as_x27_425_, v_b_426_, v___y_428_);
return v___x_429_;
}
}
LEAN_EXPORT lean_object* lp_semantics_List_forIn_x27_loop___at___00Try_step_spec__2___boxed(lean_object* v___y_430_, lean_object* v_fst_431_, lean_object* v_as_432_, lean_object* v_as_x27_433_, lean_object* v_b_434_, lean_object* v_a_435_, lean_object* v___y_436_){
_start:
{
lean_object* v_res_437_; 
v_res_437_ = lp_semantics_List_forIn_x27_loop___at___00Try_step_spec__2(v___y_430_, v_fst_431_, v_as_432_, v_as_x27_433_, v_b_434_, v_a_435_, v___y_436_);
lean_dec(v_as_x27_433_);
lean_dec(v_as_432_);
lean_dec(v_fst_431_);
lean_dec(v___y_430_);
return v_res_437_;
}
}
LEAN_EXPORT lean_object* lp_semantics_List_foldlM___at___00Try_process_spec__0(lean_object* v_x_438_, lean_object* v_x_439_, lean_object* v___y_440_){
_start:
{
if (lean_obj_tag(v_x_439_) == 0)
{
lean_object* v___x_441_; 
v___x_441_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_441_, 0, v_x_438_);
lean_ctor_set(v___x_441_, 1, v___y_440_);
return v___x_441_;
}
else
{
lean_object* v_head_442_; lean_object* v_tail_443_; lean_object* v___x_445_; uint8_t v_isShared_446_; uint8_t v_isSharedCheck_456_; 
v_head_442_ = lean_ctor_get(v_x_439_, 0);
v_tail_443_ = lean_ctor_get(v_x_439_, 1);
v_isSharedCheck_456_ = !lean_is_exclusive(v_x_439_);
if (v_isSharedCheck_456_ == 0)
{
v___x_445_ = v_x_439_;
v_isShared_446_ = v_isSharedCheck_456_;
goto v_resetjp_444_;
}
else
{
lean_inc(v_tail_443_);
lean_inc(v_head_442_);
lean_dec(v_x_439_);
v___x_445_ = lean_box(0);
v_isShared_446_ = v_isSharedCheck_456_;
goto v_resetjp_444_;
}
v_resetjp_444_:
{
lean_object* v___x_447_; lean_object* v_fst_448_; lean_object* v_snd_449_; lean_object* v___x_450_; lean_object* v___x_452_; 
lean_inc(v_x_438_);
v___x_447_ = lp_semantics_Try_step(v_head_442_, v_x_438_, v___y_440_);
v_fst_448_ = lean_ctor_get(v___x_447_, 0);
lean_inc(v_fst_448_);
v_snd_449_ = lean_ctor_get(v___x_447_, 1);
lean_inc(v_snd_449_);
lean_dec_ref(v___x_447_);
v___x_450_ = lean_box(0);
if (v_isShared_446_ == 0)
{
lean_ctor_set(v___x_445_, 1, v___x_450_);
lean_ctor_set(v___x_445_, 0, v_fst_448_);
v___x_452_ = v___x_445_;
goto v_reusejp_451_;
}
else
{
lean_object* v_reuseFailAlloc_455_; 
v_reuseFailAlloc_455_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v_reuseFailAlloc_455_, 0, v_fst_448_);
lean_ctor_set(v_reuseFailAlloc_455_, 1, v___x_450_);
v___x_452_ = v_reuseFailAlloc_455_;
goto v_reusejp_451_;
}
v_reusejp_451_:
{
lean_object* v___x_453_; 
v___x_453_ = l_List_appendTR___redArg(v_x_438_, v___x_452_);
v_x_438_ = v___x_453_;
v_x_439_ = v_tail_443_;
v___y_440_ = v_snd_449_;
goto _start;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_semantics_Try_process(lean_object* v_size_457_, lean_object* v_a_458_){
_start:
{
lean_object* v___x_459_; lean_object* v___x_460_; lean_object* v___x_461_; 
v___x_459_ = lean_box(0);
v___x_460_ = l_List_range(v_size_457_);
v___x_461_ = lp_semantics_List_foldlM___at___00Try_process_spec__0(v___x_459_, v___x_460_, v_a_458_);
return v___x_461_;
}
}
LEAN_EXPORT lean_object* lp_semantics_List_filterAuxM___at___00Try_some_x3f_spec__0(lean_object* v_n_462_, lean_object* v_x_463_, lean_object* v_x_464_, lean_object* v___y_465_){
_start:
{
if (lean_obj_tag(v_x_463_) == 0)
{
lean_object* v___x_466_; 
v___x_466_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_466_, 0, v_x_464_);
lean_ctor_set(v___x_466_, 1, v___y_465_);
return v___x_466_;
}
else
{
lean_object* v_head_467_; lean_object* v_tail_468_; lean_object* v___x_470_; uint8_t v_isShared_471_; uint8_t v_isSharedCheck_482_; 
v_head_467_ = lean_ctor_get(v_x_463_, 0);
v_tail_468_ = lean_ctor_get(v_x_463_, 1);
v_isSharedCheck_482_ = !lean_is_exclusive(v_x_463_);
if (v_isSharedCheck_482_ == 0)
{
v___x_470_ = v_x_463_;
v_isShared_471_ = v_isSharedCheck_482_;
goto v_resetjp_469_;
}
else
{
lean_inc(v_tail_468_);
lean_inc(v_head_467_);
lean_dec(v_x_463_);
v___x_470_ = lean_box(0);
v_isShared_471_ = v_isSharedCheck_482_;
goto v_resetjp_469_;
}
v_resetjp_469_:
{
lean_object* v___x_472_; lean_object* v_fst_473_; uint8_t v___x_474_; 
v___x_472_ = lp_semantics_Try_oneIn(v_n_462_, v___y_465_);
v_fst_473_ = lean_ctor_get(v___x_472_, 0);
v___x_474_ = lean_unbox(v_fst_473_);
if (v___x_474_ == 0)
{
lean_object* v_snd_475_; 
lean_del_object(v___x_470_);
lean_dec(v_head_467_);
v_snd_475_ = lean_ctor_get(v___x_472_, 1);
lean_inc(v_snd_475_);
lean_dec_ref(v___x_472_);
v_x_463_ = v_tail_468_;
v___y_465_ = v_snd_475_;
goto _start;
}
else
{
lean_object* v_snd_477_; lean_object* v___x_479_; 
v_snd_477_ = lean_ctor_get(v___x_472_, 1);
lean_inc(v_snd_477_);
lean_dec_ref(v___x_472_);
if (v_isShared_471_ == 0)
{
lean_ctor_set(v___x_470_, 1, v_x_464_);
v___x_479_ = v___x_470_;
goto v_reusejp_478_;
}
else
{
lean_object* v_reuseFailAlloc_481_; 
v_reuseFailAlloc_481_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v_reuseFailAlloc_481_, 0, v_head_467_);
lean_ctor_set(v_reuseFailAlloc_481_, 1, v_x_464_);
v___x_479_ = v_reuseFailAlloc_481_;
goto v_reusejp_478_;
}
v_reusejp_478_:
{
v_x_463_ = v_tail_468_;
v_x_464_ = v___x_479_;
v___y_465_ = v_snd_477_;
goto _start;
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_semantics_List_filterAuxM___at___00Try_some_x3f_spec__0___boxed(lean_object* v_n_483_, lean_object* v_x_484_, lean_object* v_x_485_, lean_object* v___y_486_){
_start:
{
lean_object* v_res_487_; 
v_res_487_ = lp_semantics_List_filterAuxM___at___00Try_some_x3f_spec__0(v_n_483_, v_x_484_, v_x_485_, v___y_486_);
lean_dec(v_n_483_);
return v_res_487_;
}
}
LEAN_EXPORT lean_object* lp_semantics_Try_some_x3f(lean_object* v_n_488_, lean_object* v_facts_489_, lean_object* v_a_490_){
_start:
{
lean_object* v___x_491_; lean_object* v___x_492_; lean_object* v_fst_493_; lean_object* v_snd_494_; lean_object* v___x_496_; uint8_t v_isShared_497_; uint8_t v_isSharedCheck_502_; 
v___x_491_ = lean_box(0);
v___x_492_ = lp_semantics_List_filterAuxM___at___00Try_some_x3f_spec__0(v_n_488_, v_facts_489_, v___x_491_, v_a_490_);
v_fst_493_ = lean_ctor_get(v___x_492_, 0);
v_snd_494_ = lean_ctor_get(v___x_492_, 1);
v_isSharedCheck_502_ = !lean_is_exclusive(v___x_492_);
if (v_isSharedCheck_502_ == 0)
{
v___x_496_ = v___x_492_;
v_isShared_497_ = v_isSharedCheck_502_;
goto v_resetjp_495_;
}
else
{
lean_inc(v_snd_494_);
lean_inc(v_fst_493_);
lean_dec(v___x_492_);
v___x_496_ = lean_box(0);
v_isShared_497_ = v_isSharedCheck_502_;
goto v_resetjp_495_;
}
v_resetjp_495_:
{
lean_object* v___x_498_; lean_object* v___x_500_; 
v___x_498_ = l_List_reverse___redArg(v_fst_493_);
if (v_isShared_497_ == 0)
{
lean_ctor_set(v___x_496_, 0, v___x_498_);
v___x_500_ = v___x_496_;
goto v_reusejp_499_;
}
else
{
lean_object* v_reuseFailAlloc_501_; 
v_reuseFailAlloc_501_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_501_, 0, v___x_498_);
lean_ctor_set(v_reuseFailAlloc_501_, 1, v_snd_494_);
v___x_500_ = v_reuseFailAlloc_501_;
goto v_reusejp_499_;
}
v_reusejp_499_:
{
return v___x_500_;
}
}
}
}
LEAN_EXPORT lean_object* lp_semantics_Try_some_x3f___boxed(lean_object* v_n_503_, lean_object* v_facts_504_, lean_object* v_a_505_){
_start:
{
lean_object* v_res_506_; 
v_res_506_ = lp_semantics_Try_some_x3f(v_n_503_, v_facts_504_, v_a_505_);
lean_dec(v_n_503_);
return v_res_506_;
}
}
LEAN_EXPORT lean_object* lp_semantics_List_mapTR_loop___at___00Try_wildStep_spec__0(lean_object* v_a_507_, lean_object* v_a_508_){
_start:
{
if (lean_obj_tag(v_a_507_) == 0)
{
lean_object* v___x_509_; 
v___x_509_ = l_List_reverse___redArg(v_a_508_);
return v___x_509_;
}
else
{
lean_object* v_head_510_; lean_object* v_tail_511_; lean_object* v___x_513_; uint8_t v_isShared_514_; uint8_t v_isSharedCheck_522_; 
v_head_510_ = lean_ctor_get(v_a_507_, 0);
v_tail_511_ = lean_ctor_get(v_a_507_, 1);
v_isSharedCheck_522_ = !lean_is_exclusive(v_a_507_);
if (v_isSharedCheck_522_ == 0)
{
v___x_513_ = v_a_507_;
v_isShared_514_ = v_isSharedCheck_522_;
goto v_resetjp_512_;
}
else
{
lean_inc(v_tail_511_);
lean_inc(v_head_510_);
lean_dec(v_a_507_);
v___x_513_ = lean_box(0);
v_isShared_514_ = v_isSharedCheck_522_;
goto v_resetjp_512_;
}
v_resetjp_512_:
{
lean_object* v___x_515_; lean_object* v___x_516_; lean_object* v___x_517_; lean_object* v___x_519_; 
v___x_515_ = ((lean_object*)(lp_semantics_Try_step___closed__2));
v___x_516_ = l_Nat_reprFast(v_head_510_);
v___x_517_ = lean_string_append(v___x_515_, v___x_516_);
lean_dec_ref(v___x_516_);
if (v_isShared_514_ == 0)
{
lean_ctor_set(v___x_513_, 1, v_a_508_);
lean_ctor_set(v___x_513_, 0, v___x_517_);
v___x_519_ = v___x_513_;
goto v_reusejp_518_;
}
else
{
lean_object* v_reuseFailAlloc_521_; 
v_reuseFailAlloc_521_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v_reuseFailAlloc_521_, 0, v___x_517_);
lean_ctor_set(v_reuseFailAlloc_521_, 1, v_a_508_);
v___x_519_ = v_reuseFailAlloc_521_;
goto v_reusejp_518_;
}
v_reusejp_518_:
{
v_a_507_ = v_tail_511_;
v_a_508_ = v___x_519_;
goto _start;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_semantics_Try_wildStep(lean_object* v_size_523_, lean_object* v_i_524_, lean_object* v_a_525_){
_start:
{
lean_object* v___x_526_; lean_object* v___x_527_; lean_object* v_facts_528_; lean_object* v___x_529_; lean_object* v___x_530_; lean_object* v_fst_531_; lean_object* v_snd_532_; lean_object* v___x_533_; lean_object* v_fst_534_; lean_object* v_snd_535_; lean_object* v___x_537_; uint8_t v_isShared_538_; uint8_t v_isSharedCheck_603_; 
lean_inc(v_size_523_);
v___x_526_ = l_List_range(v_size_523_);
v___x_527_ = lean_box(0);
v_facts_528_ = lp_semantics_List_mapTR_loop___at___00Try_wildStep_spec__0(v___x_526_, v___x_527_);
v___x_529_ = lean_unsigned_to_nat(2u);
v___x_530_ = lp_semantics_Try_some_x3f(v___x_529_, v_facts_528_, v_a_525_);
v_fst_531_ = lean_ctor_get(v___x_530_, 0);
lean_inc_n(v_fst_531_, 2);
v_snd_532_ = lean_ctor_get(v___x_530_, 1);
lean_inc(v_snd_532_);
lean_dec_ref(v___x_530_);
v___x_533_ = lp_semantics_Try_some_x3f(v___x_529_, v_fst_531_, v_snd_532_);
v_fst_534_ = lean_ctor_get(v___x_533_, 0);
v_snd_535_ = lean_ctor_get(v___x_533_, 1);
v_isSharedCheck_603_ = !lean_is_exclusive(v___x_533_);
if (v_isSharedCheck_603_ == 0)
{
v___x_537_ = v___x_533_;
v_isShared_538_ = v_isSharedCheck_603_;
goto v_resetjp_536_;
}
else
{
lean_inc(v_snd_535_);
lean_inc(v_fst_534_);
lean_dec(v___x_533_);
v___x_537_ = lean_box(0);
v_isShared_538_ = v_isSharedCheck_603_;
goto v_resetjp_536_;
}
v_resetjp_536_:
{
lean_object* v___y_540_; lean_object* v___y_541_; lean_object* v_gives_542_; lean_object* v___y_543_; lean_object* v___y_552_; lean_object* v___y_553_; lean_object* v_effect_554_; lean_object* v___y_555_; lean_object* v_condition_575_; lean_object* v___y_576_; lean_object* v___x_591_; lean_object* v___x_592_; lean_object* v_fst_593_; uint8_t v___x_594_; 
v___x_591_ = lean_unsigned_to_nat(3u);
v___x_592_ = lp_semantics_Try_oneIn(v___x_591_, v_snd_535_);
v_fst_593_ = lean_ctor_get(v___x_592_, 0);
v___x_594_ = lean_unbox(v_fst_593_);
if (v___x_594_ == 0)
{
lean_object* v_snd_595_; lean_object* v___x_596_; lean_object* v_fst_597_; lean_object* v_snd_598_; lean_object* v___x_599_; lean_object* v___x_600_; 
v_snd_595_ = lean_ctor_get(v___x_592_, 1);
lean_inc(v_snd_595_);
lean_dec_ref(v___x_592_);
v___x_596_ = lp_semantics_Try_below(v___x_591_, v_snd_595_);
v_fst_597_ = lean_ctor_get(v___x_596_, 0);
lean_inc(v_fst_597_);
v_snd_598_ = lean_ctor_get(v___x_596_, 1);
lean_inc(v_snd_598_);
lean_dec_ref(v___x_596_);
v___x_599_ = ((lean_object*)(lp_semantics_Try_cases));
v___x_600_ = l_List_get_x3fInternal___redArg(v___x_599_, v_fst_597_);
v_condition_575_ = v___x_600_;
v___y_576_ = v_snd_598_;
goto v___jp_574_;
}
else
{
lean_object* v_snd_601_; lean_object* v___x_602_; 
v_snd_601_ = lean_ctor_get(v___x_592_, 1);
lean_inc(v_snd_601_);
lean_dec_ref(v___x_592_);
v___x_602_ = lean_box(0);
v_condition_575_ = v___x_602_;
v___y_576_ = v_snd_601_;
goto v___jp_574_;
}
v___jp_539_:
{
lean_object* v___x_544_; lean_object* v___x_545_; lean_object* v___x_546_; lean_object* v___x_547_; lean_object* v___x_549_; 
v___x_544_ = ((lean_object*)(lp_semantics_Try_step___closed__0));
v___x_545_ = l_Nat_reprFast(v_i_524_);
v___x_546_ = lean_string_append(v___x_544_, v___x_545_);
lean_dec_ref(v___x_545_);
v___x_547_ = lean_alloc_ctor(0, 6, 0);
lean_ctor_set(v___x_547_, 0, v___x_546_);
lean_ctor_set(v___x_547_, 1, v_fst_531_);
lean_ctor_set(v___x_547_, 2, v_gives_542_);
lean_ctor_set(v___x_547_, 3, v_fst_534_);
lean_ctor_set(v___x_547_, 4, v___y_540_);
lean_ctor_set(v___x_547_, 5, v___y_541_);
if (v_isShared_538_ == 0)
{
lean_ctor_set(v___x_537_, 1, v___y_543_);
lean_ctor_set(v___x_537_, 0, v___x_547_);
v___x_549_ = v___x_537_;
goto v_reusejp_548_;
}
else
{
lean_object* v_reuseFailAlloc_550_; 
v_reuseFailAlloc_550_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_550_, 0, v___x_547_);
lean_ctor_set(v_reuseFailAlloc_550_, 1, v___y_543_);
v___x_549_ = v_reuseFailAlloc_550_;
goto v_reusejp_548_;
}
v_reusejp_548_:
{
return v___x_549_;
}
}
v___jp_551_:
{
lean_object* v___x_556_; lean_object* v_fst_557_; uint8_t v___x_558_; 
v___x_556_ = lp_semantics_Try_oneIn(v___y_552_, v___y_555_);
v_fst_557_ = lean_ctor_get(v___x_556_, 0);
v___x_558_ = lean_unbox(v_fst_557_);
if (v___x_558_ == 0)
{
lean_object* v_snd_559_; lean_object* v___x_560_; lean_object* v_fst_561_; lean_object* v_snd_562_; lean_object* v___x_564_; uint8_t v_isShared_565_; uint8_t v_isSharedCheck_572_; 
v_snd_559_ = lean_ctor_get(v___x_556_, 1);
lean_inc(v_snd_559_);
lean_dec_ref(v___x_556_);
v___x_560_ = lp_semantics_Try_below(v_size_523_, v_snd_559_);
lean_dec(v_size_523_);
v_fst_561_ = lean_ctor_get(v___x_560_, 0);
v_snd_562_ = lean_ctor_get(v___x_560_, 1);
v_isSharedCheck_572_ = !lean_is_exclusive(v___x_560_);
if (v_isSharedCheck_572_ == 0)
{
v___x_564_ = v___x_560_;
v_isShared_565_ = v_isSharedCheck_572_;
goto v_resetjp_563_;
}
else
{
lean_inc(v_snd_562_);
lean_inc(v_fst_561_);
lean_dec(v___x_560_);
v___x_564_ = lean_box(0);
v_isShared_565_ = v_isSharedCheck_572_;
goto v_resetjp_563_;
}
v_resetjp_563_:
{
lean_object* v___x_566_; lean_object* v___x_567_; lean_object* v___x_568_; lean_object* v___x_570_; 
v___x_566_ = ((lean_object*)(lp_semantics_Try_step___closed__2));
v___x_567_ = l_Nat_reprFast(v_fst_561_);
v___x_568_ = lean_string_append(v___x_566_, v___x_567_);
lean_dec_ref(v___x_567_);
if (v_isShared_565_ == 0)
{
lean_ctor_set_tag(v___x_564_, 1);
lean_ctor_set(v___x_564_, 1, v___x_527_);
lean_ctor_set(v___x_564_, 0, v___x_568_);
v___x_570_ = v___x_564_;
goto v_reusejp_569_;
}
else
{
lean_object* v_reuseFailAlloc_571_; 
v_reuseFailAlloc_571_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v_reuseFailAlloc_571_, 0, v___x_568_);
lean_ctor_set(v_reuseFailAlloc_571_, 1, v___x_527_);
v___x_570_ = v_reuseFailAlloc_571_;
goto v_reusejp_569_;
}
v_reusejp_569_:
{
v___y_540_ = v_effect_554_;
v___y_541_ = v___y_553_;
v_gives_542_ = v___x_570_;
v___y_543_ = v_snd_562_;
goto v___jp_539_;
}
}
}
else
{
lean_object* v_snd_573_; 
lean_dec(v_size_523_);
v_snd_573_ = lean_ctor_get(v___x_556_, 1);
lean_inc(v_snd_573_);
lean_dec_ref(v___x_556_);
v___y_540_ = v_effect_554_;
v___y_541_ = v___y_553_;
v_gives_542_ = v___x_527_;
v___y_543_ = v_snd_573_;
goto v___jp_539_;
}
}
v___jp_574_:
{
lean_object* v___x_577_; lean_object* v___x_578_; lean_object* v_fst_579_; lean_object* v_snd_580_; lean_object* v___x_581_; uint8_t v___x_582_; 
v___x_577_ = lean_unsigned_to_nat(6u);
v___x_578_ = lp_semantics_Try_below(v___x_577_, v___y_576_);
v_fst_579_ = lean_ctor_get(v___x_578_, 0);
lean_inc(v_fst_579_);
v_snd_580_ = lean_ctor_get(v___x_578_, 1);
lean_inc(v_snd_580_);
lean_dec_ref(v___x_578_);
v___x_581_ = lean_unsigned_to_nat(0u);
v___x_582_ = lean_nat_dec_eq(v_fst_579_, v___x_581_);
if (v___x_582_ == 0)
{
lean_object* v___x_583_; uint8_t v___x_584_; 
v___x_583_ = lean_unsigned_to_nat(1u);
v___x_584_ = lean_nat_dec_eq(v_fst_579_, v___x_583_);
lean_dec(v_fst_579_);
if (v___x_584_ == 0)
{
lean_object* v___x_585_; lean_object* v_fst_586_; lean_object* v_snd_587_; lean_object* v___x_588_; 
lean_inc(v_fst_534_);
v___x_585_ = lp_semantics_Try_some_x3f(v___x_529_, v_fst_534_, v_snd_580_);
v_fst_586_ = lean_ctor_get(v___x_585_, 0);
lean_inc(v_fst_586_);
v_snd_587_ = lean_ctor_get(v___x_585_, 1);
lean_inc(v_snd_587_);
lean_dec_ref(v___x_585_);
v___x_588_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_588_, 0, v_fst_586_);
v___y_552_ = v___x_577_;
v___y_553_ = v_condition_575_;
v_effect_554_ = v___x_588_;
v___y_555_ = v_snd_587_;
goto v___jp_551_;
}
else
{
lean_object* v___x_589_; 
v___x_589_ = lean_box(2);
v___y_552_ = v___x_577_;
v___y_553_ = v_condition_575_;
v_effect_554_ = v___x_589_;
v___y_555_ = v_snd_580_;
goto v___jp_551_;
}
}
else
{
lean_object* v___x_590_; 
lean_dec(v_fst_579_);
v___x_590_ = lean_box(0);
v___y_552_ = v___x_577_;
v___y_553_ = v_condition_575_;
v_effect_554_ = v___x_590_;
v___y_555_ = v_snd_580_;
goto v___jp_551_;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_semantics_List_mapM_loop___at___00Try_wild_spec__0(lean_object* v_size_604_, lean_object* v_x_605_, lean_object* v_x_606_, lean_object* v___y_607_){
_start:
{
if (lean_obj_tag(v_x_605_) == 0)
{
lean_object* v___x_608_; lean_object* v___x_609_; 
lean_dec(v_size_604_);
v___x_608_ = l_List_reverse___redArg(v_x_606_);
v___x_609_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_609_, 0, v___x_608_);
lean_ctor_set(v___x_609_, 1, v___y_607_);
return v___x_609_;
}
else
{
lean_object* v_head_610_; lean_object* v_tail_611_; lean_object* v___x_613_; uint8_t v_isShared_614_; uint8_t v_isSharedCheck_622_; 
v_head_610_ = lean_ctor_get(v_x_605_, 0);
v_tail_611_ = lean_ctor_get(v_x_605_, 1);
v_isSharedCheck_622_ = !lean_is_exclusive(v_x_605_);
if (v_isSharedCheck_622_ == 0)
{
v___x_613_ = v_x_605_;
v_isShared_614_ = v_isSharedCheck_622_;
goto v_resetjp_612_;
}
else
{
lean_inc(v_tail_611_);
lean_inc(v_head_610_);
lean_dec(v_x_605_);
v___x_613_ = lean_box(0);
v_isShared_614_ = v_isSharedCheck_622_;
goto v_resetjp_612_;
}
v_resetjp_612_:
{
lean_object* v___x_615_; lean_object* v_fst_616_; lean_object* v_snd_617_; lean_object* v___x_619_; 
lean_inc(v_size_604_);
v___x_615_ = lp_semantics_Try_wildStep(v_size_604_, v_head_610_, v___y_607_);
v_fst_616_ = lean_ctor_get(v___x_615_, 0);
lean_inc(v_fst_616_);
v_snd_617_ = lean_ctor_get(v___x_615_, 1);
lean_inc(v_snd_617_);
lean_dec_ref(v___x_615_);
if (v_isShared_614_ == 0)
{
lean_ctor_set(v___x_613_, 1, v_x_606_);
lean_ctor_set(v___x_613_, 0, v_fst_616_);
v___x_619_ = v___x_613_;
goto v_reusejp_618_;
}
else
{
lean_object* v_reuseFailAlloc_621_; 
v_reuseFailAlloc_621_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v_reuseFailAlloc_621_, 0, v_fst_616_);
lean_ctor_set(v_reuseFailAlloc_621_, 1, v_x_606_);
v___x_619_ = v_reuseFailAlloc_621_;
goto v_reusejp_618_;
}
v_reusejp_618_:
{
v_x_605_ = v_tail_611_;
v_x_606_ = v___x_619_;
v___y_607_ = v_snd_617_;
goto _start;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_semantics_List_forIn_x27_loop___at___00Try_wild_spec__1___redArg(lean_object* v_size_626_, lean_object* v_as_x27_627_, lean_object* v_b_628_, lean_object* v___y_629_){
_start:
{
if (lean_obj_tag(v_as_x27_627_) == 0)
{
lean_object* v___x_630_; 
lean_dec(v_size_626_);
v___x_630_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_630_, 0, v_b_628_);
lean_ctor_set(v___x_630_, 1, v___y_629_);
return v___x_630_;
}
else
{
lean_object* v_tail_631_; lean_object* v___x_632_; lean_object* v___x_633_; lean_object* v___x_634_; lean_object* v_fst_635_; lean_object* v_snd_636_; lean_object* v___x_638_; uint8_t v_isShared_639_; uint8_t v_isSharedCheck_649_; 
lean_dec_ref(v_b_628_);
v_tail_631_ = lean_ctor_get(v_as_x27_627_, 1);
lean_inc_n(v_size_626_, 2);
v___x_632_ = l_List_range(v_size_626_);
v___x_633_ = lean_box(0);
v___x_634_ = lp_semantics_List_mapM_loop___at___00Try_wild_spec__0(v_size_626_, v___x_632_, v___x_633_, v___y_629_);
v_fst_635_ = lean_ctor_get(v___x_634_, 0);
v_snd_636_ = lean_ctor_get(v___x_634_, 1);
v_isSharedCheck_649_ = !lean_is_exclusive(v___x_634_);
if (v_isSharedCheck_649_ == 0)
{
v___x_638_ = v___x_634_;
v_isShared_639_ = v_isSharedCheck_649_;
goto v_resetjp_637_;
}
else
{
lean_inc(v_snd_636_);
lean_inc(v_fst_635_);
lean_dec(v___x_634_);
v___x_638_ = lean_box(0);
v_isShared_639_ = v_isSharedCheck_649_;
goto v_resetjp_637_;
}
v_resetjp_637_:
{
lean_object* v___x_640_; uint8_t v___x_641_; 
v___x_640_ = lean_box(0);
lean_inc(v_fst_635_);
v___x_641_ = lp_semantics_PS_wellFormed(v_fst_635_);
if (v___x_641_ == 0)
{
lean_object* v___x_642_; 
lean_del_object(v___x_638_);
lean_dec(v_fst_635_);
v___x_642_ = ((lean_object*)(lp_semantics_List_forIn_x27_loop___at___00Try_wild_spec__1___redArg___closed__0));
v_as_x27_627_ = v_tail_631_;
v_b_628_ = v___x_642_;
v___y_629_ = v_snd_636_;
goto _start;
}
else
{
lean_object* v___x_644_; lean_object* v___x_646_; 
lean_dec(v_size_626_);
v___x_644_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_644_, 0, v_fst_635_);
if (v_isShared_639_ == 0)
{
lean_ctor_set(v___x_638_, 1, v___x_640_);
lean_ctor_set(v___x_638_, 0, v___x_644_);
v___x_646_ = v___x_638_;
goto v_reusejp_645_;
}
else
{
lean_object* v_reuseFailAlloc_648_; 
v_reuseFailAlloc_648_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_648_, 0, v___x_644_);
lean_ctor_set(v_reuseFailAlloc_648_, 1, v___x_640_);
v___x_646_ = v_reuseFailAlloc_648_;
goto v_reusejp_645_;
}
v_reusejp_645_:
{
lean_object* v___x_647_; 
v___x_647_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_647_, 0, v___x_646_);
lean_ctor_set(v___x_647_, 1, v_snd_636_);
return v___x_647_;
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_semantics_List_forIn_x27_loop___at___00Try_wild_spec__1___redArg___boxed(lean_object* v_size_650_, lean_object* v_as_x27_651_, lean_object* v_b_652_, lean_object* v___y_653_){
_start:
{
lean_object* v_res_654_; 
v_res_654_ = lp_semantics_List_forIn_x27_loop___at___00Try_wild_spec__1___redArg(v_size_650_, v_as_x27_651_, v_b_652_, v___y_653_);
lean_dec(v_as_x27_651_);
return v_res_654_;
}
}
static lean_object* _init_lp_semantics_Try_wild___closed__0(void){
_start:
{
lean_object* v___x_655_; lean_object* v___x_656_; 
v___x_655_ = lean_unsigned_to_nat(2000u);
v___x_656_ = l_List_range(v___x_655_);
return v___x_656_;
}
}
LEAN_EXPORT lean_object* lp_semantics_Try_wild(lean_object* v_size_657_, lean_object* v_a_658_){
_start:
{
lean_object* v___x_659_; lean_object* v___x_660_; lean_object* v___x_661_; lean_object* v_fst_662_; lean_object* v_fst_663_; lean_object* v___x_665_; uint8_t v_isShared_666_; uint8_t v_isSharedCheck_677_; 
v___x_659_ = lean_obj_once(&lp_semantics_Try_wild___closed__0, &lp_semantics_Try_wild___closed__0_once, _init_lp_semantics_Try_wild___closed__0);
v___x_660_ = ((lean_object*)(lp_semantics_List_forIn_x27_loop___at___00Try_wild_spec__1___redArg___closed__0));
v___x_661_ = lp_semantics_List_forIn_x27_loop___at___00Try_wild_spec__1___redArg(v_size_657_, v___x_659_, v___x_660_, v_a_658_);
v_fst_662_ = lean_ctor_get(v___x_661_, 0);
lean_inc(v_fst_662_);
v_fst_663_ = lean_ctor_get(v_fst_662_, 0);
v_isSharedCheck_677_ = !lean_is_exclusive(v_fst_662_);
if (v_isSharedCheck_677_ == 0)
{
lean_object* v_unused_678_; 
v_unused_678_ = lean_ctor_get(v_fst_662_, 1);
lean_dec(v_unused_678_);
v___x_665_ = v_fst_662_;
v_isShared_666_ = v_isSharedCheck_677_;
goto v_resetjp_664_;
}
else
{
lean_inc(v_fst_663_);
lean_dec(v_fst_662_);
v___x_665_ = lean_box(0);
v_isShared_666_ = v_isSharedCheck_677_;
goto v_resetjp_664_;
}
v_resetjp_664_:
{
if (lean_obj_tag(v_fst_663_) == 0)
{
lean_object* v_snd_667_; lean_object* v___x_668_; lean_object* v___x_670_; 
v_snd_667_ = lean_ctor_get(v___x_661_, 1);
lean_inc(v_snd_667_);
lean_dec_ref(v___x_661_);
v___x_668_ = lean_box(0);
if (v_isShared_666_ == 0)
{
lean_ctor_set(v___x_665_, 1, v_snd_667_);
lean_ctor_set(v___x_665_, 0, v___x_668_);
v___x_670_ = v___x_665_;
goto v_reusejp_669_;
}
else
{
lean_object* v_reuseFailAlloc_671_; 
v_reuseFailAlloc_671_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_671_, 0, v___x_668_);
lean_ctor_set(v_reuseFailAlloc_671_, 1, v_snd_667_);
v___x_670_ = v_reuseFailAlloc_671_;
goto v_reusejp_669_;
}
v_reusejp_669_:
{
return v___x_670_;
}
}
else
{
lean_object* v_snd_672_; lean_object* v_val_673_; lean_object* v___x_675_; 
v_snd_672_ = lean_ctor_get(v___x_661_, 1);
lean_inc(v_snd_672_);
lean_dec_ref(v___x_661_);
v_val_673_ = lean_ctor_get(v_fst_663_, 0);
lean_inc(v_val_673_);
lean_dec_ref_known(v_fst_663_, 1);
if (v_isShared_666_ == 0)
{
lean_ctor_set(v___x_665_, 1, v_snd_672_);
lean_ctor_set(v___x_665_, 0, v_val_673_);
v___x_675_ = v___x_665_;
goto v_reusejp_674_;
}
else
{
lean_object* v_reuseFailAlloc_676_; 
v_reuseFailAlloc_676_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_676_, 0, v_val_673_);
lean_ctor_set(v_reuseFailAlloc_676_, 1, v_snd_672_);
v___x_675_ = v_reuseFailAlloc_676_;
goto v_reusejp_674_;
}
v_reusejp_674_:
{
return v___x_675_;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_semantics_List_forIn_x27_loop___at___00Try_wild_spec__1(lean_object* v_size_679_, lean_object* v_as_680_, lean_object* v_as_x27_681_, lean_object* v_b_682_, lean_object* v_a_683_, lean_object* v___y_684_){
_start:
{
lean_object* v___x_685_; 
v___x_685_ = lp_semantics_List_forIn_x27_loop___at___00Try_wild_spec__1___redArg(v_size_679_, v_as_x27_681_, v_b_682_, v___y_684_);
return v___x_685_;
}
}
LEAN_EXPORT lean_object* lp_semantics_List_forIn_x27_loop___at___00Try_wild_spec__1___boxed(lean_object* v_size_686_, lean_object* v_as_687_, lean_object* v_as_x27_688_, lean_object* v_b_689_, lean_object* v_a_690_, lean_object* v___y_691_){
_start:
{
lean_object* v_res_692_; 
v_res_692_ = lp_semantics_List_forIn_x27_loop___at___00Try_wild_spec__1(v_size_686_, v_as_687_, v_as_x27_688_, v_b_689_, v_a_690_, v___y_691_);
lean_dec(v_as_x27_688_);
lean_dec(v_as_687_);
return v_res_692_;
}
}
LEAN_EXPORT lean_object* lp_semantics_List_filterTR_loop___at___00Try_histories_spec__0(lean_object* v_p_693_, lean_object* v_w_694_, lean_object* v_done_695_, lean_object* v_a_696_, lean_object* v_a_697_){
_start:
{
if (lean_obj_tag(v_a_696_) == 0)
{
lean_object* v___x_698_; 
lean_dec_ref(v_w_694_);
v___x_698_ = l_List_reverse___redArg(v_a_697_);
return v___x_698_;
}
else
{
lean_object* v_head_699_; lean_object* v_tail_700_; lean_object* v___x_702_; uint8_t v_isShared_703_; uint8_t v_isSharedCheck_710_; 
v_head_699_ = lean_ctor_get(v_a_696_, 0);
v_tail_700_ = lean_ctor_get(v_a_696_, 1);
v_isSharedCheck_710_ = !lean_is_exclusive(v_a_696_);
if (v_isSharedCheck_710_ == 0)
{
v___x_702_ = v_a_696_;
v_isShared_703_ = v_isSharedCheck_710_;
goto v_resetjp_701_;
}
else
{
lean_inc(v_tail_700_);
lean_inc(v_head_699_);
lean_dec(v_a_696_);
v___x_702_ = lean_box(0);
v_isShared_703_ = v_isSharedCheck_710_;
goto v_resetjp_701_;
}
v_resetjp_701_:
{
uint8_t v___x_704_; 
lean_inc(v_head_699_);
lean_inc_ref(v_w_694_);
v___x_704_ = lp_semantics_PS_mayStart(v_p_693_, v_w_694_, v_done_695_, v_head_699_);
if (v___x_704_ == 0)
{
lean_del_object(v___x_702_);
lean_dec(v_head_699_);
v_a_696_ = v_tail_700_;
goto _start;
}
else
{
lean_object* v___x_707_; 
if (v_isShared_703_ == 0)
{
lean_ctor_set(v___x_702_, 1, v_a_697_);
v___x_707_ = v___x_702_;
goto v_reusejp_706_;
}
else
{
lean_object* v_reuseFailAlloc_709_; 
v_reuseFailAlloc_709_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v_reuseFailAlloc_709_, 0, v_head_699_);
lean_ctor_set(v_reuseFailAlloc_709_, 1, v_a_697_);
v___x_707_ = v_reuseFailAlloc_709_;
goto v_reusejp_706_;
}
v_reusejp_706_:
{
v_a_696_ = v_tail_700_;
v_a_697_ = v___x_707_;
goto _start;
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_semantics_List_filterTR_loop___at___00Try_histories_spec__0___boxed(lean_object* v_p_711_, lean_object* v_w_712_, lean_object* v_done_713_, lean_object* v_a_714_, lean_object* v_a_715_){
_start:
{
lean_object* v_res_716_; 
v_res_716_ = lp_semantics_List_filterTR_loop___at___00Try_histories_spec__0(v_p_711_, v_w_712_, v_done_713_, v_a_714_, v_a_715_);
lean_dec(v_done_713_);
lean_dec(v_p_711_);
return v_res_716_;
}
}
LEAN_EXPORT lean_object* lp_semantics___private_Init_Data_List_Impl_0__List_flatMapTR_go___at___00Try_histories_spec__1(lean_object* v_done_719_, lean_object* v_p_720_, lean_object* v_w_721_, lean_object* v_a_722_, lean_object* v_a_723_){
_start:
{
if (lean_obj_tag(v_a_722_) == 0)
{
lean_object* v___x_724_; 
lean_dec_ref(v_w_721_);
lean_dec(v_done_719_);
v___x_724_ = lean_array_to_list(v_a_723_);
return v___x_724_;
}
else
{
lean_object* v_head_725_; lean_object* v_tail_726_; lean_object* v___x_728_; uint8_t v_isShared_729_; uint8_t v_isSharedCheck_736_; 
v_head_725_ = lean_ctor_get(v_a_722_, 0);
v_tail_726_ = lean_ctor_get(v_a_722_, 1);
v_isSharedCheck_736_ = !lean_is_exclusive(v_a_722_);
if (v_isSharedCheck_736_ == 0)
{
v___x_728_ = v_a_722_;
v_isShared_729_ = v_isSharedCheck_736_;
goto v_resetjp_727_;
}
else
{
lean_inc(v_tail_726_);
lean_inc(v_head_725_);
lean_dec(v_a_722_);
v___x_728_ = lean_box(0);
v_isShared_729_ = v_isSharedCheck_736_;
goto v_resetjp_727_;
}
v_resetjp_727_:
{
lean_object* v___x_731_; 
lean_inc(v_done_719_);
if (v_isShared_729_ == 0)
{
lean_ctor_set(v___x_728_, 1, v_done_719_);
v___x_731_ = v___x_728_;
goto v_reusejp_730_;
}
else
{
lean_object* v_reuseFailAlloc_735_; 
v_reuseFailAlloc_735_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v_reuseFailAlloc_735_, 0, v_head_725_);
lean_ctor_set(v_reuseFailAlloc_735_, 1, v_done_719_);
v___x_731_ = v_reuseFailAlloc_735_;
goto v_reusejp_730_;
}
v_reusejp_730_:
{
lean_object* v___x_732_; lean_object* v___x_733_; 
lean_inc_ref(v_w_721_);
v___x_732_ = lp_semantics_Try_histories(v_p_720_, v_w_721_, v___x_731_);
v___x_733_ = l_List_foldl___at___00Array_appendList_spec__0___redArg(v_a_723_, v___x_732_);
v_a_722_ = v_tail_726_;
v_a_723_ = v___x_733_;
goto _start;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_semantics_Try_histories(lean_object* v_p_737_, lean_object* v_w_738_, lean_object* v_done_739_){
_start:
{
lean_object* v___x_740_; lean_object* v___x_741_; lean_object* v___x_742_; lean_object* v___x_743_; lean_object* v___x_744_; lean_object* v___x_745_; lean_object* v___x_746_; 
v___x_740_ = l_List_lengthTR___redArg(v_p_737_);
v___x_741_ = l_List_range(v___x_740_);
v___x_742_ = lean_box(0);
lean_inc_ref(v_w_738_);
v___x_743_ = lp_semantics_List_filterTR_loop___at___00Try_histories_spec__0(v_p_737_, v_w_738_, v_done_739_, v___x_741_, v___x_742_);
v___x_744_ = ((lean_object*)(lp_semantics_Try_histories___closed__0));
lean_inc(v_done_739_);
v___x_745_ = lp_semantics___private_Init_Data_List_Impl_0__List_flatMapTR_go___at___00Try_histories_spec__1(v_done_739_, v_p_737_, v_w_738_, v___x_743_, v___x_744_);
v___x_746_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_746_, 0, v_done_739_);
lean_ctor_set(v___x_746_, 1, v___x_745_);
return v___x_746_;
}
}
LEAN_EXPORT lean_object* lp_semantics_Try_histories___boxed(lean_object* v_p_747_, lean_object* v_w_748_, lean_object* v_done_749_){
_start:
{
lean_object* v_res_750_; 
v_res_750_ = lp_semantics_Try_histories(v_p_747_, v_w_748_, v_done_749_);
lean_dec(v_p_747_);
return v_res_750_;
}
}
LEAN_EXPORT lean_object* lp_semantics___private_Init_Data_List_Impl_0__List_flatMapTR_go___at___00Try_histories_spec__1___boxed(lean_object* v_done_751_, lean_object* v_p_752_, lean_object* v_w_753_, lean_object* v_a_754_, lean_object* v_a_755_){
_start:
{
lean_object* v_res_756_; 
v_res_756_ = lp_semantics___private_Init_Data_List_Impl_0__List_flatMapTR_go___at___00Try_histories_spec__1(v_done_751_, v_p_752_, v_w_753_, v_a_754_, v_a_755_);
lean_dec(v_p_752_);
return v_res_756_;
}
}
LEAN_EXPORT uint8_t lp_semantics_instBEqOption_beq___at___00Try_check_spec__1(lean_object* v_x_757_, lean_object* v_x_758_){
_start:
{
if (lean_obj_tag(v_x_757_) == 0)
{
if (lean_obj_tag(v_x_758_) == 0)
{
uint8_t v___x_759_; 
v___x_759_ = 1;
return v___x_759_;
}
else
{
uint8_t v___x_760_; 
v___x_760_ = 0;
return v___x_760_;
}
}
else
{
if (lean_obj_tag(v_x_758_) == 0)
{
uint8_t v___x_761_; 
v___x_761_ = 0;
return v___x_761_;
}
else
{
lean_object* v_val_762_; lean_object* v_val_763_; uint8_t v___x_764_; 
v_val_762_ = lean_ctor_get(v_x_757_, 0);
v_val_763_ = lean_ctor_get(v_x_758_, 0);
v___x_764_ = lp_semantics_List_beq___at___00List_elem___at___00PS_derive_spec__4_spec__4(v_val_762_, v_val_763_);
return v___x_764_;
}
}
}
}
LEAN_EXPORT lean_object* lp_semantics_instBEqOption_beq___at___00Try_check_spec__1___boxed(lean_object* v_x_765_, lean_object* v_x_766_){
_start:
{
uint8_t v_res_767_; lean_object* v_r_768_; 
v_res_767_ = lp_semantics_instBEqOption_beq___at___00Try_check_spec__1(v_x_765_, v_x_766_);
lean_dec(v_x_766_);
lean_dec(v_x_765_);
v_r_768_ = lean_box(v_res_767_);
return v_r_768_;
}
}
LEAN_EXPORT lean_object* lp_semantics_List_forIn_x27_loop___at___00Try_check_spec__2___redArg(lean_object* v_p_769_, lean_object* v_a_770_, lean_object* v_a_771_, lean_object* v_told_772_, lean_object* v_as_x27_773_, lean_object* v_b_774_){
_start:
{
if (lean_obj_tag(v_as_x27_773_) == 0)
{
lean_dec(v_a_771_);
lean_dec_ref(v_a_770_);
return v_b_774_;
}
else
{
lean_object* v_head_775_; lean_object* v_tail_776_; lean_object* v_snd_777_; lean_object* v___x_779_; uint8_t v_isShared_780_; uint8_t v_isSharedCheck_808_; 
v_head_775_ = lean_ctor_get(v_as_x27_773_, 0);
v_tail_776_ = lean_ctor_get(v_as_x27_773_, 1);
v_snd_777_ = lean_ctor_get(v_b_774_, 1);
v_isSharedCheck_808_ = !lean_is_exclusive(v_b_774_);
if (v_isSharedCheck_808_ == 0)
{
lean_object* v_unused_809_; 
v_unused_809_ = lean_ctor_get(v_b_774_, 0);
lean_dec(v_unused_809_);
v___x_779_ = v_b_774_;
v_isShared_780_ = v_isSharedCheck_808_;
goto v_resetjp_778_;
}
else
{
lean_inc(v_snd_777_);
lean_dec(v_b_774_);
v___x_779_ = lean_box(0);
v_isShared_780_ = v_isSharedCheck_808_;
goto v_resetjp_778_;
}
v_resetjp_778_:
{
lean_object* v___x_781_; uint8_t v___x_782_; 
v___x_781_ = lean_box(0);
lean_inc(v_head_775_);
lean_inc_ref(v_a_770_);
v___x_782_ = lp_semantics_PS_mayStart(v_p_769_, v_a_770_, v_a_771_, v_head_775_);
if (v___x_782_ == 0)
{
lean_object* v___x_784_; 
if (v_isShared_780_ == 0)
{
lean_ctor_set(v___x_779_, 0, v___x_781_);
v___x_784_ = v___x_779_;
goto v_reusejp_783_;
}
else
{
lean_object* v_reuseFailAlloc_786_; 
v_reuseFailAlloc_786_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_786_, 0, v___x_781_);
lean_ctor_set(v_reuseFailAlloc_786_, 1, v_snd_777_);
v___x_784_ = v_reuseFailAlloc_786_;
goto v_reusejp_783_;
}
v_reusejp_783_:
{
v_as_x27_773_ = v_tail_776_;
v_b_774_ = v___x_784_;
goto _start;
}
}
else
{
lean_object* v___x_787_; lean_object* v___x_788_; lean_object* v___y_790_; lean_object* v___x_805_; 
v___x_787_ = lean_unsigned_to_nat(1u);
v___x_788_ = lean_nat_add(v_snd_777_, v___x_787_);
lean_dec(v_snd_777_);
lean_inc(v_head_775_);
v___x_805_ = l_List_get_x3fInternal___redArg(v_told_772_, v_head_775_);
if (lean_obj_tag(v___x_805_) == 0)
{
v___y_790_ = v___x_781_;
goto v___jp_789_;
}
else
{
lean_object* v_val_806_; lean_object* v___x_807_; 
v_val_806_ = lean_ctor_get(v___x_805_, 0);
lean_inc(v_val_806_);
lean_dec_ref_known(v___x_805_, 1);
v___x_807_ = lp_semantics_PS_Told_read(v_a_771_, v_val_806_);
v___y_790_ = v___x_807_;
goto v___jp_789_;
}
v___jp_789_:
{
lean_object* v___x_791_; lean_object* v___x_792_; uint8_t v___x_793_; 
lean_inc(v_a_771_);
v___x_791_ = lp_semantics_PS_ending(v_p_769_, v_a_771_);
v___x_792_ = lp_semantics_PS_Ending_order(v___x_791_);
lean_dec_ref(v___x_791_);
v___x_793_ = lp_semantics_instBEqOption_beq___at___00Try_check_spec__1(v___y_790_, v___x_792_);
lean_dec(v___x_792_);
lean_dec(v___y_790_);
if (v___x_793_ == 0)
{
lean_object* v___x_795_; 
lean_dec_ref(v_a_770_);
lean_inc(v_head_775_);
if (v_isShared_780_ == 0)
{
lean_ctor_set(v___x_779_, 1, v_a_771_);
lean_ctor_set(v___x_779_, 0, v_head_775_);
v___x_795_ = v___x_779_;
goto v_reusejp_794_;
}
else
{
lean_object* v_reuseFailAlloc_800_; 
v_reuseFailAlloc_800_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_800_, 0, v_head_775_);
lean_ctor_set(v_reuseFailAlloc_800_, 1, v_a_771_);
v___x_795_ = v_reuseFailAlloc_800_;
goto v_reusejp_794_;
}
v_reusejp_794_:
{
lean_object* v___x_796_; lean_object* v___x_797_; lean_object* v___x_798_; lean_object* v___x_799_; 
v___x_796_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_796_, 0, v___x_795_);
lean_inc(v___x_788_);
v___x_797_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_797_, 0, v___x_788_);
lean_ctor_set(v___x_797_, 1, v___x_796_);
v___x_798_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_798_, 0, v___x_797_);
v___x_799_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_799_, 0, v___x_798_);
lean_ctor_set(v___x_799_, 1, v___x_788_);
return v___x_799_;
}
}
else
{
lean_object* v___x_802_; 
if (v_isShared_780_ == 0)
{
lean_ctor_set(v___x_779_, 1, v___x_788_);
lean_ctor_set(v___x_779_, 0, v___x_781_);
v___x_802_ = v___x_779_;
goto v_reusejp_801_;
}
else
{
lean_object* v_reuseFailAlloc_804_; 
v_reuseFailAlloc_804_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_804_, 0, v___x_781_);
lean_ctor_set(v_reuseFailAlloc_804_, 1, v___x_788_);
v___x_802_ = v_reuseFailAlloc_804_;
goto v_reusejp_801_;
}
v_reusejp_801_:
{
v_as_x27_773_ = v_tail_776_;
v_b_774_ = v___x_802_;
goto _start;
}
}
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_semantics_List_forIn_x27_loop___at___00Try_check_spec__2___redArg___boxed(lean_object* v_p_810_, lean_object* v_a_811_, lean_object* v_a_812_, lean_object* v_told_813_, lean_object* v_as_x27_814_, lean_object* v_b_815_){
_start:
{
lean_object* v_res_816_; 
v_res_816_ = lp_semantics_List_forIn_x27_loop___at___00Try_check_spec__2___redArg(v_p_810_, v_a_811_, v_a_812_, v_told_813_, v_as_x27_814_, v_b_815_);
lean_dec(v_as_x27_814_);
lean_dec(v_told_813_);
lean_dec(v_p_810_);
return v_res_816_;
}
}
LEAN_EXPORT lean_object* lp_semantics_List_forIn_x27_loop___at___00Try_check_spec__3___redArg(lean_object* v_p_817_, lean_object* v_a_818_, lean_object* v_told_819_, lean_object* v___x_820_, lean_object* v_as_x27_821_, lean_object* v_b_822_){
_start:
{
if (lean_obj_tag(v_as_x27_821_) == 0)
{
lean_dec_ref(v_a_818_);
return v_b_822_;
}
else
{
lean_object* v_head_823_; lean_object* v_tail_824_; lean_object* v_snd_825_; lean_object* v___x_827_; uint8_t v_isShared_828_; uint8_t v_isSharedCheck_854_; 
v_head_823_ = lean_ctor_get(v_as_x27_821_, 0);
v_tail_824_ = lean_ctor_get(v_as_x27_821_, 1);
v_snd_825_ = lean_ctor_get(v_b_822_, 1);
v_isSharedCheck_854_ = !lean_is_exclusive(v_b_822_);
if (v_isSharedCheck_854_ == 0)
{
lean_object* v_unused_855_; 
v_unused_855_ = lean_ctor_get(v_b_822_, 0);
lean_dec(v_unused_855_);
v___x_827_ = v_b_822_;
v_isShared_828_ = v_isSharedCheck_854_;
goto v_resetjp_826_;
}
else
{
lean_inc(v_snd_825_);
lean_dec(v_b_822_);
v___x_827_ = lean_box(0);
v_isShared_828_ = v_isSharedCheck_854_;
goto v_resetjp_826_;
}
v_resetjp_826_:
{
lean_object* v___x_829_; lean_object* v___x_831_; 
v___x_829_ = lean_box(0);
if (v_isShared_828_ == 0)
{
lean_ctor_set(v___x_827_, 0, v___x_829_);
v___x_831_ = v___x_827_;
goto v_reusejp_830_;
}
else
{
lean_object* v_reuseFailAlloc_853_; 
v_reuseFailAlloc_853_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_853_, 0, v___x_829_);
lean_ctor_set(v_reuseFailAlloc_853_, 1, v_snd_825_);
v___x_831_ = v_reuseFailAlloc_853_;
goto v_reusejp_830_;
}
v_reusejp_830_:
{
lean_object* v___x_832_; lean_object* v_fst_833_; 
lean_inc(v_head_823_);
lean_inc_ref(v_a_818_);
v___x_832_ = lp_semantics_List_forIn_x27_loop___at___00Try_check_spec__2___redArg(v_p_817_, v_a_818_, v_head_823_, v_told_819_, v___x_820_, v___x_831_);
v_fst_833_ = lean_ctor_get(v___x_832_, 0);
if (lean_obj_tag(v_fst_833_) == 0)
{
lean_object* v_snd_834_; lean_object* v___x_836_; uint8_t v_isShared_837_; uint8_t v_isSharedCheck_842_; 
v_snd_834_ = lean_ctor_get(v___x_832_, 1);
v_isSharedCheck_842_ = !lean_is_exclusive(v___x_832_);
if (v_isSharedCheck_842_ == 0)
{
lean_object* v_unused_843_; 
v_unused_843_ = lean_ctor_get(v___x_832_, 0);
lean_dec(v_unused_843_);
v___x_836_ = v___x_832_;
v_isShared_837_ = v_isSharedCheck_842_;
goto v_resetjp_835_;
}
else
{
lean_inc(v_snd_834_);
lean_dec(v___x_832_);
v___x_836_ = lean_box(0);
v_isShared_837_ = v_isSharedCheck_842_;
goto v_resetjp_835_;
}
v_resetjp_835_:
{
lean_object* v___x_839_; 
if (v_isShared_837_ == 0)
{
lean_ctor_set(v___x_836_, 0, v___x_829_);
v___x_839_ = v___x_836_;
goto v_reusejp_838_;
}
else
{
lean_object* v_reuseFailAlloc_841_; 
v_reuseFailAlloc_841_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_841_, 0, v___x_829_);
lean_ctor_set(v_reuseFailAlloc_841_, 1, v_snd_834_);
v___x_839_ = v_reuseFailAlloc_841_;
goto v_reusejp_838_;
}
v_reusejp_838_:
{
v_as_x27_821_ = v_tail_824_;
v_b_822_ = v___x_839_;
goto _start;
}
}
}
else
{
lean_object* v_snd_844_; lean_object* v___x_846_; uint8_t v_isShared_847_; uint8_t v_isSharedCheck_851_; 
lean_inc_ref(v_fst_833_);
lean_dec_ref(v_a_818_);
v_snd_844_ = lean_ctor_get(v___x_832_, 1);
v_isSharedCheck_851_ = !lean_is_exclusive(v___x_832_);
if (v_isSharedCheck_851_ == 0)
{
lean_object* v_unused_852_; 
v_unused_852_ = lean_ctor_get(v___x_832_, 0);
lean_dec(v_unused_852_);
v___x_846_ = v___x_832_;
v_isShared_847_ = v_isSharedCheck_851_;
goto v_resetjp_845_;
}
else
{
lean_inc(v_snd_844_);
lean_dec(v___x_832_);
v___x_846_ = lean_box(0);
v_isShared_847_ = v_isSharedCheck_851_;
goto v_resetjp_845_;
}
v_resetjp_845_:
{
lean_object* v___x_849_; 
if (v_isShared_847_ == 0)
{
v___x_849_ = v___x_846_;
goto v_reusejp_848_;
}
else
{
lean_object* v_reuseFailAlloc_850_; 
v_reuseFailAlloc_850_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_850_, 0, v_fst_833_);
lean_ctor_set(v_reuseFailAlloc_850_, 1, v_snd_844_);
v___x_849_ = v_reuseFailAlloc_850_;
goto v_reusejp_848_;
}
v_reusejp_848_:
{
return v___x_849_;
}
}
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_semantics_List_forIn_x27_loop___at___00Try_check_spec__3___redArg___boxed(lean_object* v_p_856_, lean_object* v_a_857_, lean_object* v_told_858_, lean_object* v___x_859_, lean_object* v_as_x27_860_, lean_object* v_b_861_){
_start:
{
lean_object* v_res_862_; 
v_res_862_ = lp_semantics_List_forIn_x27_loop___at___00Try_check_spec__3___redArg(v_p_856_, v_a_857_, v_told_858_, v___x_859_, v_as_x27_860_, v_b_861_);
lean_dec(v_as_x27_860_);
lean_dec(v___x_859_);
lean_dec(v_told_858_);
lean_dec(v_p_856_);
return v_res_862_;
}
}
LEAN_EXPORT lean_object* lp_semantics_List_forIn_x27_loop___at___00Try_check_spec__4___redArg(lean_object* v_p_863_, lean_object* v_told_864_, lean_object* v___x_865_, lean_object* v_as_x27_866_, lean_object* v_b_867_){
_start:
{
if (lean_obj_tag(v_as_x27_866_) == 0)
{
return v_b_867_;
}
else
{
lean_object* v_head_868_; lean_object* v_tail_869_; lean_object* v_snd_870_; lean_object* v___x_872_; uint8_t v_isShared_873_; uint8_t v_isSharedCheck_901_; 
v_head_868_ = lean_ctor_get(v_as_x27_866_, 0);
v_tail_869_ = lean_ctor_get(v_as_x27_866_, 1);
v_snd_870_ = lean_ctor_get(v_b_867_, 1);
v_isSharedCheck_901_ = !lean_is_exclusive(v_b_867_);
if (v_isSharedCheck_901_ == 0)
{
lean_object* v_unused_902_; 
v_unused_902_ = lean_ctor_get(v_b_867_, 0);
lean_dec(v_unused_902_);
v___x_872_ = v_b_867_;
v_isShared_873_ = v_isSharedCheck_901_;
goto v_resetjp_871_;
}
else
{
lean_inc(v_snd_870_);
lean_dec(v_b_867_);
v___x_872_ = lean_box(0);
v_isShared_873_ = v_isSharedCheck_901_;
goto v_resetjp_871_;
}
v_resetjp_871_:
{
lean_object* v___x_874_; lean_object* v___x_875_; lean_object* v___x_876_; lean_object* v___x_878_; 
v___x_874_ = lean_box(0);
v___x_875_ = lean_box(0);
lean_inc(v_head_868_);
v___x_876_ = lp_semantics_Try_histories(v_p_863_, v_head_868_, v___x_875_);
if (v_isShared_873_ == 0)
{
lean_ctor_set(v___x_872_, 0, v___x_874_);
v___x_878_ = v___x_872_;
goto v_reusejp_877_;
}
else
{
lean_object* v_reuseFailAlloc_900_; 
v_reuseFailAlloc_900_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_900_, 0, v___x_874_);
lean_ctor_set(v_reuseFailAlloc_900_, 1, v_snd_870_);
v___x_878_ = v_reuseFailAlloc_900_;
goto v_reusejp_877_;
}
v_reusejp_877_:
{
lean_object* v___x_879_; lean_object* v_fst_880_; 
lean_inc(v_head_868_);
v___x_879_ = lp_semantics_List_forIn_x27_loop___at___00Try_check_spec__3___redArg(v_p_863_, v_head_868_, v_told_864_, v___x_865_, v___x_876_, v___x_878_);
lean_dec(v___x_876_);
v_fst_880_ = lean_ctor_get(v___x_879_, 0);
if (lean_obj_tag(v_fst_880_) == 0)
{
lean_object* v_snd_881_; lean_object* v___x_883_; uint8_t v_isShared_884_; uint8_t v_isSharedCheck_889_; 
v_snd_881_ = lean_ctor_get(v___x_879_, 1);
v_isSharedCheck_889_ = !lean_is_exclusive(v___x_879_);
if (v_isSharedCheck_889_ == 0)
{
lean_object* v_unused_890_; 
v_unused_890_ = lean_ctor_get(v___x_879_, 0);
lean_dec(v_unused_890_);
v___x_883_ = v___x_879_;
v_isShared_884_ = v_isSharedCheck_889_;
goto v_resetjp_882_;
}
else
{
lean_inc(v_snd_881_);
lean_dec(v___x_879_);
v___x_883_ = lean_box(0);
v_isShared_884_ = v_isSharedCheck_889_;
goto v_resetjp_882_;
}
v_resetjp_882_:
{
lean_object* v___x_886_; 
if (v_isShared_884_ == 0)
{
lean_ctor_set(v___x_883_, 0, v___x_874_);
v___x_886_ = v___x_883_;
goto v_reusejp_885_;
}
else
{
lean_object* v_reuseFailAlloc_888_; 
v_reuseFailAlloc_888_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_888_, 0, v___x_874_);
lean_ctor_set(v_reuseFailAlloc_888_, 1, v_snd_881_);
v___x_886_ = v_reuseFailAlloc_888_;
goto v_reusejp_885_;
}
v_reusejp_885_:
{
v_as_x27_866_ = v_tail_869_;
v_b_867_ = v___x_886_;
goto _start;
}
}
}
else
{
lean_object* v_snd_891_; lean_object* v___x_893_; uint8_t v_isShared_894_; uint8_t v_isSharedCheck_898_; 
lean_inc_ref(v_fst_880_);
v_snd_891_ = lean_ctor_get(v___x_879_, 1);
v_isSharedCheck_898_ = !lean_is_exclusive(v___x_879_);
if (v_isSharedCheck_898_ == 0)
{
lean_object* v_unused_899_; 
v_unused_899_ = lean_ctor_get(v___x_879_, 0);
lean_dec(v_unused_899_);
v___x_893_ = v___x_879_;
v_isShared_894_ = v_isSharedCheck_898_;
goto v_resetjp_892_;
}
else
{
lean_inc(v_snd_891_);
lean_dec(v___x_879_);
v___x_893_ = lean_box(0);
v_isShared_894_ = v_isSharedCheck_898_;
goto v_resetjp_892_;
}
v_resetjp_892_:
{
lean_object* v___x_896_; 
if (v_isShared_894_ == 0)
{
v___x_896_ = v___x_893_;
goto v_reusejp_895_;
}
else
{
lean_object* v_reuseFailAlloc_897_; 
v_reuseFailAlloc_897_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_897_, 0, v_fst_880_);
lean_ctor_set(v_reuseFailAlloc_897_, 1, v_snd_891_);
v___x_896_ = v_reuseFailAlloc_897_;
goto v_reusejp_895_;
}
v_reusejp_895_:
{
return v___x_896_;
}
}
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_semantics_List_forIn_x27_loop___at___00Try_check_spec__4___redArg___boxed(lean_object* v_p_903_, lean_object* v_told_904_, lean_object* v___x_905_, lean_object* v_as_x27_906_, lean_object* v_b_907_){
_start:
{
lean_object* v_res_908_; 
v_res_908_ = lp_semantics_List_forIn_x27_loop___at___00Try_check_spec__4___redArg(v_p_903_, v_told_904_, v___x_905_, v_as_x27_906_, v_b_907_);
lean_dec(v_as_x27_906_);
lean_dec(v___x_905_);
lean_dec(v_told_904_);
lean_dec(v_p_903_);
return v_res_908_;
}
}
LEAN_EXPORT lean_object* lp_semantics_List_mapTR_loop___at___00Try_check_spec__0(lean_object* v___x_909_, lean_object* v_a_910_, lean_object* v_a_911_){
_start:
{
if (lean_obj_tag(v_a_910_) == 0)
{
lean_object* v___x_912_; 
lean_dec_ref(v___x_909_);
v___x_912_ = l_List_reverse___redArg(v_a_911_);
return v___x_912_;
}
else
{
lean_object* v_head_913_; lean_object* v_tail_914_; lean_object* v___x_916_; uint8_t v_isShared_917_; uint8_t v_isSharedCheck_923_; 
v_head_913_ = lean_ctor_get(v_a_910_, 0);
v_tail_914_ = lean_ctor_get(v_a_910_, 1);
v_isSharedCheck_923_ = !lean_is_exclusive(v_a_910_);
if (v_isSharedCheck_923_ == 0)
{
v___x_916_ = v_a_910_;
v_isShared_917_ = v_isSharedCheck_923_;
goto v_resetjp_915_;
}
else
{
lean_inc(v_tail_914_);
lean_inc(v_head_913_);
lean_dec(v_a_910_);
v___x_916_ = lean_box(0);
v_isShared_917_ = v_isSharedCheck_923_;
goto v_resetjp_915_;
}
v_resetjp_915_:
{
lean_object* v___x_918_; lean_object* v___x_920_; 
lean_inc_ref(v___x_909_);
v___x_918_ = lean_apply_1(v___x_909_, v_head_913_);
if (v_isShared_917_ == 0)
{
lean_ctor_set(v___x_916_, 1, v_a_911_);
lean_ctor_set(v___x_916_, 0, v___x_918_);
v___x_920_ = v___x_916_;
goto v_reusejp_919_;
}
else
{
lean_object* v_reuseFailAlloc_922_; 
v_reuseFailAlloc_922_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v_reuseFailAlloc_922_, 0, v___x_918_);
lean_ctor_set(v_reuseFailAlloc_922_, 1, v_a_911_);
v___x_920_ = v_reuseFailAlloc_922_;
goto v_reusejp_919_;
}
v_reusejp_919_:
{
v_a_910_ = v_tail_914_;
v_a_911_ = v___x_920_;
goto _start;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_semantics_Try_check(lean_object* v_derive_927_, lean_object* v_p_928_){
_start:
{
lean_object* v___x_929_; lean_object* v___x_930_; lean_object* v___x_931_; lean_object* v___x_932_; lean_object* v_told_933_; lean_object* v___x_934_; lean_object* v___x_935_; lean_object* v___x_936_; lean_object* v___x_937_; lean_object* v_fst_938_; 
lean_inc(v_p_928_);
v___x_929_ = lean_apply_1(v_derive_927_, v_p_928_);
v___x_930_ = l_List_lengthTR___redArg(v_p_928_);
v___x_931_ = l_List_range(v___x_930_);
v___x_932_ = lean_box(0);
lean_inc(v___x_931_);
v_told_933_ = lp_semantics_List_mapTR_loop___at___00Try_check_spec__0(v___x_929_, v___x_931_, v___x_932_);
v___x_934_ = lp_semantics_Try_worlds;
v___x_935_ = lean_box(0);
v___x_936_ = ((lean_object*)(lp_semantics_Try_check___closed__0));
v___x_937_ = lp_semantics_List_forIn_x27_loop___at___00Try_check_spec__4___redArg(v_p_928_, v_told_933_, v___x_931_, v___x_934_, v___x_936_);
lean_dec(v___x_931_);
lean_dec(v_told_933_);
lean_dec(v_p_928_);
v_fst_938_ = lean_ctor_get(v___x_937_, 0);
if (lean_obj_tag(v_fst_938_) == 0)
{
lean_object* v_snd_939_; lean_object* v___x_941_; uint8_t v_isShared_942_; uint8_t v_isSharedCheck_946_; 
v_snd_939_ = lean_ctor_get(v___x_937_, 1);
v_isSharedCheck_946_ = !lean_is_exclusive(v___x_937_);
if (v_isSharedCheck_946_ == 0)
{
lean_object* v_unused_947_; 
v_unused_947_ = lean_ctor_get(v___x_937_, 0);
lean_dec(v_unused_947_);
v___x_941_ = v___x_937_;
v_isShared_942_ = v_isSharedCheck_946_;
goto v_resetjp_940_;
}
else
{
lean_inc(v_snd_939_);
lean_dec(v___x_937_);
v___x_941_ = lean_box(0);
v_isShared_942_ = v_isSharedCheck_946_;
goto v_resetjp_940_;
}
v_resetjp_940_:
{
lean_object* v___x_944_; 
if (v_isShared_942_ == 0)
{
lean_ctor_set(v___x_941_, 1, v___x_935_);
lean_ctor_set(v___x_941_, 0, v_snd_939_);
v___x_944_ = v___x_941_;
goto v_reusejp_943_;
}
else
{
lean_object* v_reuseFailAlloc_945_; 
v_reuseFailAlloc_945_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_945_, 0, v_snd_939_);
lean_ctor_set(v_reuseFailAlloc_945_, 1, v___x_935_);
v___x_944_ = v_reuseFailAlloc_945_;
goto v_reusejp_943_;
}
v_reusejp_943_:
{
return v___x_944_;
}
}
}
else
{
lean_object* v_val_948_; 
lean_inc_ref(v_fst_938_);
lean_dec_ref(v___x_937_);
v_val_948_ = lean_ctor_get(v_fst_938_, 0);
lean_inc(v_val_948_);
lean_dec_ref_known(v_fst_938_, 1);
return v_val_948_;
}
}
}
LEAN_EXPORT lean_object* lp_semantics_List_forIn_x27_loop___at___00Try_check_spec__2(lean_object* v_p_949_, lean_object* v_a_950_, lean_object* v_a_951_, lean_object* v_told_952_, lean_object* v_as_953_, lean_object* v_as_x27_954_, lean_object* v_b_955_, lean_object* v_a_956_){
_start:
{
lean_object* v___x_957_; 
v___x_957_ = lp_semantics_List_forIn_x27_loop___at___00Try_check_spec__2___redArg(v_p_949_, v_a_950_, v_a_951_, v_told_952_, v_as_x27_954_, v_b_955_);
return v___x_957_;
}
}
LEAN_EXPORT lean_object* lp_semantics_List_forIn_x27_loop___at___00Try_check_spec__2___boxed(lean_object* v_p_958_, lean_object* v_a_959_, lean_object* v_a_960_, lean_object* v_told_961_, lean_object* v_as_962_, lean_object* v_as_x27_963_, lean_object* v_b_964_, lean_object* v_a_965_){
_start:
{
lean_object* v_res_966_; 
v_res_966_ = lp_semantics_List_forIn_x27_loop___at___00Try_check_spec__2(v_p_958_, v_a_959_, v_a_960_, v_told_961_, v_as_962_, v_as_x27_963_, v_b_964_, v_a_965_);
lean_dec(v_as_x27_963_);
lean_dec(v_as_962_);
lean_dec(v_told_961_);
lean_dec(v_p_958_);
return v_res_966_;
}
}
LEAN_EXPORT lean_object* lp_semantics_List_forIn_x27_loop___at___00Try_check_spec__3(lean_object* v_p_967_, lean_object* v_a_968_, lean_object* v_told_969_, lean_object* v___x_970_, lean_object* v_as_971_, lean_object* v_as_x27_972_, lean_object* v_b_973_, lean_object* v_a_974_){
_start:
{
lean_object* v___x_975_; 
v___x_975_ = lp_semantics_List_forIn_x27_loop___at___00Try_check_spec__3___redArg(v_p_967_, v_a_968_, v_told_969_, v___x_970_, v_as_x27_972_, v_b_973_);
return v___x_975_;
}
}
LEAN_EXPORT lean_object* lp_semantics_List_forIn_x27_loop___at___00Try_check_spec__3___boxed(lean_object* v_p_976_, lean_object* v_a_977_, lean_object* v_told_978_, lean_object* v___x_979_, lean_object* v_as_980_, lean_object* v_as_x27_981_, lean_object* v_b_982_, lean_object* v_a_983_){
_start:
{
lean_object* v_res_984_; 
v_res_984_ = lp_semantics_List_forIn_x27_loop___at___00Try_check_spec__3(v_p_976_, v_a_977_, v_told_978_, v___x_979_, v_as_980_, v_as_x27_981_, v_b_982_, v_a_983_);
lean_dec(v_as_x27_981_);
lean_dec(v_as_980_);
lean_dec(v___x_979_);
lean_dec(v_told_978_);
lean_dec(v_p_976_);
return v_res_984_;
}
}
LEAN_EXPORT lean_object* lp_semantics_List_forIn_x27_loop___at___00Try_check_spec__4(lean_object* v_p_985_, lean_object* v_told_986_, lean_object* v___x_987_, lean_object* v_as_988_, lean_object* v_as_x27_989_, lean_object* v_b_990_, lean_object* v_a_991_){
_start:
{
lean_object* v___x_992_; 
v___x_992_ = lp_semantics_List_forIn_x27_loop___at___00Try_check_spec__4___redArg(v_p_985_, v_told_986_, v___x_987_, v_as_x27_989_, v_b_990_);
return v___x_992_;
}
}
LEAN_EXPORT lean_object* lp_semantics_List_forIn_x27_loop___at___00Try_check_spec__4___boxed(lean_object* v_p_993_, lean_object* v_told_994_, lean_object* v___x_995_, lean_object* v_as_996_, lean_object* v_as_x27_997_, lean_object* v_b_998_, lean_object* v_a_999_){
_start:
{
lean_object* v_res_1000_; 
v_res_1000_ = lp_semantics_List_forIn_x27_loop___at___00Try_check_spec__4(v_p_993_, v_told_994_, v___x_995_, v_as_996_, v_as_x27_997_, v_b_998_, v_a_999_);
lean_dec(v_as_x27_997_);
lean_dec(v_as_996_);
lean_dec(v___x_995_);
lean_dec(v_told_994_);
lean_dec(v_p_993_);
return v_res_1000_;
}
}
LEAN_EXPORT lean_object* lp_semantics_List_mapTR_loop___at___00Try_deriveWrongly_spec__0(lean_object* v_a_1001_, lean_object* v_a_1002_){
_start:
{
if (lean_obj_tag(v_a_1001_) == 0)
{
lean_object* v___x_1003_; 
v___x_1003_ = l_List_reverse___redArg(v_a_1002_);
return v___x_1003_;
}
else
{
lean_object* v_head_1004_; lean_object* v_tail_1005_; lean_object* v___x_1007_; uint8_t v_isShared_1008_; uint8_t v_isSharedCheck_1017_; 
v_head_1004_ = lean_ctor_get(v_a_1001_, 0);
v_tail_1005_ = lean_ctor_get(v_a_1001_, 1);
v_isSharedCheck_1017_ = !lean_is_exclusive(v_a_1001_);
if (v_isSharedCheck_1017_ == 0)
{
v___x_1007_ = v_a_1001_;
v_isShared_1008_ = v_isSharedCheck_1017_;
goto v_resetjp_1006_;
}
else
{
lean_inc(v_tail_1005_);
lean_inc(v_head_1004_);
lean_dec(v_a_1001_);
v___x_1007_ = lean_box(0);
v_isShared_1008_ = v_isSharedCheck_1017_;
goto v_resetjp_1006_;
}
v_resetjp_1006_:
{
lean_object* v___x_1009_; lean_object* v___x_1010_; lean_object* v___x_1011_; lean_object* v___x_1012_; lean_object* v___x_1014_; 
v___x_1009_ = l_List_lengthTR___redArg(v_head_1004_);
v___x_1010_ = lean_unsigned_to_nat(1u);
v___x_1011_ = lean_nat_sub(v___x_1009_, v___x_1010_);
lean_dec(v___x_1009_);
v___x_1012_ = l_List_drop___redArg(v___x_1011_, v_head_1004_);
lean_dec(v_head_1004_);
if (v_isShared_1008_ == 0)
{
lean_ctor_set(v___x_1007_, 1, v_a_1002_);
lean_ctor_set(v___x_1007_, 0, v___x_1012_);
v___x_1014_ = v___x_1007_;
goto v_reusejp_1013_;
}
else
{
lean_object* v_reuseFailAlloc_1016_; 
v_reuseFailAlloc_1016_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v_reuseFailAlloc_1016_, 0, v___x_1012_);
lean_ctor_set(v_reuseFailAlloc_1016_, 1, v_a_1002_);
v___x_1014_ = v_reuseFailAlloc_1016_;
goto v_reusejp_1013_;
}
v_reusejp_1013_:
{
v_a_1001_ = v_tail_1005_;
v_a_1002_ = v___x_1014_;
goto _start;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_semantics_List_mapTR_loop___at___00Try_deriveWrongly_spec__1(lean_object* v_a_1018_, lean_object* v_a_1019_){
_start:
{
if (lean_obj_tag(v_a_1018_) == 0)
{
lean_object* v___x_1020_; 
v___x_1020_ = l_List_reverse___redArg(v_a_1019_);
return v___x_1020_;
}
else
{
lean_object* v_head_1021_; lean_object* v_tail_1022_; lean_object* v___x_1024_; uint8_t v_isShared_1025_; uint8_t v_isSharedCheck_1042_; 
v_head_1021_ = lean_ctor_get(v_a_1018_, 0);
v_tail_1022_ = lean_ctor_get(v_a_1018_, 1);
v_isSharedCheck_1042_ = !lean_is_exclusive(v_a_1018_);
if (v_isSharedCheck_1042_ == 0)
{
v___x_1024_ = v_a_1018_;
v_isShared_1025_ = v_isSharedCheck_1042_;
goto v_resetjp_1023_;
}
else
{
lean_inc(v_tail_1022_);
lean_inc(v_head_1021_);
lean_dec(v_a_1018_);
v___x_1024_ = lean_box(0);
v_isShared_1025_ = v_isSharedCheck_1042_;
goto v_resetjp_1023_;
}
v_resetjp_1023_:
{
lean_object* v_step_1026_; uint8_t v_certain_1027_; lean_object* v_goneWith_1028_; lean_object* v___x_1030_; uint8_t v_isShared_1031_; uint8_t v_isSharedCheck_1041_; 
v_step_1026_ = lean_ctor_get(v_head_1021_, 0);
v_certain_1027_ = lean_ctor_get_uint8(v_head_1021_, sizeof(void*)*2);
v_goneWith_1028_ = lean_ctor_get(v_head_1021_, 1);
v_isSharedCheck_1041_ = !lean_is_exclusive(v_head_1021_);
if (v_isSharedCheck_1041_ == 0)
{
v___x_1030_ = v_head_1021_;
v_isShared_1031_ = v_isSharedCheck_1041_;
goto v_resetjp_1029_;
}
else
{
lean_inc(v_goneWith_1028_);
lean_inc(v_step_1026_);
lean_dec(v_head_1021_);
v___x_1030_ = lean_box(0);
v_isShared_1031_ = v_isSharedCheck_1041_;
goto v_resetjp_1029_;
}
v_resetjp_1029_:
{
lean_object* v___x_1032_; lean_object* v___x_1033_; lean_object* v___x_1035_; 
v___x_1032_ = lean_box(0);
v___x_1033_ = lp_semantics_List_mapTR_loop___at___00Try_deriveWrongly_spec__0(v_goneWith_1028_, v___x_1032_);
if (v_isShared_1031_ == 0)
{
lean_ctor_set(v___x_1030_, 1, v___x_1033_);
v___x_1035_ = v___x_1030_;
goto v_reusejp_1034_;
}
else
{
lean_object* v_reuseFailAlloc_1040_; 
v_reuseFailAlloc_1040_ = lean_alloc_ctor(0, 2, 1);
lean_ctor_set(v_reuseFailAlloc_1040_, 0, v_step_1026_);
lean_ctor_set(v_reuseFailAlloc_1040_, 1, v___x_1033_);
lean_ctor_set_uint8(v_reuseFailAlloc_1040_, sizeof(void*)*2, v_certain_1027_);
v___x_1035_ = v_reuseFailAlloc_1040_;
goto v_reusejp_1034_;
}
v_reusejp_1034_:
{
lean_object* v___x_1037_; 
if (v_isShared_1025_ == 0)
{
lean_ctor_set(v___x_1024_, 1, v_a_1019_);
lean_ctor_set(v___x_1024_, 0, v___x_1035_);
v___x_1037_ = v___x_1024_;
goto v_reusejp_1036_;
}
else
{
lean_object* v_reuseFailAlloc_1039_; 
v_reuseFailAlloc_1039_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v_reuseFailAlloc_1039_, 0, v___x_1035_);
lean_ctor_set(v_reuseFailAlloc_1039_, 1, v_a_1019_);
v___x_1037_ = v_reuseFailAlloc_1039_;
goto v_reusejp_1036_;
}
v_reusejp_1036_:
{
v_a_1018_ = v_tail_1022_;
v_a_1019_ = v___x_1037_;
goto _start;
}
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_semantics_Try_deriveWrongly(lean_object* v_p_1043_, lean_object* v_f_1044_){
_start:
{
lean_object* v___x_1045_; 
v___x_1045_ = lp_semantics_PS_derive(v_p_1043_, v_f_1044_);
if (lean_obj_tag(v___x_1045_) == 0)
{
return v___x_1045_;
}
else
{
lean_object* v_parts_1046_; lean_object* v_stops_1047_; lean_object* v___x_1049_; uint8_t v_isShared_1050_; uint8_t v_isSharedCheck_1056_; 
v_parts_1046_ = lean_ctor_get(v___x_1045_, 0);
v_stops_1047_ = lean_ctor_get(v___x_1045_, 1);
v_isSharedCheck_1056_ = !lean_is_exclusive(v___x_1045_);
if (v_isSharedCheck_1056_ == 0)
{
v___x_1049_ = v___x_1045_;
v_isShared_1050_ = v_isSharedCheck_1056_;
goto v_resetjp_1048_;
}
else
{
lean_inc(v_stops_1047_);
lean_inc(v_parts_1046_);
lean_dec(v___x_1045_);
v___x_1049_ = lean_box(0);
v_isShared_1050_ = v_isSharedCheck_1056_;
goto v_resetjp_1048_;
}
v_resetjp_1048_:
{
lean_object* v___x_1051_; lean_object* v___x_1052_; lean_object* v___x_1054_; 
v___x_1051_ = lean_box(0);
v___x_1052_ = lp_semantics_List_mapTR_loop___at___00Try_deriveWrongly_spec__1(v_parts_1046_, v___x_1051_);
if (v_isShared_1050_ == 0)
{
lean_ctor_set(v___x_1049_, 0, v___x_1052_);
v___x_1054_ = v___x_1049_;
goto v_reusejp_1053_;
}
else
{
lean_object* v_reuseFailAlloc_1055_; 
v_reuseFailAlloc_1055_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v_reuseFailAlloc_1055_, 0, v___x_1052_);
lean_ctor_set(v_reuseFailAlloc_1055_, 1, v_stops_1047_);
v___x_1054_ = v_reuseFailAlloc_1055_;
goto v_reusejp_1053_;
}
v_reusejp_1053_:
{
return v___x_1054_;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_semantics_Try_deriveWrongly___boxed(lean_object* v_p_1057_, lean_object* v_f_1058_){
_start:
{
lean_object* v_res_1059_; 
v_res_1059_ = lp_semantics_Try_deriveWrongly(v_p_1057_, v_f_1058_);
lean_dec(v_p_1057_);
return v_res_1059_;
}
}
LEAN_EXPORT lean_object* lp_semantics_List_foldl___at___00List_toString___at___00Try_run_spec__2_spec__4(lean_object* v_x_1061_, lean_object* v_x_1062_){
_start:
{
if (lean_obj_tag(v_x_1062_) == 0)
{
return v_x_1061_;
}
else
{
lean_object* v_head_1063_; lean_object* v_tail_1064_; lean_object* v___x_1065_; lean_object* v___x_1066_; lean_object* v___x_1067_; lean_object* v___x_1068_; 
v_head_1063_ = lean_ctor_get(v_x_1062_, 0);
lean_inc(v_head_1063_);
v_tail_1064_ = lean_ctor_get(v_x_1062_, 1);
lean_inc(v_tail_1064_);
lean_dec_ref_known(v_x_1062_, 2);
v___x_1065_ = ((lean_object*)(lp_semantics_List_foldl___at___00List_toString___at___00Try_run_spec__2_spec__4___closed__0));
v___x_1066_ = lean_string_append(v_x_1061_, v___x_1065_);
v___x_1067_ = l_Nat_reprFast(v_head_1063_);
v___x_1068_ = lean_string_append(v___x_1066_, v___x_1067_);
lean_dec_ref(v___x_1067_);
v_x_1061_ = v___x_1068_;
v_x_1062_ = v_tail_1064_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_semantics_List_toString___at___00Try_run_spec__2(lean_object* v_x_1073_){
_start:
{
if (lean_obj_tag(v_x_1073_) == 0)
{
lean_object* v___x_1074_; 
v___x_1074_ = ((lean_object*)(lp_semantics_List_toString___at___00Try_run_spec__2___closed__0));
return v___x_1074_;
}
else
{
lean_object* v_tail_1075_; 
v_tail_1075_ = lean_ctor_get(v_x_1073_, 1);
if (lean_obj_tag(v_tail_1075_) == 0)
{
lean_object* v_head_1076_; lean_object* v___x_1077_; lean_object* v___x_1078_; lean_object* v___x_1079_; lean_object* v___x_1080_; lean_object* v___x_1081_; 
v_head_1076_ = lean_ctor_get(v_x_1073_, 0);
lean_inc(v_head_1076_);
lean_dec_ref_known(v_x_1073_, 2);
v___x_1077_ = ((lean_object*)(lp_semantics_List_toString___at___00Try_run_spec__2___closed__1));
v___x_1078_ = l_Nat_reprFast(v_head_1076_);
v___x_1079_ = lean_string_append(v___x_1077_, v___x_1078_);
lean_dec_ref(v___x_1078_);
v___x_1080_ = ((lean_object*)(lp_semantics_List_toString___at___00Try_run_spec__2___closed__2));
v___x_1081_ = lean_string_append(v___x_1079_, v___x_1080_);
return v___x_1081_;
}
else
{
lean_object* v_head_1082_; lean_object* v___x_1083_; lean_object* v___x_1084_; lean_object* v___x_1085_; lean_object* v___x_1086_; uint32_t v___x_1087_; lean_object* v___x_1088_; 
lean_inc(v_tail_1075_);
v_head_1082_ = lean_ctor_get(v_x_1073_, 0);
lean_inc(v_head_1082_);
lean_dec_ref_known(v_x_1073_, 2);
v___x_1083_ = ((lean_object*)(lp_semantics_List_toString___at___00Try_run_spec__2___closed__1));
v___x_1084_ = l_Nat_reprFast(v_head_1082_);
v___x_1085_ = lean_string_append(v___x_1083_, v___x_1084_);
lean_dec_ref(v___x_1084_);
v___x_1086_ = lp_semantics_List_foldl___at___00List_toString___at___00Try_run_spec__2_spec__4(v___x_1085_, v_tail_1075_);
v___x_1087_ = 93;
v___x_1088_ = lean_string_push(v___x_1086_, v___x_1087_);
return v___x_1088_;
}
}
}
}
LEAN_EXPORT lean_object* lp_semantics_List_foldl___at___00List_foldl___at___00Std_Format_joinSep___at___00List_repr___at___00Try_run_spec__0_spec__0_spec__1_spec__6(lean_object* v_x_1089_, lean_object* v_x_1090_, lean_object* v_x_1091_){
_start:
{
if (lean_obj_tag(v_x_1091_) == 0)
{
lean_dec(v_x_1089_);
return v_x_1090_;
}
else
{
lean_object* v_head_1092_; lean_object* v_tail_1093_; lean_object* v___x_1095_; uint8_t v_isShared_1096_; uint8_t v_isSharedCheck_1103_; 
v_head_1092_ = lean_ctor_get(v_x_1091_, 0);
v_tail_1093_ = lean_ctor_get(v_x_1091_, 1);
v_isSharedCheck_1103_ = !lean_is_exclusive(v_x_1091_);
if (v_isSharedCheck_1103_ == 0)
{
v___x_1095_ = v_x_1091_;
v_isShared_1096_ = v_isSharedCheck_1103_;
goto v_resetjp_1094_;
}
else
{
lean_inc(v_tail_1093_);
lean_inc(v_head_1092_);
lean_dec(v_x_1091_);
v___x_1095_ = lean_box(0);
v_isShared_1096_ = v_isSharedCheck_1103_;
goto v_resetjp_1094_;
}
v_resetjp_1094_:
{
lean_object* v___x_1098_; 
lean_inc(v_x_1089_);
if (v_isShared_1096_ == 0)
{
lean_ctor_set_tag(v___x_1095_, 5);
lean_ctor_set(v___x_1095_, 1, v_x_1089_);
lean_ctor_set(v___x_1095_, 0, v_x_1090_);
v___x_1098_ = v___x_1095_;
goto v_reusejp_1097_;
}
else
{
lean_object* v_reuseFailAlloc_1102_; 
v_reuseFailAlloc_1102_ = lean_alloc_ctor(5, 2, 0);
lean_ctor_set(v_reuseFailAlloc_1102_, 0, v_x_1090_);
lean_ctor_set(v_reuseFailAlloc_1102_, 1, v_x_1089_);
v___x_1098_ = v_reuseFailAlloc_1102_;
goto v_reusejp_1097_;
}
v_reusejp_1097_:
{
lean_object* v___x_1099_; lean_object* v___x_1100_; 
v___x_1099_ = lp_semantics_PS_instReprStep_repr___redArg(v_head_1092_);
v___x_1100_ = lean_alloc_ctor(5, 2, 0);
lean_ctor_set(v___x_1100_, 0, v___x_1098_);
lean_ctor_set(v___x_1100_, 1, v___x_1099_);
v_x_1090_ = v___x_1100_;
v_x_1091_ = v_tail_1093_;
goto _start;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_semantics_List_foldl___at___00Std_Format_joinSep___at___00List_repr___at___00Try_run_spec__0_spec__0_spec__1(lean_object* v_x_1104_, lean_object* v_x_1105_, lean_object* v_x_1106_){
_start:
{
if (lean_obj_tag(v_x_1106_) == 0)
{
lean_dec(v_x_1104_);
return v_x_1105_;
}
else
{
lean_object* v_head_1107_; lean_object* v_tail_1108_; lean_object* v___x_1110_; uint8_t v_isShared_1111_; uint8_t v_isSharedCheck_1118_; 
v_head_1107_ = lean_ctor_get(v_x_1106_, 0);
v_tail_1108_ = lean_ctor_get(v_x_1106_, 1);
v_isSharedCheck_1118_ = !lean_is_exclusive(v_x_1106_);
if (v_isSharedCheck_1118_ == 0)
{
v___x_1110_ = v_x_1106_;
v_isShared_1111_ = v_isSharedCheck_1118_;
goto v_resetjp_1109_;
}
else
{
lean_inc(v_tail_1108_);
lean_inc(v_head_1107_);
lean_dec(v_x_1106_);
v___x_1110_ = lean_box(0);
v_isShared_1111_ = v_isSharedCheck_1118_;
goto v_resetjp_1109_;
}
v_resetjp_1109_:
{
lean_object* v___x_1113_; 
lean_inc(v_x_1104_);
if (v_isShared_1111_ == 0)
{
lean_ctor_set_tag(v___x_1110_, 5);
lean_ctor_set(v___x_1110_, 1, v_x_1104_);
lean_ctor_set(v___x_1110_, 0, v_x_1105_);
v___x_1113_ = v___x_1110_;
goto v_reusejp_1112_;
}
else
{
lean_object* v_reuseFailAlloc_1117_; 
v_reuseFailAlloc_1117_ = lean_alloc_ctor(5, 2, 0);
lean_ctor_set(v_reuseFailAlloc_1117_, 0, v_x_1105_);
lean_ctor_set(v_reuseFailAlloc_1117_, 1, v_x_1104_);
v___x_1113_ = v_reuseFailAlloc_1117_;
goto v_reusejp_1112_;
}
v_reusejp_1112_:
{
lean_object* v___x_1114_; lean_object* v___x_1115_; lean_object* v___x_1116_; 
v___x_1114_ = lp_semantics_PS_instReprStep_repr___redArg(v_head_1107_);
v___x_1115_ = lean_alloc_ctor(5, 2, 0);
lean_ctor_set(v___x_1115_, 0, v___x_1113_);
lean_ctor_set(v___x_1115_, 1, v___x_1114_);
v___x_1116_ = lp_semantics_List_foldl___at___00List_foldl___at___00Std_Format_joinSep___at___00List_repr___at___00Try_run_spec__0_spec__0_spec__1_spec__6(v_x_1104_, v___x_1115_, v_tail_1108_);
return v___x_1116_;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_semantics_Std_Format_joinSep___at___00List_repr___at___00Try_run_spec__0_spec__0(lean_object* v_x_1119_, lean_object* v_x_1120_){
_start:
{
if (lean_obj_tag(v_x_1119_) == 0)
{
lean_object* v___x_1121_; 
lean_dec(v_x_1120_);
v___x_1121_ = lean_box(0);
return v___x_1121_;
}
else
{
lean_object* v_tail_1122_; 
v_tail_1122_ = lean_ctor_get(v_x_1119_, 1);
if (lean_obj_tag(v_tail_1122_) == 0)
{
lean_object* v_head_1123_; lean_object* v___x_1124_; 
lean_dec(v_x_1120_);
v_head_1123_ = lean_ctor_get(v_x_1119_, 0);
lean_inc(v_head_1123_);
lean_dec_ref_known(v_x_1119_, 2);
v___x_1124_ = lp_semantics_PS_instReprStep_repr___redArg(v_head_1123_);
return v___x_1124_;
}
else
{
lean_object* v_head_1125_; lean_object* v___x_1126_; lean_object* v___x_1127_; 
lean_inc(v_tail_1122_);
v_head_1125_ = lean_ctor_get(v_x_1119_, 0);
lean_inc(v_head_1125_);
lean_dec_ref_known(v_x_1119_, 2);
v___x_1126_ = lp_semantics_PS_instReprStep_repr___redArg(v_head_1125_);
v___x_1127_ = lp_semantics_List_foldl___at___00Std_Format_joinSep___at___00List_repr___at___00Try_run_spec__0_spec__0_spec__1(v_x_1120_, v___x_1126_, v_tail_1122_);
return v___x_1127_;
}
}
}
}
static lean_object* _init_lp_semantics_List_repr___at___00Try_run_spec__0___redArg___closed__4(void){
_start:
{
lean_object* v___x_1136_; lean_object* v___x_1137_; 
v___x_1136_ = ((lean_object*)(lp_semantics_List_toString___at___00Try_run_spec__2___closed__1));
v___x_1137_ = lean_string_length(v___x_1136_);
return v___x_1137_;
}
}
static lean_object* _init_lp_semantics_List_repr___at___00Try_run_spec__0___redArg___closed__5(void){
_start:
{
lean_object* v___x_1138_; lean_object* v___x_1139_; 
v___x_1138_ = lean_obj_once(&lp_semantics_List_repr___at___00Try_run_spec__0___redArg___closed__4, &lp_semantics_List_repr___at___00Try_run_spec__0___redArg___closed__4_once, _init_lp_semantics_List_repr___at___00Try_run_spec__0___redArg___closed__4);
v___x_1139_ = lean_nat_to_int(v___x_1138_);
return v___x_1139_;
}
}
LEAN_EXPORT lean_object* lp_semantics_List_repr___at___00Try_run_spec__0___redArg(lean_object* v_a_1144_){
_start:
{
if (lean_obj_tag(v_a_1144_) == 0)
{
lean_object* v___x_1145_; 
v___x_1145_ = ((lean_object*)(lp_semantics_List_repr___at___00Try_run_spec__0___redArg___closed__0));
return v___x_1145_;
}
else
{
lean_object* v___x_1146_; lean_object* v___x_1147_; lean_object* v___x_1148_; lean_object* v___x_1149_; lean_object* v___x_1150_; lean_object* v___x_1151_; lean_object* v___x_1152_; lean_object* v___x_1153_; uint8_t v___x_1154_; lean_object* v___x_1155_; 
v___x_1146_ = ((lean_object*)(lp_semantics_List_repr___at___00Try_run_spec__0___redArg___closed__3));
v___x_1147_ = lp_semantics_Std_Format_joinSep___at___00List_repr___at___00Try_run_spec__0_spec__0(v_a_1144_, v___x_1146_);
v___x_1148_ = lean_obj_once(&lp_semantics_List_repr___at___00Try_run_spec__0___redArg___closed__5, &lp_semantics_List_repr___at___00Try_run_spec__0___redArg___closed__5_once, _init_lp_semantics_List_repr___at___00Try_run_spec__0___redArg___closed__5);
v___x_1149_ = ((lean_object*)(lp_semantics_List_repr___at___00Try_run_spec__0___redArg___closed__6));
v___x_1150_ = lean_alloc_ctor(5, 2, 0);
lean_ctor_set(v___x_1150_, 0, v___x_1149_);
lean_ctor_set(v___x_1150_, 1, v___x_1147_);
v___x_1151_ = ((lean_object*)(lp_semantics_List_repr___at___00Try_run_spec__0___redArg___closed__7));
v___x_1152_ = lean_alloc_ctor(5, 2, 0);
lean_ctor_set(v___x_1152_, 0, v___x_1150_);
lean_ctor_set(v___x_1152_, 1, v___x_1151_);
v___x_1153_ = lean_alloc_ctor(4, 2, 0);
lean_ctor_set(v___x_1153_, 0, v___x_1148_);
lean_ctor_set(v___x_1153_, 1, v___x_1152_);
v___x_1154_ = 0;
v___x_1155_ = lean_alloc_ctor(6, 1, 1);
lean_ctor_set(v___x_1155_, 0, v___x_1153_);
lean_ctor_set_uint8(v___x_1155_, sizeof(void*)*1, v___x_1154_);
return v___x_1155_;
}
}
}
LEAN_EXPORT lean_object* lp_semantics_IO_print___at___00IO_println___at___00Try_run_spec__1_spec__2(lean_object* v_s_1156_){
_start:
{
lean_object* v___x_1158_; lean_object* v_putStr_1159_; lean_object* v___x_1160_; 
v___x_1158_ = lean_get_stdout();
v_putStr_1159_ = lean_ctor_get(v___x_1158_, 4);
lean_inc_ref(v_putStr_1159_);
lean_dec_ref(v___x_1158_);
v___x_1160_ = lean_apply_2(v_putStr_1159_, v_s_1156_, lean_box(0));
return v___x_1160_;
}
}
LEAN_EXPORT lean_object* lp_semantics_IO_print___at___00IO_println___at___00Try_run_spec__1_spec__2___boxed(lean_object* v_s_1161_, lean_object* v_a_1162_){
_start:
{
lean_object* v_res_1163_; 
v_res_1163_ = lp_semantics_IO_print___at___00IO_println___at___00Try_run_spec__1_spec__2(v_s_1161_);
return v_res_1163_;
}
}
LEAN_EXPORT lean_object* lp_semantics_IO_println___at___00Try_run_spec__1(lean_object* v_s_1164_){
_start:
{
uint32_t v___x_1166_; lean_object* v___x_1167_; lean_object* v___x_1168_; 
v___x_1166_ = 10;
v___x_1167_ = lean_string_push(v_s_1164_, v___x_1166_);
v___x_1168_ = lp_semantics_IO_print___at___00IO_println___at___00Try_run_spec__1_spec__2(v___x_1167_);
return v___x_1168_;
}
}
LEAN_EXPORT lean_object* lp_semantics_IO_println___at___00Try_run_spec__1___boxed(lean_object* v_s_1169_, lean_object* v_a_1170_){
_start:
{
lean_object* v_res_1171_; 
v_res_1171_ = lp_semantics_IO_println___at___00Try_run_spec__1(v_s_1169_);
return v_res_1171_;
}
}
LEAN_EXPORT lean_object* lp_semantics_List_forIn_x27_loop___at___00Try_run_spec__3___redArg(lean_object* v_make_1179_, lean_object* v_derive_1180_, lean_object* v_as_x27_1181_, lean_object* v_b_1182_){
_start:
{
if (lean_obj_tag(v_as_x27_1181_) == 0)
{
lean_object* v___x_1184_; 
lean_dec_ref(v_derive_1180_);
lean_dec_ref(v_make_1179_);
v___x_1184_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_1184_, 0, v_b_1182_);
return v___x_1184_;
}
else
{
lean_object* v_head_1185_; lean_object* v_tail_1186_; lean_object* v___x_1187_; lean_object* v___x_1188_; lean_object* v___x_1189_; lean_object* v___x_1190_; lean_object* v___x_1191_; lean_object* v___x_1192_; lean_object* v_fst_1193_; lean_object* v___x_1195_; uint8_t v_isShared_1196_; uint8_t v_isSharedCheck_1322_; 
v_head_1185_ = lean_ctor_get(v_as_x27_1181_, 0);
v_tail_1186_ = lean_ctor_get(v_as_x27_1181_, 1);
v___x_1187_ = lean_unsigned_to_nat(2u);
v___x_1188_ = lean_unsigned_to_nat(4u);
v___x_1189_ = lean_nat_mod(v_head_1185_, v___x_1188_);
v___x_1190_ = lean_nat_add(v___x_1187_, v___x_1189_);
lean_dec(v___x_1189_);
v___x_1191_ = l_mkStdGen(v_head_1185_);
lean_inc_ref(v_make_1179_);
v___x_1192_ = lean_apply_2(v_make_1179_, v___x_1190_, v___x_1191_);
v_fst_1193_ = lean_ctor_get(v___x_1192_, 0);
v_isSharedCheck_1322_ = !lean_is_exclusive(v___x_1192_);
if (v_isSharedCheck_1322_ == 0)
{
lean_object* v_unused_1323_; 
v_unused_1323_ = lean_ctor_get(v___x_1192_, 1);
lean_dec(v_unused_1323_);
v___x_1195_ = v___x_1192_;
v_isShared_1196_ = v_isSharedCheck_1322_;
goto v_resetjp_1194_;
}
else
{
lean_inc(v_fst_1193_);
lean_dec(v___x_1192_);
v___x_1195_ = lean_box(0);
v_isShared_1196_ = v_isSharedCheck_1322_;
goto v_resetjp_1194_;
}
v_resetjp_1194_:
{
lean_object* v_snd_1197_; lean_object* v___x_1199_; uint8_t v_isShared_1200_; uint8_t v_isSharedCheck_1320_; 
v_snd_1197_ = lean_ctor_get(v_b_1182_, 1);
v_isSharedCheck_1320_ = !lean_is_exclusive(v_b_1182_);
if (v_isSharedCheck_1320_ == 0)
{
lean_object* v_unused_1321_; 
v_unused_1321_ = lean_ctor_get(v_b_1182_, 0);
lean_dec(v_unused_1321_);
v___x_1199_ = v_b_1182_;
v_isShared_1200_ = v_isSharedCheck_1320_;
goto v_resetjp_1198_;
}
else
{
lean_inc(v_snd_1197_);
lean_dec(v_b_1182_);
v___x_1199_ = lean_box(0);
v_isShared_1200_ = v_isSharedCheck_1320_;
goto v_resetjp_1198_;
}
v_resetjp_1198_:
{
uint8_t v___x_1201_; 
lean_inc(v_fst_1193_);
v___x_1201_ = lp_semantics_PS_wellFormed(v_fst_1193_);
if (v___x_1201_ == 0)
{
lean_object* v___x_1202_; lean_object* v___x_1203_; lean_object* v___x_1204_; lean_object* v___x_1205_; lean_object* v___x_1206_; lean_object* v___x_1207_; lean_object* v___x_1208_; lean_object* v___x_1209_; lean_object* v___x_1210_; lean_object* v___x_1211_; lean_object* v___x_1212_; 
lean_dec_ref(v_derive_1180_);
lean_dec_ref(v_make_1179_);
v___x_1202_ = ((lean_object*)(lp_semantics_List_forIn_x27_loop___at___00Try_run_spec__3___redArg___closed__0));
lean_inc(v_head_1185_);
v___x_1203_ = l_Nat_reprFast(v_head_1185_);
v___x_1204_ = lean_string_append(v___x_1202_, v___x_1203_);
lean_dec_ref(v___x_1203_);
v___x_1205_ = ((lean_object*)(lp_semantics_List_forIn_x27_loop___at___00Try_run_spec__3___redArg___closed__1));
v___x_1206_ = lean_string_append(v___x_1204_, v___x_1205_);
v___x_1207_ = lean_unsigned_to_nat(0u);
v___x_1208_ = lp_semantics_List_repr___at___00Try_run_spec__0___redArg(v_fst_1193_);
v___x_1209_ = lean_unsigned_to_nat(120u);
v___x_1210_ = l_Std_Format_pretty(v___x_1208_, v___x_1209_, v___x_1207_, v___x_1207_);
v___x_1211_ = lean_string_append(v___x_1206_, v___x_1210_);
lean_dec_ref(v___x_1210_);
v___x_1212_ = lp_semantics_IO_println___at___00Try_run_spec__1(v___x_1211_);
if (lean_obj_tag(v___x_1212_) == 0)
{
lean_object* v___x_1214_; uint8_t v_isShared_1215_; uint8_t v_isSharedCheck_1227_; 
v_isSharedCheck_1227_ = !lean_is_exclusive(v___x_1212_);
if (v_isSharedCheck_1227_ == 0)
{
lean_object* v_unused_1228_; 
v_unused_1228_ = lean_ctor_get(v___x_1212_, 0);
lean_dec(v_unused_1228_);
v___x_1214_ = v___x_1212_;
v_isShared_1215_ = v_isSharedCheck_1227_;
goto v_resetjp_1213_;
}
else
{
lean_dec(v___x_1212_);
v___x_1214_ = lean_box(0);
v_isShared_1215_ = v_isSharedCheck_1227_;
goto v_resetjp_1213_;
}
v_resetjp_1213_:
{
lean_object* v___x_1216_; lean_object* v___x_1218_; 
v___x_1216_ = lean_box(v___x_1201_);
lean_inc(v_snd_1197_);
if (v_isShared_1200_ == 0)
{
lean_ctor_set(v___x_1199_, 1, v___x_1216_);
lean_ctor_set(v___x_1199_, 0, v_snd_1197_);
v___x_1218_ = v___x_1199_;
goto v_reusejp_1217_;
}
else
{
lean_object* v_reuseFailAlloc_1226_; 
v_reuseFailAlloc_1226_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_1226_, 0, v_snd_1197_);
lean_ctor_set(v_reuseFailAlloc_1226_, 1, v___x_1216_);
v___x_1218_ = v_reuseFailAlloc_1226_;
goto v_reusejp_1217_;
}
v_reusejp_1217_:
{
lean_object* v___x_1219_; lean_object* v___x_1221_; 
v___x_1219_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_1219_, 0, v___x_1218_);
if (v_isShared_1196_ == 0)
{
lean_ctor_set(v___x_1195_, 1, v_snd_1197_);
lean_ctor_set(v___x_1195_, 0, v___x_1219_);
v___x_1221_ = v___x_1195_;
goto v_reusejp_1220_;
}
else
{
lean_object* v_reuseFailAlloc_1225_; 
v_reuseFailAlloc_1225_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_1225_, 0, v___x_1219_);
lean_ctor_set(v_reuseFailAlloc_1225_, 1, v_snd_1197_);
v___x_1221_ = v_reuseFailAlloc_1225_;
goto v_reusejp_1220_;
}
v_reusejp_1220_:
{
lean_object* v___x_1223_; 
if (v_isShared_1215_ == 0)
{
lean_ctor_set(v___x_1214_, 0, v___x_1221_);
v___x_1223_ = v___x_1214_;
goto v_reusejp_1222_;
}
else
{
lean_object* v_reuseFailAlloc_1224_; 
v_reuseFailAlloc_1224_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1224_, 0, v___x_1221_);
v___x_1223_ = v_reuseFailAlloc_1224_;
goto v_reusejp_1222_;
}
v_reusejp_1222_:
{
return v___x_1223_;
}
}
}
}
}
else
{
lean_object* v_a_1229_; lean_object* v___x_1231_; uint8_t v_isShared_1232_; uint8_t v_isSharedCheck_1236_; 
lean_del_object(v___x_1199_);
lean_dec(v_snd_1197_);
lean_del_object(v___x_1195_);
v_a_1229_ = lean_ctor_get(v___x_1212_, 0);
v_isSharedCheck_1236_ = !lean_is_exclusive(v___x_1212_);
if (v_isSharedCheck_1236_ == 0)
{
v___x_1231_ = v___x_1212_;
v_isShared_1232_ = v_isSharedCheck_1236_;
goto v_resetjp_1230_;
}
else
{
lean_inc(v_a_1229_);
lean_dec(v___x_1212_);
v___x_1231_ = lean_box(0);
v_isShared_1232_ = v_isSharedCheck_1236_;
goto v_resetjp_1230_;
}
v_resetjp_1230_:
{
lean_object* v___x_1234_; 
if (v_isShared_1232_ == 0)
{
v___x_1234_ = v___x_1231_;
goto v_reusejp_1233_;
}
else
{
lean_object* v_reuseFailAlloc_1235_; 
v_reuseFailAlloc_1235_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1235_, 0, v_a_1229_);
v___x_1234_ = v_reuseFailAlloc_1235_;
goto v_reusejp_1233_;
}
v_reusejp_1233_:
{
return v___x_1234_;
}
}
}
}
else
{
lean_object* v___x_1237_; lean_object* v_fst_1238_; lean_object* v_snd_1239_; lean_object* v___x_1241_; uint8_t v_isShared_1242_; uint8_t v_isSharedCheck_1319_; 
lean_del_object(v___x_1199_);
lean_del_object(v___x_1195_);
lean_inc(v_fst_1193_);
lean_inc_ref(v_derive_1180_);
v___x_1237_ = lp_semantics_Try_check(v_derive_1180_, v_fst_1193_);
v_fst_1238_ = lean_ctor_get(v___x_1237_, 0);
v_snd_1239_ = lean_ctor_get(v___x_1237_, 1);
v_isSharedCheck_1319_ = !lean_is_exclusive(v___x_1237_);
if (v_isSharedCheck_1319_ == 0)
{
v___x_1241_ = v___x_1237_;
v_isShared_1242_ = v_isSharedCheck_1319_;
goto v_resetjp_1240_;
}
else
{
lean_inc(v_snd_1239_);
lean_inc(v_fst_1238_);
lean_dec(v___x_1237_);
v___x_1241_ = lean_box(0);
v_isShared_1242_ = v_isSharedCheck_1319_;
goto v_resetjp_1240_;
}
v_resetjp_1240_:
{
lean_object* v___x_1243_; 
v___x_1243_ = lean_nat_add(v_snd_1197_, v_fst_1238_);
lean_dec(v_fst_1238_);
lean_dec(v_snd_1197_);
if (lean_obj_tag(v_snd_1239_) == 1)
{
lean_object* v_val_1244_; lean_object* v___x_1246_; uint8_t v_isShared_1247_; uint8_t v_isSharedCheck_1313_; 
lean_dec_ref(v_make_1179_);
v_val_1244_ = lean_ctor_get(v_snd_1239_, 0);
v_isSharedCheck_1313_ = !lean_is_exclusive(v_snd_1239_);
if (v_isSharedCheck_1313_ == 0)
{
v___x_1246_ = v_snd_1239_;
v_isShared_1247_ = v_isSharedCheck_1313_;
goto v_resetjp_1245_;
}
else
{
lean_inc(v_val_1244_);
lean_dec(v_snd_1239_);
v___x_1246_ = lean_box(0);
v_isShared_1247_ = v_isSharedCheck_1313_;
goto v_resetjp_1245_;
}
v_resetjp_1245_:
{
lean_object* v_fst_1248_; lean_object* v_snd_1249_; lean_object* v___x_1251_; uint8_t v_isShared_1252_; uint8_t v_isSharedCheck_1312_; 
v_fst_1248_ = lean_ctor_get(v_val_1244_, 0);
v_snd_1249_ = lean_ctor_get(v_val_1244_, 1);
v_isSharedCheck_1312_ = !lean_is_exclusive(v_val_1244_);
if (v_isSharedCheck_1312_ == 0)
{
v___x_1251_ = v_val_1244_;
v_isShared_1252_ = v_isSharedCheck_1312_;
goto v_resetjp_1250_;
}
else
{
lean_inc(v_snd_1249_);
lean_inc(v_fst_1248_);
lean_dec(v_val_1244_);
v___x_1251_ = lean_box(0);
v_isShared_1252_ = v_isSharedCheck_1312_;
goto v_resetjp_1250_;
}
v_resetjp_1250_:
{
uint8_t v___x_1253_; lean_object* v___x_1254_; lean_object* v___x_1255_; lean_object* v___x_1256_; lean_object* v___x_1257_; lean_object* v___x_1258_; lean_object* v___x_1259_; lean_object* v___x_1260_; lean_object* v___x_1261_; lean_object* v___x_1262_; lean_object* v___x_1263_; lean_object* v___x_1264_; lean_object* v___x_1265_; lean_object* v___x_1266_; lean_object* v___x_1267_; lean_object* v___x_1268_; lean_object* v___x_1269_; lean_object* v___x_1270_; lean_object* v___x_1271_; lean_object* v___x_1272_; lean_object* v___x_1273_; lean_object* v___x_1274_; lean_object* v___x_1275_; lean_object* v___x_1276_; lean_object* v___x_1277_; lean_object* v___x_1278_; lean_object* v___x_1279_; lean_object* v___x_1280_; lean_object* v___x_1281_; lean_object* v___x_1282_; lean_object* v___x_1283_; lean_object* v___x_1284_; lean_object* v___x_1285_; 
v___x_1253_ = 0;
v___x_1254_ = ((lean_object*)(lp_semantics_List_forIn_x27_loop___at___00Try_run_spec__3___redArg___closed__0));
lean_inc(v_head_1185_);
v___x_1255_ = l_Nat_reprFast(v_head_1185_);
v___x_1256_ = lean_string_append(v___x_1254_, v___x_1255_);
lean_dec_ref(v___x_1255_);
v___x_1257_ = ((lean_object*)(lp_semantics_List_forIn_x27_loop___at___00Try_run_spec__3___redArg___closed__2));
v___x_1258_ = lean_string_append(v___x_1256_, v___x_1257_);
lean_inc(v_fst_1248_);
v___x_1259_ = l_Nat_reprFast(v_fst_1248_);
v___x_1260_ = lean_string_append(v___x_1258_, v___x_1259_);
lean_dec_ref(v___x_1259_);
v___x_1261_ = ((lean_object*)(lp_semantics_List_forIn_x27_loop___at___00Try_run_spec__3___redArg___closed__3));
v___x_1262_ = lean_string_append(v___x_1260_, v___x_1261_);
lean_inc(v_snd_1249_);
v___x_1263_ = l_List_reverse___redArg(v_snd_1249_);
v___x_1264_ = lp_semantics_List_toString___at___00Try_run_spec__2(v___x_1263_);
v___x_1265_ = lean_string_append(v___x_1262_, v___x_1264_);
lean_dec_ref(v___x_1264_);
v___x_1266_ = ((lean_object*)(lp_semantics_List_forIn_x27_loop___at___00Try_run_spec__3___redArg___closed__4));
v___x_1267_ = lean_string_append(v___x_1265_, v___x_1266_);
v___x_1268_ = lean_unsigned_to_nat(0u);
lean_inc_n(v_fst_1193_, 2);
v___x_1269_ = lp_semantics_List_repr___at___00Try_run_spec__0___redArg(v_fst_1193_);
v___x_1270_ = lean_unsigned_to_nat(120u);
v___x_1271_ = l_Std_Format_pretty(v___x_1269_, v___x_1270_, v___x_1268_, v___x_1268_);
v___x_1272_ = lean_string_append(v___x_1267_, v___x_1271_);
lean_dec_ref(v___x_1271_);
v___x_1273_ = ((lean_object*)(lp_semantics_List_forIn_x27_loop___at___00Try_run_spec__3___redArg___closed__5));
v___x_1274_ = lean_string_append(v___x_1272_, v___x_1273_);
v___x_1275_ = lean_apply_2(v_derive_1180_, v_fst_1193_, v_fst_1248_);
v___x_1276_ = lp_semantics_PS_instReprTold_repr(v___x_1275_, v___x_1268_);
v___x_1277_ = l_Std_Format_pretty(v___x_1276_, v___x_1270_, v___x_1268_, v___x_1268_);
v___x_1278_ = lean_string_append(v___x_1274_, v___x_1277_);
lean_dec_ref(v___x_1277_);
v___x_1279_ = ((lean_object*)(lp_semantics_List_forIn_x27_loop___at___00Try_run_spec__3___redArg___closed__6));
v___x_1280_ = lean_string_append(v___x_1278_, v___x_1279_);
v___x_1281_ = lp_semantics_PS_ending(v_fst_1193_, v_snd_1249_);
lean_dec(v_fst_1193_);
v___x_1282_ = lp_semantics_PS_instReprEnding_repr(v___x_1281_, v___x_1268_);
v___x_1283_ = l_Std_Format_pretty(v___x_1282_, v___x_1270_, v___x_1268_, v___x_1268_);
v___x_1284_ = lean_string_append(v___x_1280_, v___x_1283_);
lean_dec_ref(v___x_1283_);
v___x_1285_ = lp_semantics_IO_println___at___00Try_run_spec__1(v___x_1284_);
if (lean_obj_tag(v___x_1285_) == 0)
{
lean_object* v___x_1287_; uint8_t v_isShared_1288_; uint8_t v_isSharedCheck_1302_; 
v_isSharedCheck_1302_ = !lean_is_exclusive(v___x_1285_);
if (v_isSharedCheck_1302_ == 0)
{
lean_object* v_unused_1303_; 
v_unused_1303_ = lean_ctor_get(v___x_1285_, 0);
lean_dec(v_unused_1303_);
v___x_1287_ = v___x_1285_;
v_isShared_1288_ = v_isSharedCheck_1302_;
goto v_resetjp_1286_;
}
else
{
lean_dec(v___x_1285_);
v___x_1287_ = lean_box(0);
v_isShared_1288_ = v_isSharedCheck_1302_;
goto v_resetjp_1286_;
}
v_resetjp_1286_:
{
lean_object* v___x_1289_; lean_object* v___x_1291_; 
v___x_1289_ = lean_box(v___x_1253_);
lean_inc(v___x_1243_);
if (v_isShared_1252_ == 0)
{
lean_ctor_set(v___x_1251_, 1, v___x_1289_);
lean_ctor_set(v___x_1251_, 0, v___x_1243_);
v___x_1291_ = v___x_1251_;
goto v_reusejp_1290_;
}
else
{
lean_object* v_reuseFailAlloc_1301_; 
v_reuseFailAlloc_1301_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_1301_, 0, v___x_1243_);
lean_ctor_set(v_reuseFailAlloc_1301_, 1, v___x_1289_);
v___x_1291_ = v_reuseFailAlloc_1301_;
goto v_reusejp_1290_;
}
v_reusejp_1290_:
{
lean_object* v___x_1293_; 
if (v_isShared_1247_ == 0)
{
lean_ctor_set(v___x_1246_, 0, v___x_1291_);
v___x_1293_ = v___x_1246_;
goto v_reusejp_1292_;
}
else
{
lean_object* v_reuseFailAlloc_1300_; 
v_reuseFailAlloc_1300_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1300_, 0, v___x_1291_);
v___x_1293_ = v_reuseFailAlloc_1300_;
goto v_reusejp_1292_;
}
v_reusejp_1292_:
{
lean_object* v___x_1295_; 
if (v_isShared_1242_ == 0)
{
lean_ctor_set(v___x_1241_, 1, v___x_1243_);
lean_ctor_set(v___x_1241_, 0, v___x_1293_);
v___x_1295_ = v___x_1241_;
goto v_reusejp_1294_;
}
else
{
lean_object* v_reuseFailAlloc_1299_; 
v_reuseFailAlloc_1299_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_1299_, 0, v___x_1293_);
lean_ctor_set(v_reuseFailAlloc_1299_, 1, v___x_1243_);
v___x_1295_ = v_reuseFailAlloc_1299_;
goto v_reusejp_1294_;
}
v_reusejp_1294_:
{
lean_object* v___x_1297_; 
if (v_isShared_1288_ == 0)
{
lean_ctor_set(v___x_1287_, 0, v___x_1295_);
v___x_1297_ = v___x_1287_;
goto v_reusejp_1296_;
}
else
{
lean_object* v_reuseFailAlloc_1298_; 
v_reuseFailAlloc_1298_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1298_, 0, v___x_1295_);
v___x_1297_ = v_reuseFailAlloc_1298_;
goto v_reusejp_1296_;
}
v_reusejp_1296_:
{
return v___x_1297_;
}
}
}
}
}
}
else
{
lean_object* v_a_1304_; lean_object* v___x_1306_; uint8_t v_isShared_1307_; uint8_t v_isSharedCheck_1311_; 
lean_del_object(v___x_1251_);
lean_del_object(v___x_1246_);
lean_dec(v___x_1243_);
lean_del_object(v___x_1241_);
v_a_1304_ = lean_ctor_get(v___x_1285_, 0);
v_isSharedCheck_1311_ = !lean_is_exclusive(v___x_1285_);
if (v_isSharedCheck_1311_ == 0)
{
v___x_1306_ = v___x_1285_;
v_isShared_1307_ = v_isSharedCheck_1311_;
goto v_resetjp_1305_;
}
else
{
lean_inc(v_a_1304_);
lean_dec(v___x_1285_);
v___x_1306_ = lean_box(0);
v_isShared_1307_ = v_isSharedCheck_1311_;
goto v_resetjp_1305_;
}
v_resetjp_1305_:
{
lean_object* v___x_1309_; 
if (v_isShared_1307_ == 0)
{
v___x_1309_ = v___x_1306_;
goto v_reusejp_1308_;
}
else
{
lean_object* v_reuseFailAlloc_1310_; 
v_reuseFailAlloc_1310_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1310_, 0, v_a_1304_);
v___x_1309_ = v_reuseFailAlloc_1310_;
goto v_reusejp_1308_;
}
v_reusejp_1308_:
{
return v___x_1309_;
}
}
}
}
}
}
else
{
lean_object* v___x_1314_; lean_object* v___x_1316_; 
lean_dec(v_snd_1239_);
lean_dec(v_fst_1193_);
v___x_1314_ = lean_box(0);
if (v_isShared_1242_ == 0)
{
lean_ctor_set(v___x_1241_, 1, v___x_1243_);
lean_ctor_set(v___x_1241_, 0, v___x_1314_);
v___x_1316_ = v___x_1241_;
goto v_reusejp_1315_;
}
else
{
lean_object* v_reuseFailAlloc_1318_; 
v_reuseFailAlloc_1318_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_1318_, 0, v___x_1314_);
lean_ctor_set(v_reuseFailAlloc_1318_, 1, v___x_1243_);
v___x_1316_ = v_reuseFailAlloc_1318_;
goto v_reusejp_1315_;
}
v_reusejp_1315_:
{
v_as_x27_1181_ = v_tail_1186_;
v_b_1182_ = v___x_1316_;
goto _start;
}
}
}
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_semantics_List_forIn_x27_loop___at___00Try_run_spec__3___redArg___boxed(lean_object* v_make_1324_, lean_object* v_derive_1325_, lean_object* v_as_x27_1326_, lean_object* v_b_1327_, lean_object* v___y_1328_){
_start:
{
lean_object* v_res_1329_; 
v_res_1329_ = lp_semantics_List_forIn_x27_loop___at___00Try_run_spec__3___redArg(v_make_1324_, v_derive_1325_, v_as_x27_1326_, v_b_1327_);
lean_dec(v_as_x27_1326_);
return v_res_1329_;
}
}
LEAN_EXPORT lean_object* lp_semantics_Try_run(lean_object* v_make_1333_, lean_object* v_derive_1334_, lean_object* v_processes_1335_){
_start:
{
lean_object* v___x_1337_; lean_object* v___x_1338_; lean_object* v___x_1339_; 
v___x_1337_ = l_List_range(v_processes_1335_);
v___x_1338_ = ((lean_object*)(lp_semantics_Try_run___closed__0));
v___x_1339_ = lp_semantics_List_forIn_x27_loop___at___00Try_run_spec__3___redArg(v_make_1333_, v_derive_1334_, v___x_1337_, v___x_1338_);
lean_dec(v___x_1337_);
if (lean_obj_tag(v___x_1339_) == 0)
{
lean_object* v_a_1340_; lean_object* v___x_1342_; uint8_t v_isShared_1343_; uint8_t v_isSharedCheck_1363_; 
v_a_1340_ = lean_ctor_get(v___x_1339_, 0);
v_isSharedCheck_1363_ = !lean_is_exclusive(v___x_1339_);
if (v_isSharedCheck_1363_ == 0)
{
v___x_1342_ = v___x_1339_;
v_isShared_1343_ = v_isSharedCheck_1363_;
goto v_resetjp_1341_;
}
else
{
lean_inc(v_a_1340_);
lean_dec(v___x_1339_);
v___x_1342_ = lean_box(0);
v_isShared_1343_ = v_isSharedCheck_1363_;
goto v_resetjp_1341_;
}
v_resetjp_1341_:
{
lean_object* v_fst_1344_; 
v_fst_1344_ = lean_ctor_get(v_a_1340_, 0);
if (lean_obj_tag(v_fst_1344_) == 0)
{
lean_object* v_snd_1345_; lean_object* v___x_1347_; uint8_t v_isShared_1348_; uint8_t v_isSharedCheck_1357_; 
v_snd_1345_ = lean_ctor_get(v_a_1340_, 1);
v_isSharedCheck_1357_ = !lean_is_exclusive(v_a_1340_);
if (v_isSharedCheck_1357_ == 0)
{
lean_object* v_unused_1358_; 
v_unused_1358_ = lean_ctor_get(v_a_1340_, 0);
lean_dec(v_unused_1358_);
v___x_1347_ = v_a_1340_;
v_isShared_1348_ = v_isSharedCheck_1357_;
goto v_resetjp_1346_;
}
else
{
lean_inc(v_snd_1345_);
lean_dec(v_a_1340_);
v___x_1347_ = lean_box(0);
v_isShared_1348_ = v_isSharedCheck_1357_;
goto v_resetjp_1346_;
}
v_resetjp_1346_:
{
uint8_t v___x_1349_; lean_object* v___x_1350_; lean_object* v___x_1352_; 
v___x_1349_ = 1;
v___x_1350_ = lean_box(v___x_1349_);
if (v_isShared_1348_ == 0)
{
lean_ctor_set(v___x_1347_, 1, v___x_1350_);
lean_ctor_set(v___x_1347_, 0, v_snd_1345_);
v___x_1352_ = v___x_1347_;
goto v_reusejp_1351_;
}
else
{
lean_object* v_reuseFailAlloc_1356_; 
v_reuseFailAlloc_1356_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_1356_, 0, v_snd_1345_);
lean_ctor_set(v_reuseFailAlloc_1356_, 1, v___x_1350_);
v___x_1352_ = v_reuseFailAlloc_1356_;
goto v_reusejp_1351_;
}
v_reusejp_1351_:
{
lean_object* v___x_1354_; 
if (v_isShared_1343_ == 0)
{
lean_ctor_set(v___x_1342_, 0, v___x_1352_);
v___x_1354_ = v___x_1342_;
goto v_reusejp_1353_;
}
else
{
lean_object* v_reuseFailAlloc_1355_; 
v_reuseFailAlloc_1355_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1355_, 0, v___x_1352_);
v___x_1354_ = v_reuseFailAlloc_1355_;
goto v_reusejp_1353_;
}
v_reusejp_1353_:
{
return v___x_1354_;
}
}
}
}
else
{
lean_object* v_val_1359_; lean_object* v___x_1361_; 
lean_inc_ref(v_fst_1344_);
lean_dec(v_a_1340_);
v_val_1359_ = lean_ctor_get(v_fst_1344_, 0);
lean_inc(v_val_1359_);
lean_dec_ref_known(v_fst_1344_, 1);
if (v_isShared_1343_ == 0)
{
lean_ctor_set(v___x_1342_, 0, v_val_1359_);
v___x_1361_ = v___x_1342_;
goto v_reusejp_1360_;
}
else
{
lean_object* v_reuseFailAlloc_1362_; 
v_reuseFailAlloc_1362_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1362_, 0, v_val_1359_);
v___x_1361_ = v_reuseFailAlloc_1362_;
goto v_reusejp_1360_;
}
v_reusejp_1360_:
{
return v___x_1361_;
}
}
}
}
else
{
lean_object* v_a_1364_; lean_object* v___x_1366_; uint8_t v_isShared_1367_; uint8_t v_isSharedCheck_1371_; 
v_a_1364_ = lean_ctor_get(v___x_1339_, 0);
v_isSharedCheck_1371_ = !lean_is_exclusive(v___x_1339_);
if (v_isSharedCheck_1371_ == 0)
{
v___x_1366_ = v___x_1339_;
v_isShared_1367_ = v_isSharedCheck_1371_;
goto v_resetjp_1365_;
}
else
{
lean_inc(v_a_1364_);
lean_dec(v___x_1339_);
v___x_1366_ = lean_box(0);
v_isShared_1367_ = v_isSharedCheck_1371_;
goto v_resetjp_1365_;
}
v_resetjp_1365_:
{
lean_object* v___x_1369_; 
if (v_isShared_1367_ == 0)
{
v___x_1369_ = v___x_1366_;
goto v_reusejp_1368_;
}
else
{
lean_object* v_reuseFailAlloc_1370_; 
v_reuseFailAlloc_1370_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1370_, 0, v_a_1364_);
v___x_1369_ = v_reuseFailAlloc_1370_;
goto v_reusejp_1368_;
}
v_reusejp_1368_:
{
return v___x_1369_;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_semantics_Try_run___boxed(lean_object* v_make_1372_, lean_object* v_derive_1373_, lean_object* v_processes_1374_, lean_object* v_a_1375_){
_start:
{
lean_object* v_res_1376_; 
v_res_1376_ = lp_semantics_Try_run(v_make_1372_, v_derive_1373_, v_processes_1374_);
return v_res_1376_;
}
}
LEAN_EXPORT lean_object* lp_semantics_List_repr___at___00Try_run_spec__0(lean_object* v_a_1377_, lean_object* v_n_1378_){
_start:
{
lean_object* v___x_1379_; 
v___x_1379_ = lp_semantics_List_repr___at___00Try_run_spec__0___redArg(v_a_1377_);
return v___x_1379_;
}
}
LEAN_EXPORT lean_object* lp_semantics_List_repr___at___00Try_run_spec__0___boxed(lean_object* v_a_1380_, lean_object* v_n_1381_){
_start:
{
lean_object* v_res_1382_; 
v_res_1382_ = lp_semantics_List_repr___at___00Try_run_spec__0(v_a_1380_, v_n_1381_);
lean_dec(v_n_1381_);
return v_res_1382_;
}
}
LEAN_EXPORT lean_object* lp_semantics_List_forIn_x27_loop___at___00Try_run_spec__3(lean_object* v_make_1383_, lean_object* v_derive_1384_, lean_object* v_as_1385_, lean_object* v_as_x27_1386_, lean_object* v_b_1387_, lean_object* v_a_1388_){
_start:
{
lean_object* v___x_1390_; 
v___x_1390_ = lp_semantics_List_forIn_x27_loop___at___00Try_run_spec__3___redArg(v_make_1383_, v_derive_1384_, v_as_x27_1386_, v_b_1387_);
return v___x_1390_;
}
}
LEAN_EXPORT lean_object* lp_semantics_List_forIn_x27_loop___at___00Try_run_spec__3___boxed(lean_object* v_make_1391_, lean_object* v_derive_1392_, lean_object* v_as_1393_, lean_object* v_as_x27_1394_, lean_object* v_b_1395_, lean_object* v_a_1396_, lean_object* v___y_1397_){
_start:
{
lean_object* v_res_1398_; 
v_res_1398_ = lp_semantics_List_forIn_x27_loop___at___00Try_run_spec__3(v_make_1391_, v_derive_1392_, v_as_1393_, v_as_x27_1394_, v_b_1395_, v_a_1396_);
lean_dec(v_as_x27_1394_);
lean_dec(v_as_1393_);
return v_res_1398_;
}
}
static lean_object* _init_lp_semantics_List_forIn_x27_loop___at___00main_spec__0___redArg___closed__2___boxed__const__1(void){
_start:
{
uint32_t v___x_1403_; lean_object* v___x_1404_; 
v___x_1403_ = 1;
v___x_1404_ = lean_box_uint32(v___x_1403_);
return v___x_1404_;
}
}
static lean_object* _init_lp_semantics_List_forIn_x27_loop___at___00main_spec__0___redArg___closed__2(void){
_start:
{
lean_object* v___x_1405_; lean_object* v___x_1406_; 
v___x_1405_ = lp_semantics_List_forIn_x27_loop___at___00main_spec__0___redArg___closed__2___boxed__const__1;
v___x_1406_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_1406_, 0, v___x_1405_);
return v___x_1406_;
}
}
static lean_object* _init_lp_semantics_List_forIn_x27_loop___at___00main_spec__0___redArg___closed__3(void){
_start:
{
lean_object* v___x_1407_; lean_object* v___x_1408_; lean_object* v___x_1409_; 
v___x_1407_ = lean_box(0);
v___x_1408_ = lean_obj_once(&lp_semantics_List_forIn_x27_loop___at___00main_spec__0___redArg___closed__2, &lp_semantics_List_forIn_x27_loop___at___00main_spec__0___redArg___closed__2_once, _init_lp_semantics_List_forIn_x27_loop___at___00main_spec__0___redArg___closed__2);
v___x_1409_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_1409_, 0, v___x_1408_);
lean_ctor_set(v___x_1409_, 1, v___x_1407_);
return v___x_1409_;
}
}
LEAN_EXPORT lean_object* lp_semantics_List_forIn_x27_loop___at___00main_spec__0___redArg(lean_object* v___y_1413_, lean_object* v_as_x27_1414_, lean_object* v_b_1415_){
_start:
{
if (lean_obj_tag(v_as_x27_1414_) == 0)
{
lean_object* v___x_1417_; 
lean_dec(v___y_1413_);
v___x_1417_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_1417_, 0, v_b_1415_);
return v___x_1417_;
}
else
{
lean_object* v_head_1418_; lean_object* v_tail_1419_; lean_object* v_fst_1420_; lean_object* v_snd_1421_; lean_object* v___x_1422_; lean_object* v___x_1423_; lean_object* v___x_1424_; 
lean_dec_ref(v_b_1415_);
v_head_1418_ = lean_ctor_get(v_as_x27_1414_, 0);
v_tail_1419_ = lean_ctor_get(v_as_x27_1414_, 1);
v_fst_1420_ = lean_ctor_get(v_head_1418_, 0);
v_snd_1421_ = lean_ctor_get(v_head_1418_, 1);
v___x_1422_ = ((lean_object*)(lp_semantics_List_forIn_x27_loop___at___00main_spec__0___redArg___closed__0));
v___x_1423_ = ((lean_object*)(lp_semantics_List_forIn_x27_loop___at___00main_spec__0___redArg___closed__1));
lean_inc(v___y_1413_);
lean_inc(v_snd_1421_);
v___x_1424_ = lp_semantics_Try_run(v_snd_1421_, v___x_1423_, v___y_1413_);
if (lean_obj_tag(v___x_1424_) == 0)
{
lean_object* v_a_1425_; lean_object* v___x_1427_; uint8_t v_isShared_1428_; uint8_t v_isSharedCheck_1456_; 
v_a_1425_ = lean_ctor_get(v___x_1424_, 0);
v_isSharedCheck_1456_ = !lean_is_exclusive(v___x_1424_);
if (v_isSharedCheck_1456_ == 0)
{
v___x_1427_ = v___x_1424_;
v_isShared_1428_ = v_isSharedCheck_1456_;
goto v_resetjp_1426_;
}
else
{
lean_inc(v_a_1425_);
lean_dec(v___x_1424_);
v___x_1427_ = lean_box(0);
v_isShared_1428_ = v_isSharedCheck_1456_;
goto v_resetjp_1426_;
}
v_resetjp_1426_:
{
lean_object* v_snd_1429_; uint8_t v___x_1430_; 
v_snd_1429_ = lean_ctor_get(v_a_1425_, 1);
v___x_1430_ = lean_unbox(v_snd_1429_);
if (v___x_1430_ == 0)
{
lean_object* v___x_1431_; lean_object* v___x_1433_; 
lean_dec(v_a_1425_);
lean_dec(v___y_1413_);
v___x_1431_ = lean_obj_once(&lp_semantics_List_forIn_x27_loop___at___00main_spec__0___redArg___closed__3, &lp_semantics_List_forIn_x27_loop___at___00main_spec__0___redArg___closed__3_once, _init_lp_semantics_List_forIn_x27_loop___at___00main_spec__0___redArg___closed__3);
if (v_isShared_1428_ == 0)
{
lean_ctor_set(v___x_1427_, 0, v___x_1431_);
v___x_1433_ = v___x_1427_;
goto v_reusejp_1432_;
}
else
{
lean_object* v_reuseFailAlloc_1434_; 
v_reuseFailAlloc_1434_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1434_, 0, v___x_1431_);
v___x_1433_ = v_reuseFailAlloc_1434_;
goto v_reusejp_1432_;
}
v_reusejp_1432_:
{
return v___x_1433_;
}
}
else
{
lean_object* v_fst_1435_; lean_object* v___x_1436_; lean_object* v___x_1437_; lean_object* v___x_1438_; lean_object* v___x_1439_; lean_object* v___x_1440_; lean_object* v___x_1441_; lean_object* v___x_1442_; lean_object* v___x_1443_; lean_object* v___x_1444_; lean_object* v___x_1445_; lean_object* v___x_1446_; 
lean_del_object(v___x_1427_);
v_fst_1435_ = lean_ctor_get(v_a_1425_, 0);
lean_inc(v_fst_1435_);
lean_dec(v_a_1425_);
lean_inc(v___y_1413_);
v___x_1436_ = l_Nat_reprFast(v___y_1413_);
v___x_1437_ = ((lean_object*)(lp_semantics_List_forIn_x27_loop___at___00main_spec__0___redArg___closed__4));
v___x_1438_ = lean_string_append(v___x_1436_, v___x_1437_);
v___x_1439_ = lean_string_append(v___x_1438_, v_fst_1420_);
v___x_1440_ = ((lean_object*)(lp_semantics_List_forIn_x27_loop___at___00main_spec__0___redArg___closed__5));
v___x_1441_ = lean_string_append(v___x_1439_, v___x_1440_);
v___x_1442_ = l_Nat_reprFast(v_fst_1435_);
v___x_1443_ = lean_string_append(v___x_1441_, v___x_1442_);
lean_dec_ref(v___x_1442_);
v___x_1444_ = ((lean_object*)(lp_semantics_List_forIn_x27_loop___at___00main_spec__0___redArg___closed__6));
v___x_1445_ = lean_string_append(v___x_1443_, v___x_1444_);
v___x_1446_ = lp_semantics_IO_println___at___00Try_run_spec__1(v___x_1445_);
if (lean_obj_tag(v___x_1446_) == 0)
{
lean_dec_ref_known(v___x_1446_, 1);
v_as_x27_1414_ = v_tail_1419_;
v_b_1415_ = v___x_1422_;
goto _start;
}
else
{
lean_object* v_a_1448_; lean_object* v___x_1450_; uint8_t v_isShared_1451_; uint8_t v_isSharedCheck_1455_; 
lean_dec(v___y_1413_);
v_a_1448_ = lean_ctor_get(v___x_1446_, 0);
v_isSharedCheck_1455_ = !lean_is_exclusive(v___x_1446_);
if (v_isSharedCheck_1455_ == 0)
{
v___x_1450_ = v___x_1446_;
v_isShared_1451_ = v_isSharedCheck_1455_;
goto v_resetjp_1449_;
}
else
{
lean_inc(v_a_1448_);
lean_dec(v___x_1446_);
v___x_1450_ = lean_box(0);
v_isShared_1451_ = v_isSharedCheck_1455_;
goto v_resetjp_1449_;
}
v_resetjp_1449_:
{
lean_object* v___x_1453_; 
if (v_isShared_1451_ == 0)
{
v___x_1453_ = v___x_1450_;
goto v_reusejp_1452_;
}
else
{
lean_object* v_reuseFailAlloc_1454_; 
v_reuseFailAlloc_1454_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1454_, 0, v_a_1448_);
v___x_1453_ = v_reuseFailAlloc_1454_;
goto v_reusejp_1452_;
}
v_reusejp_1452_:
{
return v___x_1453_;
}
}
}
}
}
}
else
{
lean_object* v_a_1457_; lean_object* v___x_1459_; uint8_t v_isShared_1460_; uint8_t v_isSharedCheck_1464_; 
lean_dec(v___y_1413_);
v_a_1457_ = lean_ctor_get(v___x_1424_, 0);
v_isSharedCheck_1464_ = !lean_is_exclusive(v___x_1424_);
if (v_isSharedCheck_1464_ == 0)
{
v___x_1459_ = v___x_1424_;
v_isShared_1460_ = v_isSharedCheck_1464_;
goto v_resetjp_1458_;
}
else
{
lean_inc(v_a_1457_);
lean_dec(v___x_1424_);
v___x_1459_ = lean_box(0);
v_isShared_1460_ = v_isSharedCheck_1464_;
goto v_resetjp_1458_;
}
v_resetjp_1458_:
{
lean_object* v___x_1462_; 
if (v_isShared_1460_ == 0)
{
v___x_1462_ = v___x_1459_;
goto v_reusejp_1461_;
}
else
{
lean_object* v_reuseFailAlloc_1463_; 
v_reuseFailAlloc_1463_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1463_, 0, v_a_1457_);
v___x_1462_ = v_reuseFailAlloc_1463_;
goto v_reusejp_1461_;
}
v_reusejp_1461_:
{
return v___x_1462_;
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_semantics_List_forIn_x27_loop___at___00main_spec__0___redArg___boxed(lean_object* v___y_1465_, lean_object* v_as_x27_1466_, lean_object* v_b_1467_, lean_object* v___y_1468_){
_start:
{
lean_object* v_res_1469_; 
v_res_1469_ = lp_semantics_List_forIn_x27_loop___at___00main_spec__0___redArg(v___y_1465_, v_as_x27_1466_, v_b_1467_);
lean_dec(v_as_x27_1466_);
return v_res_1469_;
}
}
static lean_object* _init_lp_semantics_main___boxed__const__1(void){
_start:
{
uint32_t v___x_1489_; lean_object* v___x_1490_; 
v___x_1489_ = 0;
v___x_1490_ = lean_box_uint32(v___x_1489_);
return v___x_1490_;
}
}
LEAN_EXPORT lean_object* _lean_main(lean_object* v_args_1491_){
_start:
{
lean_object* v___y_1494_; lean_object* v___x_1570_; 
v___x_1570_ = l_List_head_x3f___redArg(v_args_1491_);
lean_dec(v_args_1491_);
if (lean_obj_tag(v___x_1570_) == 0)
{
goto v___jp_1568_;
}
else
{
lean_object* v_val_1571_; lean_object* v___x_1572_; lean_object* v___x_1573_; lean_object* v___x_1574_; lean_object* v___x_1575_; 
v_val_1571_ = lean_ctor_get(v___x_1570_, 0);
lean_inc(v_val_1571_);
lean_dec_ref_known(v___x_1570_, 1);
v___x_1572_ = lean_unsigned_to_nat(0u);
v___x_1573_ = lean_string_utf8_byte_size(v_val_1571_);
v___x_1574_ = lean_alloc_ctor(0, 3, 0);
lean_ctor_set(v___x_1574_, 0, v_val_1571_);
lean_ctor_set(v___x_1574_, 1, v___x_1572_);
lean_ctor_set(v___x_1574_, 2, v___x_1573_);
v___x_1575_ = l_String_Slice_toNat_x3f(v___x_1574_);
lean_dec_ref_known(v___x_1574_, 3);
if (lean_obj_tag(v___x_1575_) == 0)
{
goto v___jp_1568_;
}
else
{
lean_object* v_val_1576_; 
v_val_1576_ = lean_ctor_get(v___x_1575_, 0);
lean_inc(v_val_1576_);
lean_dec_ref_known(v___x_1575_, 1);
v___y_1494_ = v_val_1576_;
goto v___jp_1493_;
}
}
v___jp_1493_:
{
lean_object* v___x_1495_; lean_object* v___x_1496_; lean_object* v___x_1497_; lean_object* v___x_1498_; 
v___x_1495_ = ((lean_object*)(lp_semantics_main___closed__1));
v___x_1496_ = ((lean_object*)(lp_semantics_main___closed__7));
v___x_1497_ = ((lean_object*)(lp_semantics_List_forIn_x27_loop___at___00main_spec__0___redArg___closed__0));
lean_inc(v___y_1494_);
v___x_1498_ = lp_semantics_List_forIn_x27_loop___at___00main_spec__0___redArg(v___y_1494_, v___x_1496_, v___x_1497_);
if (lean_obj_tag(v___x_1498_) == 0)
{
lean_object* v_a_1499_; lean_object* v___x_1501_; uint8_t v_isShared_1502_; uint8_t v_isSharedCheck_1559_; 
v_a_1499_ = lean_ctor_get(v___x_1498_, 0);
v_isSharedCheck_1559_ = !lean_is_exclusive(v___x_1498_);
if (v_isSharedCheck_1559_ == 0)
{
v___x_1501_ = v___x_1498_;
v_isShared_1502_ = v_isSharedCheck_1559_;
goto v_resetjp_1500_;
}
else
{
lean_inc(v_a_1499_);
lean_dec(v___x_1498_);
v___x_1501_ = lean_box(0);
v_isShared_1502_ = v_isSharedCheck_1559_;
goto v_resetjp_1500_;
}
v_resetjp_1500_:
{
lean_object* v_fst_1503_; 
v_fst_1503_ = lean_ctor_get(v_a_1499_, 0);
lean_inc(v_fst_1503_);
lean_dec(v_a_1499_);
if (lean_obj_tag(v_fst_1503_) == 0)
{
lean_object* v___x_1504_; lean_object* v___x_1505_; 
lean_del_object(v___x_1501_);
v___x_1504_ = ((lean_object*)(lp_semantics_main___closed__8));
v___x_1505_ = lp_semantics_Try_run(v___x_1495_, v___x_1504_, v___y_1494_);
if (lean_obj_tag(v___x_1505_) == 0)
{
lean_object* v_a_1506_; lean_object* v_snd_1507_; uint8_t v___x_1508_; 
v_a_1506_ = lean_ctor_get(v___x_1505_, 0);
lean_inc(v_a_1506_);
lean_dec_ref_known(v___x_1505_, 1);
v_snd_1507_ = lean_ctor_get(v_a_1506_, 1);
lean_inc(v_snd_1507_);
lean_dec(v_a_1506_);
v___x_1508_ = lean_unbox(v_snd_1507_);
lean_dec(v_snd_1507_);
if (v___x_1508_ == 0)
{
lean_object* v___x_1509_; lean_object* v___x_1510_; 
v___x_1509_ = ((lean_object*)(lp_semantics_main___closed__9));
v___x_1510_ = lp_semantics_IO_println___at___00Try_run_spec__1(v___x_1509_);
if (lean_obj_tag(v___x_1510_) == 0)
{
lean_object* v___x_1512_; uint8_t v_isShared_1513_; uint8_t v_isSharedCheck_1518_; 
v_isSharedCheck_1518_ = !lean_is_exclusive(v___x_1510_);
if (v_isSharedCheck_1518_ == 0)
{
lean_object* v_unused_1519_; 
v_unused_1519_ = lean_ctor_get(v___x_1510_, 0);
lean_dec(v_unused_1519_);
v___x_1512_ = v___x_1510_;
v_isShared_1513_ = v_isSharedCheck_1518_;
goto v_resetjp_1511_;
}
else
{
lean_dec(v___x_1510_);
v___x_1512_ = lean_box(0);
v_isShared_1513_ = v_isSharedCheck_1518_;
goto v_resetjp_1511_;
}
v_resetjp_1511_:
{
lean_object* v___x_1514_; lean_object* v___x_1516_; 
v___x_1514_ = lp_semantics_main___boxed__const__1;
if (v_isShared_1513_ == 0)
{
lean_ctor_set(v___x_1512_, 0, v___x_1514_);
v___x_1516_ = v___x_1512_;
goto v_reusejp_1515_;
}
else
{
lean_object* v_reuseFailAlloc_1517_; 
v_reuseFailAlloc_1517_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1517_, 0, v___x_1514_);
v___x_1516_ = v_reuseFailAlloc_1517_;
goto v_reusejp_1515_;
}
v_reusejp_1515_:
{
return v___x_1516_;
}
}
}
else
{
lean_object* v_a_1520_; lean_object* v___x_1522_; uint8_t v_isShared_1523_; uint8_t v_isSharedCheck_1527_; 
v_a_1520_ = lean_ctor_get(v___x_1510_, 0);
v_isSharedCheck_1527_ = !lean_is_exclusive(v___x_1510_);
if (v_isSharedCheck_1527_ == 0)
{
v___x_1522_ = v___x_1510_;
v_isShared_1523_ = v_isSharedCheck_1527_;
goto v_resetjp_1521_;
}
else
{
lean_inc(v_a_1520_);
lean_dec(v___x_1510_);
v___x_1522_ = lean_box(0);
v_isShared_1523_ = v_isSharedCheck_1527_;
goto v_resetjp_1521_;
}
v_resetjp_1521_:
{
lean_object* v___x_1525_; 
if (v_isShared_1523_ == 0)
{
v___x_1525_ = v___x_1522_;
goto v_reusejp_1524_;
}
else
{
lean_object* v_reuseFailAlloc_1526_; 
v_reuseFailAlloc_1526_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1526_, 0, v_a_1520_);
v___x_1525_ = v_reuseFailAlloc_1526_;
goto v_reusejp_1524_;
}
v_reusejp_1524_:
{
return v___x_1525_;
}
}
}
}
else
{
lean_object* v___x_1528_; lean_object* v___x_1529_; 
v___x_1528_ = ((lean_object*)(lp_semantics_main___closed__10));
v___x_1529_ = lp_semantics_IO_println___at___00Try_run_spec__1(v___x_1528_);
if (lean_obj_tag(v___x_1529_) == 0)
{
lean_object* v___x_1531_; uint8_t v_isShared_1532_; uint8_t v_isSharedCheck_1537_; 
v_isSharedCheck_1537_ = !lean_is_exclusive(v___x_1529_);
if (v_isSharedCheck_1537_ == 0)
{
lean_object* v_unused_1538_; 
v_unused_1538_ = lean_ctor_get(v___x_1529_, 0);
lean_dec(v_unused_1538_);
v___x_1531_ = v___x_1529_;
v_isShared_1532_ = v_isSharedCheck_1537_;
goto v_resetjp_1530_;
}
else
{
lean_dec(v___x_1529_);
v___x_1531_ = lean_box(0);
v_isShared_1532_ = v_isSharedCheck_1537_;
goto v_resetjp_1530_;
}
v_resetjp_1530_:
{
lean_object* v___x_1533_; lean_object* v___x_1535_; 
v___x_1533_ = lp_semantics_List_forIn_x27_loop___at___00main_spec__0___redArg___closed__2___boxed__const__1;
if (v_isShared_1532_ == 0)
{
lean_ctor_set(v___x_1531_, 0, v___x_1533_);
v___x_1535_ = v___x_1531_;
goto v_reusejp_1534_;
}
else
{
lean_object* v_reuseFailAlloc_1536_; 
v_reuseFailAlloc_1536_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1536_, 0, v___x_1533_);
v___x_1535_ = v_reuseFailAlloc_1536_;
goto v_reusejp_1534_;
}
v_reusejp_1534_:
{
return v___x_1535_;
}
}
}
else
{
lean_object* v_a_1539_; lean_object* v___x_1541_; uint8_t v_isShared_1542_; uint8_t v_isSharedCheck_1546_; 
v_a_1539_ = lean_ctor_get(v___x_1529_, 0);
v_isSharedCheck_1546_ = !lean_is_exclusive(v___x_1529_);
if (v_isSharedCheck_1546_ == 0)
{
v___x_1541_ = v___x_1529_;
v_isShared_1542_ = v_isSharedCheck_1546_;
goto v_resetjp_1540_;
}
else
{
lean_inc(v_a_1539_);
lean_dec(v___x_1529_);
v___x_1541_ = lean_box(0);
v_isShared_1542_ = v_isSharedCheck_1546_;
goto v_resetjp_1540_;
}
v_resetjp_1540_:
{
lean_object* v___x_1544_; 
if (v_isShared_1542_ == 0)
{
v___x_1544_ = v___x_1541_;
goto v_reusejp_1543_;
}
else
{
lean_object* v_reuseFailAlloc_1545_; 
v_reuseFailAlloc_1545_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1545_, 0, v_a_1539_);
v___x_1544_ = v_reuseFailAlloc_1545_;
goto v_reusejp_1543_;
}
v_reusejp_1543_:
{
return v___x_1544_;
}
}
}
}
}
else
{
lean_object* v_a_1547_; lean_object* v___x_1549_; uint8_t v_isShared_1550_; uint8_t v_isSharedCheck_1554_; 
v_a_1547_ = lean_ctor_get(v___x_1505_, 0);
v_isSharedCheck_1554_ = !lean_is_exclusive(v___x_1505_);
if (v_isSharedCheck_1554_ == 0)
{
v___x_1549_ = v___x_1505_;
v_isShared_1550_ = v_isSharedCheck_1554_;
goto v_resetjp_1548_;
}
else
{
lean_inc(v_a_1547_);
lean_dec(v___x_1505_);
v___x_1549_ = lean_box(0);
v_isShared_1550_ = v_isSharedCheck_1554_;
goto v_resetjp_1548_;
}
v_resetjp_1548_:
{
lean_object* v___x_1552_; 
if (v_isShared_1550_ == 0)
{
v___x_1552_ = v___x_1549_;
goto v_reusejp_1551_;
}
else
{
lean_object* v_reuseFailAlloc_1553_; 
v_reuseFailAlloc_1553_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1553_, 0, v_a_1547_);
v___x_1552_ = v_reuseFailAlloc_1553_;
goto v_reusejp_1551_;
}
v_reusejp_1551_:
{
return v___x_1552_;
}
}
}
}
else
{
lean_object* v_val_1555_; lean_object* v___x_1557_; 
lean_dec(v___y_1494_);
v_val_1555_ = lean_ctor_get(v_fst_1503_, 0);
lean_inc(v_val_1555_);
lean_dec_ref_known(v_fst_1503_, 1);
if (v_isShared_1502_ == 0)
{
lean_ctor_set(v___x_1501_, 0, v_val_1555_);
v___x_1557_ = v___x_1501_;
goto v_reusejp_1556_;
}
else
{
lean_object* v_reuseFailAlloc_1558_; 
v_reuseFailAlloc_1558_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1558_, 0, v_val_1555_);
v___x_1557_ = v_reuseFailAlloc_1558_;
goto v_reusejp_1556_;
}
v_reusejp_1556_:
{
return v___x_1557_;
}
}
}
}
else
{
lean_object* v_a_1560_; lean_object* v___x_1562_; uint8_t v_isShared_1563_; uint8_t v_isSharedCheck_1567_; 
lean_dec(v___y_1494_);
v_a_1560_ = lean_ctor_get(v___x_1498_, 0);
v_isSharedCheck_1567_ = !lean_is_exclusive(v___x_1498_);
if (v_isSharedCheck_1567_ == 0)
{
v___x_1562_ = v___x_1498_;
v_isShared_1563_ = v_isSharedCheck_1567_;
goto v_resetjp_1561_;
}
else
{
lean_inc(v_a_1560_);
lean_dec(v___x_1498_);
v___x_1562_ = lean_box(0);
v_isShared_1563_ = v_isSharedCheck_1567_;
goto v_resetjp_1561_;
}
v_resetjp_1561_:
{
lean_object* v___x_1565_; 
if (v_isShared_1563_ == 0)
{
v___x_1565_ = v___x_1562_;
goto v_reusejp_1564_;
}
else
{
lean_object* v_reuseFailAlloc_1566_; 
v_reuseFailAlloc_1566_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1566_, 0, v_a_1560_);
v___x_1565_ = v_reuseFailAlloc_1566_;
goto v_reusejp_1564_;
}
v_reusejp_1564_:
{
return v___x_1565_;
}
}
}
}
v___jp_1568_:
{
lean_object* v___x_1569_; 
v___x_1569_ = lean_unsigned_to_nat(10000u);
v___y_1494_ = v___x_1569_;
goto v___jp_1493_;
}
}
}
LEAN_EXPORT lean_object* lp_semantics_main___boxed(lean_object* v_args_1577_, lean_object* v_a_1578_){
_start:
{
lean_object* v_res_1579_; 
v_res_1579_ = _lean_main(v_args_1577_);
return v_res_1579_;
}
}
LEAN_EXPORT lean_object* lp_semantics_List_forIn_x27_loop___at___00main_spec__0(lean_object* v___y_1580_, lean_object* v_as_1581_, lean_object* v_as_x27_1582_, lean_object* v_b_1583_, lean_object* v_a_1584_){
_start:
{
lean_object* v___x_1586_; 
v___x_1586_ = lp_semantics_List_forIn_x27_loop___at___00main_spec__0___redArg(v___y_1580_, v_as_x27_1582_, v_b_1583_);
return v___x_1586_;
}
}
LEAN_EXPORT lean_object* lp_semantics_List_forIn_x27_loop___at___00main_spec__0___boxed(lean_object* v___y_1587_, lean_object* v_as_1588_, lean_object* v_as_x27_1589_, lean_object* v_b_1590_, lean_object* v_a_1591_, lean_object* v___y_1592_){
_start:
{
lean_object* v_res_1593_; 
v_res_1593_ = lp_semantics_List_forIn_x27_loop___at___00main_spec__0(v___y_1587_, v_as_1588_, v_as_x27_1589_, v_b_1590_, v_a_1591_);
lean_dec(v_as_x27_1589_);
lean_dec(v_as_1588_);
return v_res_1593_;
}
}
lean_object* initialize_Init(uint8_t builtin);
lean_object* initialize_Init(uint8_t builtin);
lean_object* initialize_semantics_Derive(uint8_t builtin);
void lean_initialize_runtime_module();
static bool _G_initialized = false;
LEAN_EXPORT lean_object* initialize_semantics_Try(uint8_t builtin) {
lean_object * res;
if (_G_initialized) return lean_io_result_mk_ok(lean_box(0));
_G_initialized = true;
lean_initialize_runtime_module();
res = initialize_Init(builtin);
if (lean_io_result_is_error(res)) return res;
lean_dec_ref(res);
res = initialize_Init(builtin);
if (lean_io_result_is_error(res)) return res;
lean_dec_ref(res);
res = initialize_semantics_Derive(builtin);
if (lean_io_result_is_error(res)) return res;
lean_dec_ref(res);
lp_semantics_Try_worlds = _init_lp_semantics_Try_worlds();
lean_mark_persistent(lp_semantics_Try_worlds);
lp_semantics_List_forIn_x27_loop___at___00main_spec__0___redArg___closed__2___boxed__const__1 = _init_lp_semantics_List_forIn_x27_loop___at___00main_spec__0___redArg___closed__2___boxed__const__1();
lean_mark_persistent(lp_semantics_List_forIn_x27_loop___at___00main_spec__0___redArg___closed__2___boxed__const__1);
lp_semantics_main___boxed__const__1 = _init_lp_semantics_main___boxed__const__1();
lean_mark_persistent(lp_semantics_main___boxed__const__1);
return lean_io_result_mk_ok(lean_box(0));
}
char ** lean_setup_args(int argc, char ** argv);
#if defined(WIN32) || defined(_WIN32)
#include <windows.h>
#endif
lean_object* run_main(int argc, char ** argv) {
    lean_object* in = lean_box(0);
    int i = argc;
    while (i > 1) {
      lean_object* n;
      i--;
      n = lean_alloc_ctor(1,2,0); lean_ctor_set(n, 0, lean_mk_string(argv[i])); lean_ctor_set(n, 1, in);
      in = n;
    }
    return _lean_main(in);
}
int main(int argc, char ** argv) {
#if defined(WIN32) || defined(_WIN32)
  SetErrorMode(SEM_FAILCRITICALERRORS);
  SetConsoleOutputCP(CP_UTF8);
#endif
  lean_object* res;
  argv = lean_setup_args(argc, argv);
  res = initialize_semantics_Try(1 /* builtin */);
  lean_io_mark_end_initialization();
  if (lean_io_result_is_ok(res)) {
    lean_dec_ref(res);
    lean_init_task_manager();
    res = lean_run_main(&run_main, argc, argv);
  }
  lean_finalize_task_manager();
  if (lean_io_result_is_ok(res)) {
    int ret = lean_unbox_uint32(lean_io_result_get_value(res));
    lean_dec_ref(res);
    return ret;
  } else {
    lean_io_result_show_error(res);
    lean_dec_ref(res);
    return 1;
  }
}
#ifdef __cplusplus
}
#endif

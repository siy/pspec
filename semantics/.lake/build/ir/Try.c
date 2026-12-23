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
lean_object* l_List_reverse___redArg(lean_object*);
uint8_t lean_string_dec_eq(lean_object*, lean_object*);
lean_object* lp_semantics_PS_derive(lean_object*, lean_object*);
lean_object* l_List_lengthTR___redArg(lean_object*);
lean_object* lean_nat_sub(lean_object*, lean_object*);
lean_object* l_List_drop___redArg(lean_object*, lean_object*);
lean_object* l_List_range(lean_object*);
lean_object* l_Nat_reprFast(lean_object*);
lean_object* lean_string_append(lean_object*, lean_object*);
lean_object* l_stdNext(lean_object*);
lean_object* lean_nat_div(lean_object*, lean_object*);
lean_object* lean_nat_mod(lean_object*, lean_object*);
uint8_t lean_nat_dec_eq(lean_object*, lean_object*);
lean_object* l_List_get_x3fInternal___redArg(lean_object*, lean_object*);
uint8_t lp_semantics_PS_wellFormed(lean_object*);
uint8_t l_List_elem___at___00Lean_Meta_Occurrences_contains_spec__0(lean_object*, lean_object*);
lean_object* lean_nat_add(lean_object*, lean_object*);
lean_object* lp_semantics_PS_ending(lean_object*, lean_object*, lean_object*);
lean_object* lp_semantics_PS_Ending_read(lean_object*);
uint8_t lp_semantics_List_beq___at___00List_elem___at___00PS_derive_spec__4_spec__4(lean_object*, lean_object*);
lean_object* lp_semantics_PS_Told_read(lean_object*, lean_object*, lean_object*);
uint8_t lp_semantics_PS_mayStart(lean_object*, lean_object*, lean_object*, lean_object*);
lean_object* lean_mk_empty_array_with_capacity(lean_object*);
lean_object* lean_array_to_list(lean_object*);
lean_object* l_List_foldl___at___00Array_appendList_spec__0___redArg(lean_object*, lean_object*);
lean_object* lp_semantics_PS_Step_changes___boxed(lean_object*);
uint8_t lp_semantics_PS_at_x3f(lean_object*, lean_object*, lean_object*);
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
static const lean_array_object lp_semantics_Try_histories___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 246}, .m_size = 0, .m_capacity = 0, .m_data = {}};
static const lean_object* lp_semantics_Try_histories___closed__0 = (const lean_object*)&lp_semantics_Try_histories___closed__0_value;
LEAN_EXPORT lean_object* lp_semantics___private_Init_Data_List_Impl_0__List_flatMapTR_go___at___00Try_histories_spec__1(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_Try_histories(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics___private_Init_Data_List_Impl_0__List_flatMapTR_go___at___00Try_subsets_spec__0(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_Try_subsets(lean_object*);
LEAN_EXPORT lean_object* lp_semantics_List_mapTR_loop___at___00Try_check_spec__0(lean_object*, lean_object*, lean_object*);
static const lean_closure_object lp_semantics_List_filterTR_loop___at___00Try_check_spec__2___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_closure_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 245}, .m_fun = (void*)lp_semantics_PS_Step_changes___boxed, .m_arity = 1, .m_num_fixed = 0, .m_objs = {} };
static const lean_object* lp_semantics_List_filterTR_loop___at___00Try_check_spec__2___closed__0 = (const lean_object*)&lp_semantics_List_filterTR_loop___at___00Try_check_spec__2___closed__0_value;
LEAN_EXPORT lean_object* lp_semantics_List_filterTR_loop___at___00Try_check_spec__2(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_List_filterTR_loop___at___00Try_check_spec__2___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_semantics_instBEqOption_beq___at___00Try_check_spec__1(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_instBEqOption_beq___at___00Try_check_spec__1___boxed(lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_semantics_List_forIn_x27_loop___at___00Try_check_spec__3___redArg___lam__0(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_List_forIn_x27_loop___at___00Try_check_spec__3___redArg___lam__0___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_List_forIn_x27_loop___at___00Try_check_spec__3___redArg(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_List_forIn_x27_loop___at___00Try_check_spec__3___redArg___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_List_forIn_x27_loop___at___00List_forIn_x27_loop___at___00Try_check_spec__4_spec__4___redArg(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_List_forIn_x27_loop___at___00List_forIn_x27_loop___at___00Try_check_spec__4_spec__4___redArg___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_List_forIn_x27_loop___at___00Try_check_spec__4___redArg(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_List_forIn_x27_loop___at___00Try_check_spec__4___redArg___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_List_forIn_x27_loop___at___00Try_check_spec__5___redArg(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_List_forIn_x27_loop___at___00Try_check_spec__5___redArg___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_List_forIn_x27_loop___at___00Try_check_spec__6___redArg(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_List_forIn_x27_loop___at___00Try_check_spec__6___redArg___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_ctor_object lp_semantics_Try_check___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 0}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)(((size_t)(0) << 1) | 1))}};
static const lean_object* lp_semantics_Try_check___closed__0 = (const lean_object*)&lp_semantics_Try_check___closed__0_value;
LEAN_EXPORT lean_object* lp_semantics_Try_check(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_List_forIn_x27_loop___at___00Try_check_spec__3(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_List_forIn_x27_loop___at___00Try_check_spec__3___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_List_forIn_x27_loop___at___00Try_check_spec__4(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_List_forIn_x27_loop___at___00Try_check_spec__4___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_List_forIn_x27_loop___at___00Try_check_spec__5(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_List_forIn_x27_loop___at___00Try_check_spec__5___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_List_forIn_x27_loop___at___00Try_check_spec__6(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_List_forIn_x27_loop___at___00Try_check_spec__6___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_List_forIn_x27_loop___at___00List_forIn_x27_loop___at___00Try_check_spec__4_spec__4(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_List_forIn_x27_loop___at___00List_forIn_x27_loop___at___00Try_check_spec__4_spec__4___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_List_mapTR_loop___at___00Try_deriveWrongly_spec__0(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_List_mapTR_loop___at___00Try_deriveWrongly_spec__1(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_Try_deriveWrongly(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_Try_deriveWrongly___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_List_mapTR_loop___at___00Try_deriveForgetful_spec__0(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_Try_deriveForgetful(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_Try_deriveForgetful___boxed(lean_object*, lean_object*);
static const lean_string_object lp_semantics_Try_takePlace___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 6, .m_capacity = 6, .m_length = 5, .m_data = "queue"};
static const lean_object* lp_semantics_Try_takePlace___closed__0 = (const lean_object*)&lp_semantics_Try_takePlace___closed__0_value;
static const lean_string_object lp_semantics_Try_takePlace___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 7, .m_capacity = 7, .m_length = 6, .m_data = "Queued"};
static const lean_object* lp_semantics_Try_takePlace___closed__1 = (const lean_object*)&lp_semantics_Try_takePlace___closed__1_value;
static const lean_ctor_object lp_semantics_Try_takePlace___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)&lp_semantics_Try_takePlace___closed__1_value),((lean_object*)(((size_t)(0) << 1) | 1))}};
static const lean_object* lp_semantics_Try_takePlace___closed__2 = (const lean_object*)&lp_semantics_Try_takePlace___closed__2_value;
static const lean_ctor_object lp_semantics_Try_takePlace___closed__3_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1))}};
static const lean_object* lp_semantics_Try_takePlace___closed__3 = (const lean_object*)&lp_semantics_Try_takePlace___closed__3_value;
static const lean_ctor_object lp_semantics_Try_takePlace___closed__4_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*6 + 0, .m_other = 6, .m_tag = 0}, .m_objs = {((lean_object*)&lp_semantics_Try_takePlace___closed__0_value),((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)&lp_semantics_Try_takePlace___closed__2_value),((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)&lp_semantics_Try_takePlace___closed__3_value),((lean_object*)(((size_t)(0) << 1) | 1))}};
static const lean_object* lp_semantics_Try_takePlace___closed__4 = (const lean_object*)&lp_semantics_Try_takePlace___closed__4_value;
static const lean_string_object lp_semantics_Try_takePlace___closed__5_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 7, .m_capacity = 7, .m_length = 6, .m_data = "accept"};
static const lean_object* lp_semantics_Try_takePlace___closed__5 = (const lean_object*)&lp_semantics_Try_takePlace___closed__5_value;
static const lean_string_object lp_semantics_Try_takePlace___closed__6_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 6, .m_capacity = 6, .m_length = 5, .m_data = "Place"};
static const lean_object* lp_semantics_Try_takePlace___closed__6 = (const lean_object*)&lp_semantics_Try_takePlace___closed__6_value;
static const lean_ctor_object lp_semantics_Try_takePlace___closed__7_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)&lp_semantics_Try_takePlace___closed__6_value),((lean_object*)(((size_t)(0) << 1) | 1))}};
static const lean_object* lp_semantics_Try_takePlace___closed__7 = (const lean_object*)&lp_semantics_Try_takePlace___closed__7_value;
static const lean_ctor_object lp_semantics_Try_takePlace___closed__8_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 1}, .m_objs = {((lean_object*)&lp_semantics_Try_takePlace___closed__2_value)}};
static const lean_object* lp_semantics_Try_takePlace___closed__8 = (const lean_object*)&lp_semantics_Try_takePlace___closed__8_value;
static const lean_ctor_object lp_semantics_Try_takePlace___closed__9_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 1}, .m_objs = {((lean_object*)&lp_semantics_Try_cases___closed__2_value)}};
static const lean_object* lp_semantics_Try_takePlace___closed__9 = (const lean_object*)&lp_semantics_Try_takePlace___closed__9_value;
static const lean_ctor_object lp_semantics_Try_takePlace___closed__10_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*6 + 0, .m_other = 6, .m_tag = 0}, .m_objs = {((lean_object*)&lp_semantics_Try_takePlace___closed__5_value),((lean_object*)&lp_semantics_Try_takePlace___closed__2_value),((lean_object*)&lp_semantics_Try_takePlace___closed__7_value),((lean_object*)&lp_semantics_Try_takePlace___closed__2_value),((lean_object*)&lp_semantics_Try_takePlace___closed__8_value),((lean_object*)&lp_semantics_Try_takePlace___closed__9_value)}};
static const lean_object* lp_semantics_Try_takePlace___closed__10 = (const lean_object*)&lp_semantics_Try_takePlace___closed__10_value;
static const lean_string_object lp_semantics_Try_takePlace___closed__11_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 7, .m_capacity = 7, .m_length = 6, .m_data = "choose"};
static const lean_object* lp_semantics_Try_takePlace___closed__11 = (const lean_object*)&lp_semantics_Try_takePlace___closed__11_value;
static const lean_ctor_object lp_semantics_Try_takePlace___closed__12_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 1}, .m_objs = {((lean_object*)&lp_semantics_Try_cases___closed__4_value)}};
static const lean_object* lp_semantics_Try_takePlace___closed__12 = (const lean_object*)&lp_semantics_Try_takePlace___closed__12_value;
static const lean_ctor_object lp_semantics_Try_takePlace___closed__13_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*6 + 0, .m_other = 6, .m_tag = 0}, .m_objs = {((lean_object*)&lp_semantics_Try_takePlace___closed__11_value),((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)&lp_semantics_Try_takePlace___closed__7_value),((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)&lp_semantics_Try_takePlace___closed__3_value),((lean_object*)&lp_semantics_Try_takePlace___closed__12_value)}};
static const lean_object* lp_semantics_Try_takePlace___closed__13 = (const lean_object*)&lp_semantics_Try_takePlace___closed__13_value;
static const lean_string_object lp_semantics_Try_takePlace___closed__14_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 8, .m_capacity = 8, .m_length = 7, .m_data = "confirm"};
static const lean_object* lp_semantics_Try_takePlace___closed__14 = (const lean_object*)&lp_semantics_Try_takePlace___closed__14_value;
static const lean_string_object lp_semantics_Try_takePlace___closed__15_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 10, .m_capacity = 10, .m_length = 9, .m_data = "Confirmed"};
static const lean_object* lp_semantics_Try_takePlace___closed__15 = (const lean_object*)&lp_semantics_Try_takePlace___closed__15_value;
static const lean_ctor_object lp_semantics_Try_takePlace___closed__16_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)&lp_semantics_Try_takePlace___closed__15_value),((lean_object*)(((size_t)(0) << 1) | 1))}};
static const lean_object* lp_semantics_Try_takePlace___closed__16 = (const lean_object*)&lp_semantics_Try_takePlace___closed__16_value;
static const lean_ctor_object lp_semantics_Try_takePlace___closed__17_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*6 + 0, .m_other = 6, .m_tag = 0}, .m_objs = {((lean_object*)&lp_semantics_Try_takePlace___closed__14_value),((lean_object*)&lp_semantics_Try_takePlace___closed__7_value),((lean_object*)&lp_semantics_Try_takePlace___closed__16_value),((lean_object*)&lp_semantics_Try_takePlace___closed__7_value),((lean_object*)&lp_semantics_Try_takePlace___closed__3_value),((lean_object*)(((size_t)(0) << 1) | 1))}};
static const lean_object* lp_semantics_Try_takePlace___closed__17 = (const lean_object*)&lp_semantics_Try_takePlace___closed__17_value;
static const lean_string_object lp_semantics_Try_takePlace___closed__18_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 5, .m_capacity = 5, .m_length = 4, .m_data = "tell"};
static const lean_object* lp_semantics_Try_takePlace___closed__18 = (const lean_object*)&lp_semantics_Try_takePlace___closed__18_value;
static const lean_ctor_object lp_semantics_Try_takePlace___closed__19_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*6 + 0, .m_other = 6, .m_tag = 0}, .m_objs = {((lean_object*)&lp_semantics_Try_takePlace___closed__18_value),((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)(((size_t)(0) << 1) | 1))}};
static const lean_object* lp_semantics_Try_takePlace___closed__19 = (const lean_object*)&lp_semantics_Try_takePlace___closed__19_value;
static const lean_ctor_object lp_semantics_Try_takePlace___closed__20_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)&lp_semantics_Try_takePlace___closed__19_value),((lean_object*)(((size_t)(0) << 1) | 1))}};
static const lean_object* lp_semantics_Try_takePlace___closed__20 = (const lean_object*)&lp_semantics_Try_takePlace___closed__20_value;
static const lean_ctor_object lp_semantics_Try_takePlace___closed__21_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)&lp_semantics_Try_takePlace___closed__17_value),((lean_object*)&lp_semantics_Try_takePlace___closed__20_value)}};
static const lean_object* lp_semantics_Try_takePlace___closed__21 = (const lean_object*)&lp_semantics_Try_takePlace___closed__21_value;
static const lean_ctor_object lp_semantics_Try_takePlace___closed__22_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)&lp_semantics_Try_takePlace___closed__13_value),((lean_object*)&lp_semantics_Try_takePlace___closed__21_value)}};
static const lean_object* lp_semantics_Try_takePlace___closed__22 = (const lean_object*)&lp_semantics_Try_takePlace___closed__22_value;
static const lean_ctor_object lp_semantics_Try_takePlace___closed__23_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)&lp_semantics_Try_takePlace___closed__10_value),((lean_object*)&lp_semantics_Try_takePlace___closed__22_value)}};
static const lean_object* lp_semantics_Try_takePlace___closed__23 = (const lean_object*)&lp_semantics_Try_takePlace___closed__23_value;
static const lean_ctor_object lp_semantics_Try_takePlace___closed__24_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)&lp_semantics_Try_takePlace___closed__4_value),((lean_object*)&lp_semantics_Try_takePlace___closed__23_value)}};
static const lean_object* lp_semantics_Try_takePlace___closed__24 = (const lean_object*)&lp_semantics_Try_takePlace___closed__24_value;
LEAN_EXPORT const lean_object* lp_semantics_Try_takePlace = (const lean_object*)&lp_semantics_Try_takePlace___closed__24_value;
static const lean_ctor_object lp_semantics_List_mapTR_loop___at___00Try_giveBack_spec__0___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 1}, .m_objs = {((lean_object*)&lp_semantics_Try_takePlace___closed__7_value)}};
static const lean_object* lp_semantics_List_mapTR_loop___at___00Try_giveBack_spec__0___closed__0 = (const lean_object*)&lp_semantics_List_mapTR_loop___at___00Try_giveBack_spec__0___closed__0_value;
LEAN_EXPORT lean_object* lp_semantics_List_mapTR_loop___at___00Try_giveBack_spec__0(lean_object*, lean_object*);
static lean_once_cell_t lp_semantics_Try_giveBack___closed__0_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_semantics_Try_giveBack___closed__0;
LEAN_EXPORT lean_object* lp_semantics_Try_giveBack;
LEAN_EXPORT lean_object* lp_semantics_List_mapTR_loop___at___00Try_deriveWithoutTheWay_spec__0(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_Try_deriveWithoutTheWay(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_Try_deriveWithoutTheWay___boxed(lean_object*, lean_object*);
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
LEAN_EXPORT uint8_t lp_semantics_List_forIn_x27_loop___at___00Try_run_spec__3___redArg___lam__0(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_List_forIn_x27_loop___at___00Try_run_spec__3___redArg___lam__0___boxed(lean_object*, lean_object*);
static const lean_string_object lp_semantics_List_forIn_x27_loop___at___00Try_run_spec__3___redArg___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 6, .m_capacity = 6, .m_length = 5, .m_data = "seed "};
static const lean_object* lp_semantics_List_forIn_x27_loop___at___00Try_run_spec__3___redArg___closed__0 = (const lean_object*)&lp_semantics_List_forIn_x27_loop___at___00Try_run_spec__3___redArg___closed__0_value;
static const lean_string_object lp_semantics_List_forIn_x27_loop___at___00Try_run_spec__3___redArg___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 22, .m_capacity = 22, .m_length = 21, .m_data = " is not well-formed: "};
static const lean_object* lp_semantics_List_forIn_x27_loop___at___00Try_run_spec__3___redArg___closed__1 = (const lean_object*)&lp_semantics_List_forIn_x27_loop___at___00Try_run_spec__3___redArg___closed__1_value;
static const lean_string_object lp_semantics_List_forIn_x27_loop___at___00Try_run_spec__3___redArg___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 3, .m_capacity = 3, .m_length = 2, .m_data = ": "};
static const lean_object* lp_semantics_List_forIn_x27_loop___at___00Try_run_spec__3___redArg___closed__2 = (const lean_object*)&lp_semantics_List_forIn_x27_loop___at___00Try_run_spec__3___redArg___closed__2_value;
static const lean_string_object lp_semantics_List_forIn_x27_loop___at___00Try_run_spec__3___redArg___closed__3_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 14, .m_capacity = 14, .m_length = 13, .m_data = " fails after "};
static const lean_object* lp_semantics_List_forIn_x27_loop___at___00Try_run_spec__3___redArg___closed__3 = (const lean_object*)&lp_semantics_List_forIn_x27_loop___at___00Try_run_spec__3___redArg___closed__3_value;
static const lean_string_object lp_semantics_List_forIn_x27_loop___at___00Try_run_spec__3___redArg___closed__4_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 15, .m_capacity = 15, .m_length = 14, .m_data = ", and undoing "};
static const lean_object* lp_semantics_List_forIn_x27_loop___at___00Try_run_spec__3___redArg___closed__4 = (const lean_object*)&lp_semantics_List_forIn_x27_loop___at___00Try_run_spec__3___redArg___closed__4_value;
static const lean_string_object lp_semantics_List_forIn_x27_loop___at___00Try_run_spec__3___redArg___closed__5_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 8, .m_capacity = 8, .m_length = 7, .m_data = " fails\n"};
static const lean_object* lp_semantics_List_forIn_x27_loop___at___00Try_run_spec__3___redArg___closed__5 = (const lean_object*)&lp_semantics_List_forIn_x27_loop___at___00Try_run_spec__3___redArg___closed__5_value;
static const lean_string_object lp_semantics_List_forIn_x27_loop___at___00Try_run_spec__3___redArg___closed__6_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 7, .m_capacity = 7, .m_length = 6, .m_data = "\ntold "};
static const lean_object* lp_semantics_List_forIn_x27_loop___at___00Try_run_spec__3___redArg___closed__6 = (const lean_object*)&lp_semantics_List_forIn_x27_loop___at___00Try_run_spec__3___redArg___closed__6_value;
static const lean_string_object lp_semantics_List_forIn_x27_loop___at___00Try_run_spec__3___redArg___closed__7_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 7, .m_capacity = 7, .m_length = 6, .m_data = "\ndone "};
static const lean_object* lp_semantics_List_forIn_x27_loop___at___00Try_run_spec__3___redArg___closed__7 = (const lean_object*)&lp_semantics_List_forIn_x27_loop___at___00Try_run_spec__3___redArg___closed__7_value;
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
static const lean_string_object lp_semantics_List_forIn_x27_loop___at___00main_spec__2___redArg___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 19, .m_capacity = 19, .m_length = 18, .m_data = "a derivation that "};
static const lean_object* lp_semantics_List_forIn_x27_loop___at___00main_spec__2___redArg___closed__0 = (const lean_object*)&lp_semantics_List_forIn_x27_loop___at___00main_spec__2___redArg___closed__0_value;
static const lean_string_object lp_semantics_List_forIn_x27_loop___at___00main_spec__2___redArg___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 19, .m_capacity = 19, .m_length = 18, .m_data = " was not found out"};
static const lean_object* lp_semantics_List_forIn_x27_loop___at___00main_spec__2___redArg___closed__1 = (const lean_object*)&lp_semantics_List_forIn_x27_loop___at___00main_spec__2___redArg___closed__1_value;
LEAN_EXPORT lean_object* lp_semantics_List_forIn_x27_loop___at___00main_spec__2___redArg(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_List_forIn_x27_loop___at___00main_spec__2___redArg___boxed(lean_object*, lean_object*, lean_object*);
static const lean_string_object lp_semantics_List_forIn_x27_loop___at___00main_spec__1___redArg___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 11, .m_capacity = 11, .m_length = 10, .m_data = "wrong for "};
static const lean_object* lp_semantics_List_forIn_x27_loop___at___00main_spec__1___redArg___closed__0 = (const lean_object*)&lp_semantics_List_forIn_x27_loop___at___00main_spec__1___redArg___closed__0_value;
LEAN_EXPORT lean_object* lp_semantics_List_forIn_x27_loop___at___00main_spec__1___redArg(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_List_forIn_x27_loop___at___00main_spec__1___redArg___boxed(lean_object*, lean_object*, lean_object*);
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
static lean_once_cell_t lp_semantics_main___closed__8_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_semantics_main___closed__8;
static lean_once_cell_t lp_semantics_main___closed__9_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_semantics_main___closed__9;
static const lean_string_object lp_semantics_main___closed__10_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 22, .m_capacity = 22, .m_length = 21, .m_data = "names one step of two"};
static const lean_object* lp_semantics_main___closed__10 = (const lean_object*)&lp_semantics_main___closed__10_value;
static const lean_closure_object lp_semantics_main___closed__11_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_closure_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 245}, .m_fun = (void*)lp_semantics_Try_deriveWrongly___boxed, .m_arity = 2, .m_num_fixed = 0, .m_objs = {} };
static const lean_object* lp_semantics_main___closed__11 = (const lean_object*)&lp_semantics_main___closed__11_value;
static const lean_ctor_object lp_semantics_main___closed__12_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 0}, .m_objs = {((lean_object*)&lp_semantics_main___closed__11_value),((lean_object*)&lp_semantics_Try_takePlace___closed__24_value)}};
static const lean_object* lp_semantics_main___closed__12 = (const lean_object*)&lp_semantics_main___closed__12_value;
static const lean_ctor_object lp_semantics_main___closed__13_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 0}, .m_objs = {((lean_object*)&lp_semantics_main___closed__10_value),((lean_object*)&lp_semantics_main___closed__12_value)}};
static const lean_object* lp_semantics_main___closed__13 = (const lean_object*)&lp_semantics_main___closed__13_value;
static const lean_string_object lp_semantics_main___closed__14_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 24, .m_capacity = 24, .m_length = 23, .m_data = "forgets what stays gone"};
static const lean_object* lp_semantics_main___closed__14 = (const lean_object*)&lp_semantics_main___closed__14_value;
static const lean_closure_object lp_semantics_main___closed__15_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_closure_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 245}, .m_fun = (void*)lp_semantics_Try_deriveForgetful___boxed, .m_arity = 2, .m_num_fixed = 0, .m_objs = {} };
static const lean_object* lp_semantics_main___closed__15 = (const lean_object*)&lp_semantics_main___closed__15_value;
static lean_once_cell_t lp_semantics_main___closed__16_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_semantics_main___closed__16;
static lean_once_cell_t lp_semantics_main___closed__17_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_semantics_main___closed__17;
static const lean_string_object lp_semantics_main___closed__18_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 26, .m_capacity = 26, .m_length = 25, .m_data = "does not say by which way"};
static const lean_object* lp_semantics_main___closed__18 = (const lean_object*)&lp_semantics_main___closed__18_value;
static const lean_closure_object lp_semantics_main___closed__19_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_closure_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 245}, .m_fun = (void*)lp_semantics_Try_deriveWithoutTheWay___boxed, .m_arity = 2, .m_num_fixed = 0, .m_objs = {} };
static const lean_object* lp_semantics_main___closed__19 = (const lean_object*)&lp_semantics_main___closed__19_value;
static lean_once_cell_t lp_semantics_main___closed__20_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_semantics_main___closed__20;
static lean_once_cell_t lp_semantics_main___closed__21_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_semantics_main___closed__21;
static lean_once_cell_t lp_semantics_main___closed__22_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_semantics_main___closed__22;
static lean_once_cell_t lp_semantics_main___closed__23_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_semantics_main___closed__23;
static lean_once_cell_t lp_semantics_main___closed__24_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_semantics_main___closed__24;
static const lean_string_object lp_semantics_main___closed__25_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 56, .m_capacity = 56, .m_length = 55, .m_data = "three wrong derivations were found out, as they must be"};
static const lean_object* lp_semantics_main___closed__25 = (const lean_object*)&lp_semantics_main___closed__25_value;
LEAN_EXPORT lean_object* lp_semantics_main___boxed__const__1;
LEAN_EXPORT lean_object* _lean_main(lean_object*);
LEAN_EXPORT lean_object* lp_semantics_main___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_List_forIn_x27_loop___at___00main_spec__0(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_List_forIn_x27_loop___at___00main_spec__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_List_forIn_x27_loop___at___00main_spec__1(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_List_forIn_x27_loop___at___00main_spec__1___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_List_forIn_x27_loop___at___00main_spec__2(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_List_forIn_x27_loop___at___00main_spec__2___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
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
lean_dec(v_done_695_);
lean_dec_ref(v_w_694_);
lean_dec(v_p_693_);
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
lean_inc(v_done_695_);
lean_inc_ref(v_w_694_);
lean_inc(v_p_693_);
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
LEAN_EXPORT lean_object* lp_semantics___private_Init_Data_List_Impl_0__List_flatMapTR_go___at___00Try_histories_spec__1(lean_object* v_done_713_, lean_object* v_p_714_, lean_object* v_w_715_, lean_object* v_a_716_, lean_object* v_a_717_){
_start:
{
if (lean_obj_tag(v_a_716_) == 0)
{
lean_object* v___x_718_; 
lean_dec_ref(v_w_715_);
lean_dec(v_p_714_);
lean_dec(v_done_713_);
v___x_718_ = lean_array_to_list(v_a_717_);
return v___x_718_;
}
else
{
lean_object* v_head_719_; lean_object* v_tail_720_; lean_object* v___x_722_; uint8_t v_isShared_723_; uint8_t v_isSharedCheck_730_; 
v_head_719_ = lean_ctor_get(v_a_716_, 0);
v_tail_720_ = lean_ctor_get(v_a_716_, 1);
v_isSharedCheck_730_ = !lean_is_exclusive(v_a_716_);
if (v_isSharedCheck_730_ == 0)
{
v___x_722_ = v_a_716_;
v_isShared_723_ = v_isSharedCheck_730_;
goto v_resetjp_721_;
}
else
{
lean_inc(v_tail_720_);
lean_inc(v_head_719_);
lean_dec(v_a_716_);
v___x_722_ = lean_box(0);
v_isShared_723_ = v_isSharedCheck_730_;
goto v_resetjp_721_;
}
v_resetjp_721_:
{
lean_object* v___x_725_; 
lean_inc(v_done_713_);
if (v_isShared_723_ == 0)
{
lean_ctor_set(v___x_722_, 1, v_done_713_);
v___x_725_ = v___x_722_;
goto v_reusejp_724_;
}
else
{
lean_object* v_reuseFailAlloc_729_; 
v_reuseFailAlloc_729_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v_reuseFailAlloc_729_, 0, v_head_719_);
lean_ctor_set(v_reuseFailAlloc_729_, 1, v_done_713_);
v___x_725_ = v_reuseFailAlloc_729_;
goto v_reusejp_724_;
}
v_reusejp_724_:
{
lean_object* v___x_726_; lean_object* v___x_727_; 
lean_inc_ref(v_w_715_);
lean_inc(v_p_714_);
v___x_726_ = lp_semantics_Try_histories(v_p_714_, v_w_715_, v___x_725_);
v___x_727_ = l_List_foldl___at___00Array_appendList_spec__0___redArg(v_a_717_, v___x_726_);
v_a_716_ = v_tail_720_;
v_a_717_ = v___x_727_;
goto _start;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_semantics_Try_histories(lean_object* v_p_731_, lean_object* v_w_732_, lean_object* v_done_733_){
_start:
{
lean_object* v___x_734_; lean_object* v___x_735_; lean_object* v___x_736_; lean_object* v___x_737_; lean_object* v___x_738_; lean_object* v___x_739_; lean_object* v___x_740_; 
v___x_734_ = l_List_lengthTR___redArg(v_p_731_);
v___x_735_ = l_List_range(v___x_734_);
v___x_736_ = lean_box(0);
lean_inc_n(v_done_733_, 2);
lean_inc_ref(v_w_732_);
lean_inc(v_p_731_);
v___x_737_ = lp_semantics_List_filterTR_loop___at___00Try_histories_spec__0(v_p_731_, v_w_732_, v_done_733_, v___x_735_, v___x_736_);
v___x_738_ = ((lean_object*)(lp_semantics_Try_histories___closed__0));
v___x_739_ = lp_semantics___private_Init_Data_List_Impl_0__List_flatMapTR_go___at___00Try_histories_spec__1(v_done_733_, v_p_731_, v_w_732_, v___x_737_, v___x_738_);
v___x_740_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_740_, 0, v_done_733_);
lean_ctor_set(v___x_740_, 1, v___x_739_);
return v___x_740_;
}
}
LEAN_EXPORT lean_object* lp_semantics___private_Init_Data_List_Impl_0__List_flatMapTR_go___at___00Try_subsets_spec__0(lean_object* v_head_741_, lean_object* v_a_742_, lean_object* v_a_743_){
_start:
{
if (lean_obj_tag(v_a_742_) == 0)
{
lean_object* v___x_744_; 
lean_dec(v_head_741_);
v___x_744_ = lean_array_to_list(v_a_743_);
return v___x_744_;
}
else
{
lean_object* v_head_745_; lean_object* v_tail_746_; lean_object* v___x_748_; uint8_t v_isShared_749_; uint8_t v_isSharedCheck_758_; 
v_head_745_ = lean_ctor_get(v_a_742_, 0);
v_tail_746_ = lean_ctor_get(v_a_742_, 1);
v_isSharedCheck_758_ = !lean_is_exclusive(v_a_742_);
if (v_isSharedCheck_758_ == 0)
{
v___x_748_ = v_a_742_;
v_isShared_749_ = v_isSharedCheck_758_;
goto v_resetjp_747_;
}
else
{
lean_inc(v_tail_746_);
lean_inc(v_head_745_);
lean_dec(v_a_742_);
v___x_748_ = lean_box(0);
v_isShared_749_ = v_isSharedCheck_758_;
goto v_resetjp_747_;
}
v_resetjp_747_:
{
lean_object* v___x_751_; 
lean_inc(v_head_745_);
lean_inc(v_head_741_);
if (v_isShared_749_ == 0)
{
lean_ctor_set(v___x_748_, 1, v_head_745_);
lean_ctor_set(v___x_748_, 0, v_head_741_);
v___x_751_ = v___x_748_;
goto v_reusejp_750_;
}
else
{
lean_object* v_reuseFailAlloc_757_; 
v_reuseFailAlloc_757_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v_reuseFailAlloc_757_, 0, v_head_741_);
lean_ctor_set(v_reuseFailAlloc_757_, 1, v_head_745_);
v___x_751_ = v_reuseFailAlloc_757_;
goto v_reusejp_750_;
}
v_reusejp_750_:
{
lean_object* v___x_752_; lean_object* v___x_753_; lean_object* v___x_754_; lean_object* v___x_755_; 
v___x_752_ = lean_box(0);
v___x_753_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_753_, 0, v___x_751_);
lean_ctor_set(v___x_753_, 1, v___x_752_);
v___x_754_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_754_, 0, v_head_745_);
lean_ctor_set(v___x_754_, 1, v___x_753_);
v___x_755_ = l_List_foldl___at___00Array_appendList_spec__0___redArg(v_a_743_, v___x_754_);
v_a_742_ = v_tail_746_;
v_a_743_ = v___x_755_;
goto _start;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_semantics_Try_subsets(lean_object* v_x_759_){
_start:
{
if (lean_obj_tag(v_x_759_) == 0)
{
lean_object* v___x_760_; lean_object* v___x_761_; 
v___x_760_ = lean_box(0);
v___x_761_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_761_, 0, v_x_759_);
lean_ctor_set(v___x_761_, 1, v___x_760_);
return v___x_761_;
}
else
{
lean_object* v_head_762_; lean_object* v_tail_763_; lean_object* v___x_764_; lean_object* v___x_765_; lean_object* v___x_766_; 
v_head_762_ = lean_ctor_get(v_x_759_, 0);
lean_inc(v_head_762_);
v_tail_763_ = lean_ctor_get(v_x_759_, 1);
lean_inc(v_tail_763_);
lean_dec_ref_known(v_x_759_, 2);
v___x_764_ = lp_semantics_Try_subsets(v_tail_763_);
v___x_765_ = ((lean_object*)(lp_semantics_Try_histories___closed__0));
v___x_766_ = lp_semantics___private_Init_Data_List_Impl_0__List_flatMapTR_go___at___00Try_subsets_spec__0(v_head_762_, v___x_764_, v___x_765_);
return v___x_766_;
}
}
}
LEAN_EXPORT lean_object* lp_semantics_List_mapTR_loop___at___00Try_check_spec__0(lean_object* v___x_767_, lean_object* v_a_768_, lean_object* v_a_769_){
_start:
{
if (lean_obj_tag(v_a_768_) == 0)
{
lean_object* v___x_770_; 
lean_dec_ref(v___x_767_);
v___x_770_ = l_List_reverse___redArg(v_a_769_);
return v___x_770_;
}
else
{
lean_object* v_head_771_; lean_object* v_tail_772_; lean_object* v___x_774_; uint8_t v_isShared_775_; uint8_t v_isSharedCheck_781_; 
v_head_771_ = lean_ctor_get(v_a_768_, 0);
v_tail_772_ = lean_ctor_get(v_a_768_, 1);
v_isSharedCheck_781_ = !lean_is_exclusive(v_a_768_);
if (v_isSharedCheck_781_ == 0)
{
v___x_774_ = v_a_768_;
v_isShared_775_ = v_isSharedCheck_781_;
goto v_resetjp_773_;
}
else
{
lean_inc(v_tail_772_);
lean_inc(v_head_771_);
lean_dec(v_a_768_);
v___x_774_ = lean_box(0);
v_isShared_775_ = v_isSharedCheck_781_;
goto v_resetjp_773_;
}
v_resetjp_773_:
{
lean_object* v___x_776_; lean_object* v___x_778_; 
lean_inc_ref(v___x_767_);
v___x_776_ = lean_apply_1(v___x_767_, v_head_771_);
if (v_isShared_775_ == 0)
{
lean_ctor_set(v___x_774_, 1, v_a_769_);
lean_ctor_set(v___x_774_, 0, v___x_776_);
v___x_778_ = v___x_774_;
goto v_reusejp_777_;
}
else
{
lean_object* v_reuseFailAlloc_780_; 
v_reuseFailAlloc_780_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v_reuseFailAlloc_780_, 0, v___x_776_);
lean_ctor_set(v_reuseFailAlloc_780_, 1, v_a_769_);
v___x_778_ = v_reuseFailAlloc_780_;
goto v_reusejp_777_;
}
v_reusejp_777_:
{
v_a_768_ = v_tail_772_;
v_a_769_ = v___x_778_;
goto _start;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_semantics_List_filterTR_loop___at___00Try_check_spec__2(lean_object* v_p_783_, lean_object* v_a_784_, lean_object* v_a_785_){
_start:
{
if (lean_obj_tag(v_a_784_) == 0)
{
lean_object* v___x_786_; 
v___x_786_ = l_List_reverse___redArg(v_a_785_);
return v___x_786_;
}
else
{
lean_object* v_head_787_; lean_object* v_tail_788_; lean_object* v___x_790_; uint8_t v_isShared_791_; uint8_t v_isSharedCheck_799_; 
v_head_787_ = lean_ctor_get(v_a_784_, 0);
v_tail_788_ = lean_ctor_get(v_a_784_, 1);
v_isSharedCheck_799_ = !lean_is_exclusive(v_a_784_);
if (v_isSharedCheck_799_ == 0)
{
v___x_790_ = v_a_784_;
v_isShared_791_ = v_isSharedCheck_799_;
goto v_resetjp_789_;
}
else
{
lean_inc(v_tail_788_);
lean_inc(v_head_787_);
lean_dec(v_a_784_);
v___x_790_ = lean_box(0);
v_isShared_791_ = v_isSharedCheck_799_;
goto v_resetjp_789_;
}
v_resetjp_789_:
{
lean_object* v___f_792_; uint8_t v___x_793_; 
v___f_792_ = ((lean_object*)(lp_semantics_List_filterTR_loop___at___00Try_check_spec__2___closed__0));
lean_inc(v_head_787_);
v___x_793_ = lp_semantics_PS_at_x3f(v_p_783_, v_head_787_, v___f_792_);
if (v___x_793_ == 0)
{
lean_del_object(v___x_790_);
lean_dec(v_head_787_);
v_a_784_ = v_tail_788_;
goto _start;
}
else
{
lean_object* v___x_796_; 
if (v_isShared_791_ == 0)
{
lean_ctor_set(v___x_790_, 1, v_a_785_);
v___x_796_ = v___x_790_;
goto v_reusejp_795_;
}
else
{
lean_object* v_reuseFailAlloc_798_; 
v_reuseFailAlloc_798_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v_reuseFailAlloc_798_, 0, v_head_787_);
lean_ctor_set(v_reuseFailAlloc_798_, 1, v_a_785_);
v___x_796_ = v_reuseFailAlloc_798_;
goto v_reusejp_795_;
}
v_reusejp_795_:
{
v_a_784_ = v_tail_788_;
v_a_785_ = v___x_796_;
goto _start;
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_semantics_List_filterTR_loop___at___00Try_check_spec__2___boxed(lean_object* v_p_800_, lean_object* v_a_801_, lean_object* v_a_802_){
_start:
{
lean_object* v_res_803_; 
v_res_803_ = lp_semantics_List_filterTR_loop___at___00Try_check_spec__2(v_p_800_, v_a_801_, v_a_802_);
lean_dec(v_p_800_);
return v_res_803_;
}
}
LEAN_EXPORT uint8_t lp_semantics_instBEqOption_beq___at___00Try_check_spec__1(lean_object* v_x_804_, lean_object* v_x_805_){
_start:
{
if (lean_obj_tag(v_x_804_) == 0)
{
if (lean_obj_tag(v_x_805_) == 0)
{
uint8_t v___x_806_; 
v___x_806_ = 1;
return v___x_806_;
}
else
{
uint8_t v___x_807_; 
v___x_807_ = 0;
return v___x_807_;
}
}
else
{
if (lean_obj_tag(v_x_805_) == 0)
{
uint8_t v___x_808_; 
v___x_808_ = 0;
return v___x_808_;
}
else
{
lean_object* v_val_809_; lean_object* v_val_810_; lean_object* v_fst_811_; lean_object* v_snd_812_; lean_object* v_fst_813_; lean_object* v_snd_814_; uint8_t v___x_815_; 
v_val_809_ = lean_ctor_get(v_x_804_, 0);
v_val_810_ = lean_ctor_get(v_x_805_, 0);
v_fst_811_ = lean_ctor_get(v_val_809_, 0);
v_snd_812_ = lean_ctor_get(v_val_809_, 1);
v_fst_813_ = lean_ctor_get(v_val_810_, 0);
v_snd_814_ = lean_ctor_get(v_val_810_, 1);
v___x_815_ = lp_semantics_List_beq___at___00List_elem___at___00PS_derive_spec__4_spec__4(v_fst_811_, v_fst_813_);
if (v___x_815_ == 0)
{
return v___x_815_;
}
else
{
uint8_t v___x_816_; 
v___x_816_ = lp_semantics_List_beq___at___00List_elem___at___00PS_derive_spec__4_spec__4(v_snd_812_, v_snd_814_);
return v___x_816_;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_semantics_instBEqOption_beq___at___00Try_check_spec__1___boxed(lean_object* v_x_817_, lean_object* v_x_818_){
_start:
{
uint8_t v_res_819_; lean_object* v_r_820_; 
v_res_819_ = lp_semantics_instBEqOption_beq___at___00Try_check_spec__1(v_x_817_, v_x_818_);
lean_dec(v_x_818_);
lean_dec(v_x_817_);
v_r_820_ = lean_box(v_res_819_);
return v_r_820_;
}
}
LEAN_EXPORT uint8_t lp_semantics_List_forIn_x27_loop___at___00Try_check_spec__3___redArg___lam__0(lean_object* v_head_821_, lean_object* v___y_822_){
_start:
{
uint8_t v___x_823_; 
v___x_823_ = l_List_elem___at___00Lean_Meta_Occurrences_contains_spec__0(v___y_822_, v_head_821_);
return v___x_823_;
}
}
LEAN_EXPORT lean_object* lp_semantics_List_forIn_x27_loop___at___00Try_check_spec__3___redArg___lam__0___boxed(lean_object* v_head_824_, lean_object* v___y_825_){
_start:
{
uint8_t v_res_826_; lean_object* v_r_827_; 
v_res_826_ = lp_semantics_List_forIn_x27_loop___at___00Try_check_spec__3___redArg___lam__0(v_head_824_, v___y_825_);
lean_dec(v___y_825_);
lean_dec(v_head_824_);
v_r_827_ = lean_box(v_res_826_);
return v_r_827_;
}
}
LEAN_EXPORT lean_object* lp_semantics_List_forIn_x27_loop___at___00Try_check_spec__3___redArg(lean_object* v_p_828_, lean_object* v_a_829_, lean_object* v_a_830_, lean_object* v_told_831_, lean_object* v_as_x27_832_, lean_object* v_b_833_){
_start:
{
if (lean_obj_tag(v_as_x27_832_) == 0)
{
lean_dec(v_a_830_);
lean_dec(v_a_829_);
return v_b_833_;
}
else
{
lean_object* v_head_834_; lean_object* v_tail_835_; lean_object* v_snd_836_; lean_object* v___x_838_; uint8_t v_isShared_839_; uint8_t v_isSharedCheck_864_; 
v_head_834_ = lean_ctor_get(v_as_x27_832_, 0);
v_tail_835_ = lean_ctor_get(v_as_x27_832_, 1);
v_snd_836_ = lean_ctor_get(v_b_833_, 1);
v_isSharedCheck_864_ = !lean_is_exclusive(v_b_833_);
if (v_isSharedCheck_864_ == 0)
{
lean_object* v_unused_865_; 
v_unused_865_ = lean_ctor_get(v_b_833_, 0);
lean_dec(v_unused_865_);
v___x_838_ = v_b_833_;
v_isShared_839_ = v_isSharedCheck_864_;
goto v_resetjp_837_;
}
else
{
lean_inc(v_snd_836_);
lean_dec(v_b_833_);
v___x_838_ = lean_box(0);
v_isShared_839_ = v_isSharedCheck_864_;
goto v_resetjp_837_;
}
v_resetjp_837_:
{
lean_object* v___x_840_; lean_object* v___f_841_; lean_object* v___x_842_; lean_object* v___x_843_; lean_object* v___y_845_; lean_object* v___x_861_; 
v___x_840_ = lean_box(0);
lean_inc(v_head_834_);
v___f_841_ = lean_alloc_closure((void*)(lp_semantics_List_forIn_x27_loop___at___00Try_check_spec__3___redArg___lam__0___boxed), 2, 1);
lean_closure_set(v___f_841_, 0, v_head_834_);
v___x_842_ = lean_unsigned_to_nat(1u);
v___x_843_ = lean_nat_add(v_snd_836_, v___x_842_);
lean_dec(v_snd_836_);
lean_inc(v_a_830_);
v___x_861_ = l_List_get_x3fInternal___redArg(v_told_831_, v_a_830_);
if (lean_obj_tag(v___x_861_) == 0)
{
v___y_845_ = v___x_840_;
goto v___jp_844_;
}
else
{
lean_object* v_val_862_; lean_object* v___x_863_; 
v_val_862_ = lean_ctor_get(v___x_861_, 0);
lean_inc(v_val_862_);
lean_dec_ref_known(v___x_861_, 1);
lean_inc_ref(v___f_841_);
v___x_863_ = lp_semantics_PS_Told_read(v_a_829_, v___f_841_, v_val_862_);
v___y_845_ = v___x_863_;
goto v___jp_844_;
}
v___jp_844_:
{
lean_object* v___x_846_; lean_object* v___x_847_; uint8_t v___x_848_; 
lean_inc(v_a_829_);
v___x_846_ = lp_semantics_PS_ending(v_p_828_, v_a_829_, v___f_841_);
v___x_847_ = lp_semantics_PS_Ending_read(v___x_846_);
v___x_848_ = lp_semantics_instBEqOption_beq___at___00Try_check_spec__1(v___y_845_, v___x_847_);
lean_dec(v___x_847_);
lean_dec(v___y_845_);
if (v___x_848_ == 0)
{
lean_object* v___x_850_; 
lean_inc(v_head_834_);
if (v_isShared_839_ == 0)
{
lean_ctor_set(v___x_838_, 1, v_head_834_);
lean_ctor_set(v___x_838_, 0, v_a_829_);
v___x_850_ = v___x_838_;
goto v_reusejp_849_;
}
else
{
lean_object* v_reuseFailAlloc_856_; 
v_reuseFailAlloc_856_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_856_, 0, v_a_829_);
lean_ctor_set(v_reuseFailAlloc_856_, 1, v_head_834_);
v___x_850_ = v_reuseFailAlloc_856_;
goto v_reusejp_849_;
}
v_reusejp_849_:
{
lean_object* v___x_851_; lean_object* v___x_852_; lean_object* v___x_853_; lean_object* v___x_854_; lean_object* v___x_855_; 
v___x_851_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_851_, 0, v_a_830_);
lean_ctor_set(v___x_851_, 1, v___x_850_);
v___x_852_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_852_, 0, v___x_851_);
lean_inc(v___x_843_);
v___x_853_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_853_, 0, v___x_843_);
lean_ctor_set(v___x_853_, 1, v___x_852_);
v___x_854_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_854_, 0, v___x_853_);
v___x_855_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_855_, 0, v___x_854_);
lean_ctor_set(v___x_855_, 1, v___x_843_);
return v___x_855_;
}
}
else
{
lean_object* v___x_858_; 
if (v_isShared_839_ == 0)
{
lean_ctor_set(v___x_838_, 1, v___x_843_);
lean_ctor_set(v___x_838_, 0, v___x_840_);
v___x_858_ = v___x_838_;
goto v_reusejp_857_;
}
else
{
lean_object* v_reuseFailAlloc_860_; 
v_reuseFailAlloc_860_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_860_, 0, v___x_840_);
lean_ctor_set(v_reuseFailAlloc_860_, 1, v___x_843_);
v___x_858_ = v_reuseFailAlloc_860_;
goto v_reusejp_857_;
}
v_reusejp_857_:
{
v_as_x27_832_ = v_tail_835_;
v_b_833_ = v___x_858_;
goto _start;
}
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_semantics_List_forIn_x27_loop___at___00Try_check_spec__3___redArg___boxed(lean_object* v_p_866_, lean_object* v_a_867_, lean_object* v_a_868_, lean_object* v_told_869_, lean_object* v_as_x27_870_, lean_object* v_b_871_){
_start:
{
lean_object* v_res_872_; 
v_res_872_ = lp_semantics_List_forIn_x27_loop___at___00Try_check_spec__3___redArg(v_p_866_, v_a_867_, v_a_868_, v_told_869_, v_as_x27_870_, v_b_871_);
lean_dec(v_as_x27_870_);
lean_dec(v_told_869_);
lean_dec(v_p_866_);
return v_res_872_;
}
}
LEAN_EXPORT lean_object* lp_semantics_List_forIn_x27_loop___at___00List_forIn_x27_loop___at___00Try_check_spec__4_spec__4___redArg(lean_object* v_p_873_, lean_object* v_a_874_, lean_object* v_a_875_, lean_object* v_told_876_, lean_object* v_as_x27_877_, lean_object* v_b_878_){
_start:
{
if (lean_obj_tag(v_as_x27_877_) == 0)
{
lean_dec(v_a_875_);
lean_dec_ref(v_a_874_);
lean_dec(v_p_873_);
return v_b_878_;
}
else
{
lean_object* v_head_879_; lean_object* v_tail_880_; lean_object* v_snd_881_; lean_object* v___x_883_; uint8_t v_isShared_884_; uint8_t v_isSharedCheck_918_; 
v_head_879_ = lean_ctor_get(v_as_x27_877_, 0);
v_tail_880_ = lean_ctor_get(v_as_x27_877_, 1);
v_snd_881_ = lean_ctor_get(v_b_878_, 1);
v_isSharedCheck_918_ = !lean_is_exclusive(v_b_878_);
if (v_isSharedCheck_918_ == 0)
{
lean_object* v_unused_919_; 
v_unused_919_ = lean_ctor_get(v_b_878_, 0);
lean_dec(v_unused_919_);
v___x_883_ = v_b_878_;
v_isShared_884_ = v_isSharedCheck_918_;
goto v_resetjp_882_;
}
else
{
lean_inc(v_snd_881_);
lean_dec(v_b_878_);
v___x_883_ = lean_box(0);
v_isShared_884_ = v_isSharedCheck_918_;
goto v_resetjp_882_;
}
v_resetjp_882_:
{
lean_object* v___x_885_; uint8_t v___x_886_; 
v___x_885_ = lean_box(0);
lean_inc(v_head_879_);
lean_inc(v_a_875_);
lean_inc_ref(v_a_874_);
lean_inc(v_p_873_);
v___x_886_ = lp_semantics_PS_mayStart(v_p_873_, v_a_874_, v_a_875_, v_head_879_);
if (v___x_886_ == 0)
{
lean_object* v___x_888_; 
if (v_isShared_884_ == 0)
{
lean_ctor_set(v___x_883_, 0, v___x_885_);
v___x_888_ = v___x_883_;
goto v_reusejp_887_;
}
else
{
lean_object* v_reuseFailAlloc_890_; 
v_reuseFailAlloc_890_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_890_, 0, v___x_885_);
lean_ctor_set(v_reuseFailAlloc_890_, 1, v_snd_881_);
v___x_888_ = v_reuseFailAlloc_890_;
goto v_reusejp_887_;
}
v_reusejp_887_:
{
v_as_x27_877_ = v_tail_880_;
v_b_878_ = v___x_888_;
goto _start;
}
}
else
{
lean_object* v___x_891_; lean_object* v___x_892_; lean_object* v___x_893_; lean_object* v___x_895_; 
v___x_891_ = lean_box(0);
lean_inc(v_a_875_);
v___x_892_ = lp_semantics_List_filterTR_loop___at___00Try_check_spec__2(v_p_873_, v_a_875_, v___x_891_);
v___x_893_ = lp_semantics_Try_subsets(v___x_892_);
if (v_isShared_884_ == 0)
{
lean_ctor_set(v___x_883_, 0, v___x_885_);
v___x_895_ = v___x_883_;
goto v_reusejp_894_;
}
else
{
lean_object* v_reuseFailAlloc_917_; 
v_reuseFailAlloc_917_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_917_, 0, v___x_885_);
lean_ctor_set(v_reuseFailAlloc_917_, 1, v_snd_881_);
v___x_895_ = v_reuseFailAlloc_917_;
goto v_reusejp_894_;
}
v_reusejp_894_:
{
lean_object* v___x_896_; lean_object* v_fst_897_; 
lean_inc(v_head_879_);
lean_inc(v_a_875_);
v___x_896_ = lp_semantics_List_forIn_x27_loop___at___00Try_check_spec__3___redArg(v_p_873_, v_a_875_, v_head_879_, v_told_876_, v___x_893_, v___x_895_);
lean_dec(v___x_893_);
v_fst_897_ = lean_ctor_get(v___x_896_, 0);
if (lean_obj_tag(v_fst_897_) == 0)
{
lean_object* v_snd_898_; lean_object* v___x_900_; uint8_t v_isShared_901_; uint8_t v_isSharedCheck_906_; 
v_snd_898_ = lean_ctor_get(v___x_896_, 1);
v_isSharedCheck_906_ = !lean_is_exclusive(v___x_896_);
if (v_isSharedCheck_906_ == 0)
{
lean_object* v_unused_907_; 
v_unused_907_ = lean_ctor_get(v___x_896_, 0);
lean_dec(v_unused_907_);
v___x_900_ = v___x_896_;
v_isShared_901_ = v_isSharedCheck_906_;
goto v_resetjp_899_;
}
else
{
lean_inc(v_snd_898_);
lean_dec(v___x_896_);
v___x_900_ = lean_box(0);
v_isShared_901_ = v_isSharedCheck_906_;
goto v_resetjp_899_;
}
v_resetjp_899_:
{
lean_object* v___x_903_; 
if (v_isShared_901_ == 0)
{
lean_ctor_set(v___x_900_, 0, v___x_885_);
v___x_903_ = v___x_900_;
goto v_reusejp_902_;
}
else
{
lean_object* v_reuseFailAlloc_905_; 
v_reuseFailAlloc_905_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_905_, 0, v___x_885_);
lean_ctor_set(v_reuseFailAlloc_905_, 1, v_snd_898_);
v___x_903_ = v_reuseFailAlloc_905_;
goto v_reusejp_902_;
}
v_reusejp_902_:
{
v_as_x27_877_ = v_tail_880_;
v_b_878_ = v___x_903_;
goto _start;
}
}
}
else
{
lean_object* v_snd_908_; lean_object* v___x_910_; uint8_t v_isShared_911_; uint8_t v_isSharedCheck_915_; 
lean_inc_ref(v_fst_897_);
lean_dec(v_a_875_);
lean_dec_ref(v_a_874_);
lean_dec(v_p_873_);
v_snd_908_ = lean_ctor_get(v___x_896_, 1);
v_isSharedCheck_915_ = !lean_is_exclusive(v___x_896_);
if (v_isSharedCheck_915_ == 0)
{
lean_object* v_unused_916_; 
v_unused_916_ = lean_ctor_get(v___x_896_, 0);
lean_dec(v_unused_916_);
v___x_910_ = v___x_896_;
v_isShared_911_ = v_isSharedCheck_915_;
goto v_resetjp_909_;
}
else
{
lean_inc(v_snd_908_);
lean_dec(v___x_896_);
v___x_910_ = lean_box(0);
v_isShared_911_ = v_isSharedCheck_915_;
goto v_resetjp_909_;
}
v_resetjp_909_:
{
lean_object* v___x_913_; 
if (v_isShared_911_ == 0)
{
v___x_913_ = v___x_910_;
goto v_reusejp_912_;
}
else
{
lean_object* v_reuseFailAlloc_914_; 
v_reuseFailAlloc_914_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_914_, 0, v_fst_897_);
lean_ctor_set(v_reuseFailAlloc_914_, 1, v_snd_908_);
v___x_913_ = v_reuseFailAlloc_914_;
goto v_reusejp_912_;
}
v_reusejp_912_:
{
return v___x_913_;
}
}
}
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_semantics_List_forIn_x27_loop___at___00List_forIn_x27_loop___at___00Try_check_spec__4_spec__4___redArg___boxed(lean_object* v_p_920_, lean_object* v_a_921_, lean_object* v_a_922_, lean_object* v_told_923_, lean_object* v_as_x27_924_, lean_object* v_b_925_){
_start:
{
lean_object* v_res_926_; 
v_res_926_ = lp_semantics_List_forIn_x27_loop___at___00List_forIn_x27_loop___at___00Try_check_spec__4_spec__4___redArg(v_p_920_, v_a_921_, v_a_922_, v_told_923_, v_as_x27_924_, v_b_925_);
lean_dec(v_as_x27_924_);
lean_dec(v_told_923_);
return v_res_926_;
}
}
LEAN_EXPORT lean_object* lp_semantics_List_forIn_x27_loop___at___00Try_check_spec__4___redArg(lean_object* v_p_927_, lean_object* v_a_928_, lean_object* v_told_929_, lean_object* v_a_930_, lean_object* v_as_931_, lean_object* v_as_x27_932_, lean_object* v_b_933_){
_start:
{
if (lean_obj_tag(v_as_x27_932_) == 0)
{
lean_dec_ref(v_a_930_);
lean_dec(v_a_928_);
lean_dec(v_p_927_);
return v_b_933_;
}
else
{
lean_object* v_head_934_; lean_object* v_tail_935_; lean_object* v_snd_936_; lean_object* v___x_938_; uint8_t v_isShared_939_; uint8_t v_isSharedCheck_973_; 
v_head_934_ = lean_ctor_get(v_as_x27_932_, 0);
v_tail_935_ = lean_ctor_get(v_as_x27_932_, 1);
v_snd_936_ = lean_ctor_get(v_b_933_, 1);
v_isSharedCheck_973_ = !lean_is_exclusive(v_b_933_);
if (v_isSharedCheck_973_ == 0)
{
lean_object* v_unused_974_; 
v_unused_974_ = lean_ctor_get(v_b_933_, 0);
lean_dec(v_unused_974_);
v___x_938_ = v_b_933_;
v_isShared_939_ = v_isSharedCheck_973_;
goto v_resetjp_937_;
}
else
{
lean_inc(v_snd_936_);
lean_dec(v_b_933_);
v___x_938_ = lean_box(0);
v_isShared_939_ = v_isSharedCheck_973_;
goto v_resetjp_937_;
}
v_resetjp_937_:
{
lean_object* v___x_940_; uint8_t v___x_941_; 
v___x_940_ = lean_box(0);
lean_inc(v_head_934_);
lean_inc(v_a_928_);
lean_inc_ref(v_a_930_);
lean_inc(v_p_927_);
v___x_941_ = lp_semantics_PS_mayStart(v_p_927_, v_a_930_, v_a_928_, v_head_934_);
if (v___x_941_ == 0)
{
lean_object* v___x_943_; 
if (v_isShared_939_ == 0)
{
lean_ctor_set(v___x_938_, 0, v___x_940_);
v___x_943_ = v___x_938_;
goto v_reusejp_942_;
}
else
{
lean_object* v_reuseFailAlloc_945_; 
v_reuseFailAlloc_945_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_945_, 0, v___x_940_);
lean_ctor_set(v_reuseFailAlloc_945_, 1, v_snd_936_);
v___x_943_ = v_reuseFailAlloc_945_;
goto v_reusejp_942_;
}
v_reusejp_942_:
{
lean_object* v___x_944_; 
v___x_944_ = lp_semantics_List_forIn_x27_loop___at___00List_forIn_x27_loop___at___00Try_check_spec__4_spec__4___redArg(v_p_927_, v_a_930_, v_a_928_, v_told_929_, v_tail_935_, v___x_943_);
return v___x_944_;
}
}
else
{
lean_object* v___x_946_; lean_object* v___x_947_; lean_object* v___x_948_; lean_object* v___x_950_; 
v___x_946_ = lean_box(0);
lean_inc(v_a_928_);
v___x_947_ = lp_semantics_List_filterTR_loop___at___00Try_check_spec__2(v_p_927_, v_a_928_, v___x_946_);
v___x_948_ = lp_semantics_Try_subsets(v___x_947_);
if (v_isShared_939_ == 0)
{
lean_ctor_set(v___x_938_, 0, v___x_940_);
v___x_950_ = v___x_938_;
goto v_reusejp_949_;
}
else
{
lean_object* v_reuseFailAlloc_972_; 
v_reuseFailAlloc_972_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_972_, 0, v___x_940_);
lean_ctor_set(v_reuseFailAlloc_972_, 1, v_snd_936_);
v___x_950_ = v_reuseFailAlloc_972_;
goto v_reusejp_949_;
}
v_reusejp_949_:
{
lean_object* v___x_951_; lean_object* v_fst_952_; 
lean_inc(v_head_934_);
lean_inc(v_a_928_);
v___x_951_ = lp_semantics_List_forIn_x27_loop___at___00Try_check_spec__3___redArg(v_p_927_, v_a_928_, v_head_934_, v_told_929_, v___x_948_, v___x_950_);
lean_dec(v___x_948_);
v_fst_952_ = lean_ctor_get(v___x_951_, 0);
if (lean_obj_tag(v_fst_952_) == 0)
{
lean_object* v_snd_953_; lean_object* v___x_955_; uint8_t v_isShared_956_; uint8_t v_isSharedCheck_961_; 
v_snd_953_ = lean_ctor_get(v___x_951_, 1);
v_isSharedCheck_961_ = !lean_is_exclusive(v___x_951_);
if (v_isSharedCheck_961_ == 0)
{
lean_object* v_unused_962_; 
v_unused_962_ = lean_ctor_get(v___x_951_, 0);
lean_dec(v_unused_962_);
v___x_955_ = v___x_951_;
v_isShared_956_ = v_isSharedCheck_961_;
goto v_resetjp_954_;
}
else
{
lean_inc(v_snd_953_);
lean_dec(v___x_951_);
v___x_955_ = lean_box(0);
v_isShared_956_ = v_isSharedCheck_961_;
goto v_resetjp_954_;
}
v_resetjp_954_:
{
lean_object* v___x_958_; 
if (v_isShared_956_ == 0)
{
lean_ctor_set(v___x_955_, 0, v___x_940_);
v___x_958_ = v___x_955_;
goto v_reusejp_957_;
}
else
{
lean_object* v_reuseFailAlloc_960_; 
v_reuseFailAlloc_960_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_960_, 0, v___x_940_);
lean_ctor_set(v_reuseFailAlloc_960_, 1, v_snd_953_);
v___x_958_ = v_reuseFailAlloc_960_;
goto v_reusejp_957_;
}
v_reusejp_957_:
{
lean_object* v___x_959_; 
v___x_959_ = lp_semantics_List_forIn_x27_loop___at___00List_forIn_x27_loop___at___00Try_check_spec__4_spec__4___redArg(v_p_927_, v_a_930_, v_a_928_, v_told_929_, v_tail_935_, v___x_958_);
return v___x_959_;
}
}
}
else
{
lean_object* v_snd_963_; lean_object* v___x_965_; uint8_t v_isShared_966_; uint8_t v_isSharedCheck_970_; 
lean_inc_ref(v_fst_952_);
lean_dec_ref(v_a_930_);
lean_dec(v_a_928_);
lean_dec(v_p_927_);
v_snd_963_ = lean_ctor_get(v___x_951_, 1);
v_isSharedCheck_970_ = !lean_is_exclusive(v___x_951_);
if (v_isSharedCheck_970_ == 0)
{
lean_object* v_unused_971_; 
v_unused_971_ = lean_ctor_get(v___x_951_, 0);
lean_dec(v_unused_971_);
v___x_965_ = v___x_951_;
v_isShared_966_ = v_isSharedCheck_970_;
goto v_resetjp_964_;
}
else
{
lean_inc(v_snd_963_);
lean_dec(v___x_951_);
v___x_965_ = lean_box(0);
v_isShared_966_ = v_isSharedCheck_970_;
goto v_resetjp_964_;
}
v_resetjp_964_:
{
lean_object* v___x_968_; 
if (v_isShared_966_ == 0)
{
v___x_968_ = v___x_965_;
goto v_reusejp_967_;
}
else
{
lean_object* v_reuseFailAlloc_969_; 
v_reuseFailAlloc_969_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_969_, 0, v_fst_952_);
lean_ctor_set(v_reuseFailAlloc_969_, 1, v_snd_963_);
v___x_968_ = v_reuseFailAlloc_969_;
goto v_reusejp_967_;
}
v_reusejp_967_:
{
return v___x_968_;
}
}
}
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_semantics_List_forIn_x27_loop___at___00Try_check_spec__4___redArg___boxed(lean_object* v_p_975_, lean_object* v_a_976_, lean_object* v_told_977_, lean_object* v_a_978_, lean_object* v_as_979_, lean_object* v_as_x27_980_, lean_object* v_b_981_){
_start:
{
lean_object* v_res_982_; 
v_res_982_ = lp_semantics_List_forIn_x27_loop___at___00Try_check_spec__4___redArg(v_p_975_, v_a_976_, v_told_977_, v_a_978_, v_as_979_, v_as_x27_980_, v_b_981_);
lean_dec(v_as_x27_980_);
lean_dec(v_as_979_);
lean_dec(v_told_977_);
return v_res_982_;
}
}
LEAN_EXPORT lean_object* lp_semantics_List_forIn_x27_loop___at___00Try_check_spec__5___redArg(lean_object* v_p_983_, lean_object* v_told_984_, lean_object* v_a_985_, lean_object* v___x_986_, lean_object* v_as_x27_987_, lean_object* v_b_988_){
_start:
{
if (lean_obj_tag(v_as_x27_987_) == 0)
{
lean_dec_ref(v_a_985_);
lean_dec(v_p_983_);
return v_b_988_;
}
else
{
lean_object* v_head_989_; lean_object* v_tail_990_; lean_object* v_snd_991_; lean_object* v___x_993_; uint8_t v_isShared_994_; uint8_t v_isSharedCheck_1020_; 
v_head_989_ = lean_ctor_get(v_as_x27_987_, 0);
v_tail_990_ = lean_ctor_get(v_as_x27_987_, 1);
v_snd_991_ = lean_ctor_get(v_b_988_, 1);
v_isSharedCheck_1020_ = !lean_is_exclusive(v_b_988_);
if (v_isSharedCheck_1020_ == 0)
{
lean_object* v_unused_1021_; 
v_unused_1021_ = lean_ctor_get(v_b_988_, 0);
lean_dec(v_unused_1021_);
v___x_993_ = v_b_988_;
v_isShared_994_ = v_isSharedCheck_1020_;
goto v_resetjp_992_;
}
else
{
lean_inc(v_snd_991_);
lean_dec(v_b_988_);
v___x_993_ = lean_box(0);
v_isShared_994_ = v_isSharedCheck_1020_;
goto v_resetjp_992_;
}
v_resetjp_992_:
{
lean_object* v___x_995_; lean_object* v___x_997_; 
v___x_995_ = lean_box(0);
if (v_isShared_994_ == 0)
{
lean_ctor_set(v___x_993_, 0, v___x_995_);
v___x_997_ = v___x_993_;
goto v_reusejp_996_;
}
else
{
lean_object* v_reuseFailAlloc_1019_; 
v_reuseFailAlloc_1019_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_1019_, 0, v___x_995_);
lean_ctor_set(v_reuseFailAlloc_1019_, 1, v_snd_991_);
v___x_997_ = v_reuseFailAlloc_1019_;
goto v_reusejp_996_;
}
v_reusejp_996_:
{
lean_object* v___x_998_; lean_object* v_fst_999_; 
lean_inc_ref(v_a_985_);
lean_inc(v_head_989_);
lean_inc(v_p_983_);
v___x_998_ = lp_semantics_List_forIn_x27_loop___at___00Try_check_spec__4___redArg(v_p_983_, v_head_989_, v_told_984_, v_a_985_, v___x_986_, v___x_986_, v___x_997_);
v_fst_999_ = lean_ctor_get(v___x_998_, 0);
if (lean_obj_tag(v_fst_999_) == 0)
{
lean_object* v_snd_1000_; lean_object* v___x_1002_; uint8_t v_isShared_1003_; uint8_t v_isSharedCheck_1008_; 
v_snd_1000_ = lean_ctor_get(v___x_998_, 1);
v_isSharedCheck_1008_ = !lean_is_exclusive(v___x_998_);
if (v_isSharedCheck_1008_ == 0)
{
lean_object* v_unused_1009_; 
v_unused_1009_ = lean_ctor_get(v___x_998_, 0);
lean_dec(v_unused_1009_);
v___x_1002_ = v___x_998_;
v_isShared_1003_ = v_isSharedCheck_1008_;
goto v_resetjp_1001_;
}
else
{
lean_inc(v_snd_1000_);
lean_dec(v___x_998_);
v___x_1002_ = lean_box(0);
v_isShared_1003_ = v_isSharedCheck_1008_;
goto v_resetjp_1001_;
}
v_resetjp_1001_:
{
lean_object* v___x_1005_; 
if (v_isShared_1003_ == 0)
{
lean_ctor_set(v___x_1002_, 0, v___x_995_);
v___x_1005_ = v___x_1002_;
goto v_reusejp_1004_;
}
else
{
lean_object* v_reuseFailAlloc_1007_; 
v_reuseFailAlloc_1007_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_1007_, 0, v___x_995_);
lean_ctor_set(v_reuseFailAlloc_1007_, 1, v_snd_1000_);
v___x_1005_ = v_reuseFailAlloc_1007_;
goto v_reusejp_1004_;
}
v_reusejp_1004_:
{
v_as_x27_987_ = v_tail_990_;
v_b_988_ = v___x_1005_;
goto _start;
}
}
}
else
{
lean_object* v_snd_1010_; lean_object* v___x_1012_; uint8_t v_isShared_1013_; uint8_t v_isSharedCheck_1017_; 
lean_inc_ref(v_fst_999_);
lean_dec_ref(v_a_985_);
lean_dec(v_p_983_);
v_snd_1010_ = lean_ctor_get(v___x_998_, 1);
v_isSharedCheck_1017_ = !lean_is_exclusive(v___x_998_);
if (v_isSharedCheck_1017_ == 0)
{
lean_object* v_unused_1018_; 
v_unused_1018_ = lean_ctor_get(v___x_998_, 0);
lean_dec(v_unused_1018_);
v___x_1012_ = v___x_998_;
v_isShared_1013_ = v_isSharedCheck_1017_;
goto v_resetjp_1011_;
}
else
{
lean_inc(v_snd_1010_);
lean_dec(v___x_998_);
v___x_1012_ = lean_box(0);
v_isShared_1013_ = v_isSharedCheck_1017_;
goto v_resetjp_1011_;
}
v_resetjp_1011_:
{
lean_object* v___x_1015_; 
if (v_isShared_1013_ == 0)
{
v___x_1015_ = v___x_1012_;
goto v_reusejp_1014_;
}
else
{
lean_object* v_reuseFailAlloc_1016_; 
v_reuseFailAlloc_1016_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_1016_, 0, v_fst_999_);
lean_ctor_set(v_reuseFailAlloc_1016_, 1, v_snd_1010_);
v___x_1015_ = v_reuseFailAlloc_1016_;
goto v_reusejp_1014_;
}
v_reusejp_1014_:
{
return v___x_1015_;
}
}
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_semantics_List_forIn_x27_loop___at___00Try_check_spec__5___redArg___boxed(lean_object* v_p_1022_, lean_object* v_told_1023_, lean_object* v_a_1024_, lean_object* v___x_1025_, lean_object* v_as_x27_1026_, lean_object* v_b_1027_){
_start:
{
lean_object* v_res_1028_; 
v_res_1028_ = lp_semantics_List_forIn_x27_loop___at___00Try_check_spec__5___redArg(v_p_1022_, v_told_1023_, v_a_1024_, v___x_1025_, v_as_x27_1026_, v_b_1027_);
lean_dec(v_as_x27_1026_);
lean_dec(v___x_1025_);
lean_dec(v_told_1023_);
return v_res_1028_;
}
}
LEAN_EXPORT lean_object* lp_semantics_List_forIn_x27_loop___at___00Try_check_spec__6___redArg(lean_object* v_p_1029_, lean_object* v_told_1030_, lean_object* v___x_1031_, lean_object* v_as_x27_1032_, lean_object* v_b_1033_){
_start:
{
if (lean_obj_tag(v_as_x27_1032_) == 0)
{
lean_dec(v_p_1029_);
return v_b_1033_;
}
else
{
lean_object* v_head_1034_; lean_object* v_tail_1035_; lean_object* v_snd_1036_; lean_object* v___x_1038_; uint8_t v_isShared_1039_; uint8_t v_isSharedCheck_1067_; 
v_head_1034_ = lean_ctor_get(v_as_x27_1032_, 0);
v_tail_1035_ = lean_ctor_get(v_as_x27_1032_, 1);
v_snd_1036_ = lean_ctor_get(v_b_1033_, 1);
v_isSharedCheck_1067_ = !lean_is_exclusive(v_b_1033_);
if (v_isSharedCheck_1067_ == 0)
{
lean_object* v_unused_1068_; 
v_unused_1068_ = lean_ctor_get(v_b_1033_, 0);
lean_dec(v_unused_1068_);
v___x_1038_ = v_b_1033_;
v_isShared_1039_ = v_isSharedCheck_1067_;
goto v_resetjp_1037_;
}
else
{
lean_inc(v_snd_1036_);
lean_dec(v_b_1033_);
v___x_1038_ = lean_box(0);
v_isShared_1039_ = v_isSharedCheck_1067_;
goto v_resetjp_1037_;
}
v_resetjp_1037_:
{
lean_object* v___x_1040_; lean_object* v___x_1041_; lean_object* v___x_1042_; lean_object* v___x_1044_; 
v___x_1040_ = lean_box(0);
v___x_1041_ = lean_box(0);
lean_inc(v_head_1034_);
lean_inc(v_p_1029_);
v___x_1042_ = lp_semantics_Try_histories(v_p_1029_, v_head_1034_, v___x_1041_);
if (v_isShared_1039_ == 0)
{
lean_ctor_set(v___x_1038_, 0, v___x_1040_);
v___x_1044_ = v___x_1038_;
goto v_reusejp_1043_;
}
else
{
lean_object* v_reuseFailAlloc_1066_; 
v_reuseFailAlloc_1066_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_1066_, 0, v___x_1040_);
lean_ctor_set(v_reuseFailAlloc_1066_, 1, v_snd_1036_);
v___x_1044_ = v_reuseFailAlloc_1066_;
goto v_reusejp_1043_;
}
v_reusejp_1043_:
{
lean_object* v___x_1045_; lean_object* v_fst_1046_; 
lean_inc(v_head_1034_);
lean_inc(v_p_1029_);
v___x_1045_ = lp_semantics_List_forIn_x27_loop___at___00Try_check_spec__5___redArg(v_p_1029_, v_told_1030_, v_head_1034_, v___x_1031_, v___x_1042_, v___x_1044_);
lean_dec(v___x_1042_);
v_fst_1046_ = lean_ctor_get(v___x_1045_, 0);
if (lean_obj_tag(v_fst_1046_) == 0)
{
lean_object* v_snd_1047_; lean_object* v___x_1049_; uint8_t v_isShared_1050_; uint8_t v_isSharedCheck_1055_; 
v_snd_1047_ = lean_ctor_get(v___x_1045_, 1);
v_isSharedCheck_1055_ = !lean_is_exclusive(v___x_1045_);
if (v_isSharedCheck_1055_ == 0)
{
lean_object* v_unused_1056_; 
v_unused_1056_ = lean_ctor_get(v___x_1045_, 0);
lean_dec(v_unused_1056_);
v___x_1049_ = v___x_1045_;
v_isShared_1050_ = v_isSharedCheck_1055_;
goto v_resetjp_1048_;
}
else
{
lean_inc(v_snd_1047_);
lean_dec(v___x_1045_);
v___x_1049_ = lean_box(0);
v_isShared_1050_ = v_isSharedCheck_1055_;
goto v_resetjp_1048_;
}
v_resetjp_1048_:
{
lean_object* v___x_1052_; 
if (v_isShared_1050_ == 0)
{
lean_ctor_set(v___x_1049_, 0, v___x_1040_);
v___x_1052_ = v___x_1049_;
goto v_reusejp_1051_;
}
else
{
lean_object* v_reuseFailAlloc_1054_; 
v_reuseFailAlloc_1054_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_1054_, 0, v___x_1040_);
lean_ctor_set(v_reuseFailAlloc_1054_, 1, v_snd_1047_);
v___x_1052_ = v_reuseFailAlloc_1054_;
goto v_reusejp_1051_;
}
v_reusejp_1051_:
{
v_as_x27_1032_ = v_tail_1035_;
v_b_1033_ = v___x_1052_;
goto _start;
}
}
}
else
{
lean_object* v_snd_1057_; lean_object* v___x_1059_; uint8_t v_isShared_1060_; uint8_t v_isSharedCheck_1064_; 
lean_inc_ref(v_fst_1046_);
lean_dec(v_p_1029_);
v_snd_1057_ = lean_ctor_get(v___x_1045_, 1);
v_isSharedCheck_1064_ = !lean_is_exclusive(v___x_1045_);
if (v_isSharedCheck_1064_ == 0)
{
lean_object* v_unused_1065_; 
v_unused_1065_ = lean_ctor_get(v___x_1045_, 0);
lean_dec(v_unused_1065_);
v___x_1059_ = v___x_1045_;
v_isShared_1060_ = v_isSharedCheck_1064_;
goto v_resetjp_1058_;
}
else
{
lean_inc(v_snd_1057_);
lean_dec(v___x_1045_);
v___x_1059_ = lean_box(0);
v_isShared_1060_ = v_isSharedCheck_1064_;
goto v_resetjp_1058_;
}
v_resetjp_1058_:
{
lean_object* v___x_1062_; 
if (v_isShared_1060_ == 0)
{
v___x_1062_ = v___x_1059_;
goto v_reusejp_1061_;
}
else
{
lean_object* v_reuseFailAlloc_1063_; 
v_reuseFailAlloc_1063_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_1063_, 0, v_fst_1046_);
lean_ctor_set(v_reuseFailAlloc_1063_, 1, v_snd_1057_);
v___x_1062_ = v_reuseFailAlloc_1063_;
goto v_reusejp_1061_;
}
v_reusejp_1061_:
{
return v___x_1062_;
}
}
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_semantics_List_forIn_x27_loop___at___00Try_check_spec__6___redArg___boxed(lean_object* v_p_1069_, lean_object* v_told_1070_, lean_object* v___x_1071_, lean_object* v_as_x27_1072_, lean_object* v_b_1073_){
_start:
{
lean_object* v_res_1074_; 
v_res_1074_ = lp_semantics_List_forIn_x27_loop___at___00Try_check_spec__6___redArg(v_p_1069_, v_told_1070_, v___x_1071_, v_as_x27_1072_, v_b_1073_);
lean_dec(v_as_x27_1072_);
lean_dec(v___x_1071_);
lean_dec(v_told_1070_);
return v_res_1074_;
}
}
LEAN_EXPORT lean_object* lp_semantics_Try_check(lean_object* v_derive_1078_, lean_object* v_p_1079_){
_start:
{
lean_object* v___x_1080_; lean_object* v___x_1081_; lean_object* v___x_1082_; lean_object* v___x_1083_; lean_object* v_told_1084_; lean_object* v___x_1085_; lean_object* v___x_1086_; lean_object* v___x_1087_; lean_object* v___x_1088_; lean_object* v_fst_1089_; 
lean_inc(v_p_1079_);
v___x_1080_ = lean_apply_1(v_derive_1078_, v_p_1079_);
v___x_1081_ = l_List_lengthTR___redArg(v_p_1079_);
v___x_1082_ = l_List_range(v___x_1081_);
v___x_1083_ = lean_box(0);
lean_inc(v___x_1082_);
v_told_1084_ = lp_semantics_List_mapTR_loop___at___00Try_check_spec__0(v___x_1080_, v___x_1082_, v___x_1083_);
v___x_1085_ = lp_semantics_Try_worlds;
v___x_1086_ = lean_box(0);
v___x_1087_ = ((lean_object*)(lp_semantics_Try_check___closed__0));
v___x_1088_ = lp_semantics_List_forIn_x27_loop___at___00Try_check_spec__6___redArg(v_p_1079_, v_told_1084_, v___x_1082_, v___x_1085_, v___x_1087_);
lean_dec(v___x_1082_);
lean_dec(v_told_1084_);
v_fst_1089_ = lean_ctor_get(v___x_1088_, 0);
if (lean_obj_tag(v_fst_1089_) == 0)
{
lean_object* v_snd_1090_; lean_object* v___x_1092_; uint8_t v_isShared_1093_; uint8_t v_isSharedCheck_1097_; 
v_snd_1090_ = lean_ctor_get(v___x_1088_, 1);
v_isSharedCheck_1097_ = !lean_is_exclusive(v___x_1088_);
if (v_isSharedCheck_1097_ == 0)
{
lean_object* v_unused_1098_; 
v_unused_1098_ = lean_ctor_get(v___x_1088_, 0);
lean_dec(v_unused_1098_);
v___x_1092_ = v___x_1088_;
v_isShared_1093_ = v_isSharedCheck_1097_;
goto v_resetjp_1091_;
}
else
{
lean_inc(v_snd_1090_);
lean_dec(v___x_1088_);
v___x_1092_ = lean_box(0);
v_isShared_1093_ = v_isSharedCheck_1097_;
goto v_resetjp_1091_;
}
v_resetjp_1091_:
{
lean_object* v___x_1095_; 
if (v_isShared_1093_ == 0)
{
lean_ctor_set(v___x_1092_, 1, v___x_1086_);
lean_ctor_set(v___x_1092_, 0, v_snd_1090_);
v___x_1095_ = v___x_1092_;
goto v_reusejp_1094_;
}
else
{
lean_object* v_reuseFailAlloc_1096_; 
v_reuseFailAlloc_1096_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_1096_, 0, v_snd_1090_);
lean_ctor_set(v_reuseFailAlloc_1096_, 1, v___x_1086_);
v___x_1095_ = v_reuseFailAlloc_1096_;
goto v_reusejp_1094_;
}
v_reusejp_1094_:
{
return v___x_1095_;
}
}
}
else
{
lean_object* v_val_1099_; 
lean_inc_ref(v_fst_1089_);
lean_dec_ref(v___x_1088_);
v_val_1099_ = lean_ctor_get(v_fst_1089_, 0);
lean_inc(v_val_1099_);
lean_dec_ref_known(v_fst_1089_, 1);
return v_val_1099_;
}
}
}
LEAN_EXPORT lean_object* lp_semantics_List_forIn_x27_loop___at___00Try_check_spec__3(lean_object* v_p_1100_, lean_object* v_a_1101_, lean_object* v_a_1102_, lean_object* v_told_1103_, lean_object* v_as_1104_, lean_object* v_as_x27_1105_, lean_object* v_b_1106_, lean_object* v_a_1107_){
_start:
{
lean_object* v___x_1108_; 
v___x_1108_ = lp_semantics_List_forIn_x27_loop___at___00Try_check_spec__3___redArg(v_p_1100_, v_a_1101_, v_a_1102_, v_told_1103_, v_as_x27_1105_, v_b_1106_);
return v___x_1108_;
}
}
LEAN_EXPORT lean_object* lp_semantics_List_forIn_x27_loop___at___00Try_check_spec__3___boxed(lean_object* v_p_1109_, lean_object* v_a_1110_, lean_object* v_a_1111_, lean_object* v_told_1112_, lean_object* v_as_1113_, lean_object* v_as_x27_1114_, lean_object* v_b_1115_, lean_object* v_a_1116_){
_start:
{
lean_object* v_res_1117_; 
v_res_1117_ = lp_semantics_List_forIn_x27_loop___at___00Try_check_spec__3(v_p_1109_, v_a_1110_, v_a_1111_, v_told_1112_, v_as_1113_, v_as_x27_1114_, v_b_1115_, v_a_1116_);
lean_dec(v_as_x27_1114_);
lean_dec(v_as_1113_);
lean_dec(v_told_1112_);
lean_dec(v_p_1109_);
return v_res_1117_;
}
}
LEAN_EXPORT lean_object* lp_semantics_List_forIn_x27_loop___at___00Try_check_spec__4(lean_object* v_p_1118_, lean_object* v_a_1119_, lean_object* v_told_1120_, lean_object* v_a_1121_, lean_object* v_as_1122_, lean_object* v_as_x27_1123_, lean_object* v_b_1124_, lean_object* v_a_1125_){
_start:
{
lean_object* v___x_1126_; 
v___x_1126_ = lp_semantics_List_forIn_x27_loop___at___00Try_check_spec__4___redArg(v_p_1118_, v_a_1119_, v_told_1120_, v_a_1121_, v_as_1122_, v_as_x27_1123_, v_b_1124_);
return v___x_1126_;
}
}
LEAN_EXPORT lean_object* lp_semantics_List_forIn_x27_loop___at___00Try_check_spec__4___boxed(lean_object* v_p_1127_, lean_object* v_a_1128_, lean_object* v_told_1129_, lean_object* v_a_1130_, lean_object* v_as_1131_, lean_object* v_as_x27_1132_, lean_object* v_b_1133_, lean_object* v_a_1134_){
_start:
{
lean_object* v_res_1135_; 
v_res_1135_ = lp_semantics_List_forIn_x27_loop___at___00Try_check_spec__4(v_p_1127_, v_a_1128_, v_told_1129_, v_a_1130_, v_as_1131_, v_as_x27_1132_, v_b_1133_, v_a_1134_);
lean_dec(v_as_x27_1132_);
lean_dec(v_as_1131_);
lean_dec(v_told_1129_);
return v_res_1135_;
}
}
LEAN_EXPORT lean_object* lp_semantics_List_forIn_x27_loop___at___00Try_check_spec__5(lean_object* v_p_1136_, lean_object* v_told_1137_, lean_object* v_a_1138_, lean_object* v___x_1139_, lean_object* v_as_1140_, lean_object* v_as_x27_1141_, lean_object* v_b_1142_, lean_object* v_a_1143_){
_start:
{
lean_object* v___x_1144_; 
v___x_1144_ = lp_semantics_List_forIn_x27_loop___at___00Try_check_spec__5___redArg(v_p_1136_, v_told_1137_, v_a_1138_, v___x_1139_, v_as_x27_1141_, v_b_1142_);
return v___x_1144_;
}
}
LEAN_EXPORT lean_object* lp_semantics_List_forIn_x27_loop___at___00Try_check_spec__5___boxed(lean_object* v_p_1145_, lean_object* v_told_1146_, lean_object* v_a_1147_, lean_object* v___x_1148_, lean_object* v_as_1149_, lean_object* v_as_x27_1150_, lean_object* v_b_1151_, lean_object* v_a_1152_){
_start:
{
lean_object* v_res_1153_; 
v_res_1153_ = lp_semantics_List_forIn_x27_loop___at___00Try_check_spec__5(v_p_1145_, v_told_1146_, v_a_1147_, v___x_1148_, v_as_1149_, v_as_x27_1150_, v_b_1151_, v_a_1152_);
lean_dec(v_as_x27_1150_);
lean_dec(v_as_1149_);
lean_dec(v___x_1148_);
lean_dec(v_told_1146_);
return v_res_1153_;
}
}
LEAN_EXPORT lean_object* lp_semantics_List_forIn_x27_loop___at___00Try_check_spec__6(lean_object* v_p_1154_, lean_object* v_told_1155_, lean_object* v___x_1156_, lean_object* v_as_1157_, lean_object* v_as_x27_1158_, lean_object* v_b_1159_, lean_object* v_a_1160_){
_start:
{
lean_object* v___x_1161_; 
v___x_1161_ = lp_semantics_List_forIn_x27_loop___at___00Try_check_spec__6___redArg(v_p_1154_, v_told_1155_, v___x_1156_, v_as_x27_1158_, v_b_1159_);
return v___x_1161_;
}
}
LEAN_EXPORT lean_object* lp_semantics_List_forIn_x27_loop___at___00Try_check_spec__6___boxed(lean_object* v_p_1162_, lean_object* v_told_1163_, lean_object* v___x_1164_, lean_object* v_as_1165_, lean_object* v_as_x27_1166_, lean_object* v_b_1167_, lean_object* v_a_1168_){
_start:
{
lean_object* v_res_1169_; 
v_res_1169_ = lp_semantics_List_forIn_x27_loop___at___00Try_check_spec__6(v_p_1162_, v_told_1163_, v___x_1164_, v_as_1165_, v_as_x27_1166_, v_b_1167_, v_a_1168_);
lean_dec(v_as_x27_1166_);
lean_dec(v_as_1165_);
lean_dec(v___x_1164_);
lean_dec(v_told_1163_);
return v_res_1169_;
}
}
LEAN_EXPORT lean_object* lp_semantics_List_forIn_x27_loop___at___00List_forIn_x27_loop___at___00Try_check_spec__4_spec__4(lean_object* v_p_1170_, lean_object* v_a_1171_, lean_object* v_a_1172_, lean_object* v_told_1173_, lean_object* v_as_1174_, lean_object* v_as_x27_1175_, lean_object* v_b_1176_, lean_object* v_a_1177_){
_start:
{
lean_object* v___x_1178_; 
v___x_1178_ = lp_semantics_List_forIn_x27_loop___at___00List_forIn_x27_loop___at___00Try_check_spec__4_spec__4___redArg(v_p_1170_, v_a_1171_, v_a_1172_, v_told_1173_, v_as_x27_1175_, v_b_1176_);
return v___x_1178_;
}
}
LEAN_EXPORT lean_object* lp_semantics_List_forIn_x27_loop___at___00List_forIn_x27_loop___at___00Try_check_spec__4_spec__4___boxed(lean_object* v_p_1179_, lean_object* v_a_1180_, lean_object* v_a_1181_, lean_object* v_told_1182_, lean_object* v_as_1183_, lean_object* v_as_x27_1184_, lean_object* v_b_1185_, lean_object* v_a_1186_){
_start:
{
lean_object* v_res_1187_; 
v_res_1187_ = lp_semantics_List_forIn_x27_loop___at___00List_forIn_x27_loop___at___00Try_check_spec__4_spec__4(v_p_1179_, v_a_1180_, v_a_1181_, v_told_1182_, v_as_1183_, v_as_x27_1184_, v_b_1185_, v_a_1186_);
lean_dec(v_as_x27_1184_);
lean_dec(v_as_1183_);
lean_dec(v_told_1182_);
return v_res_1187_;
}
}
LEAN_EXPORT lean_object* lp_semantics_List_mapTR_loop___at___00Try_deriveWrongly_spec__0(lean_object* v_a_1188_, lean_object* v_a_1189_){
_start:
{
if (lean_obj_tag(v_a_1188_) == 0)
{
lean_object* v___x_1190_; 
v___x_1190_ = l_List_reverse___redArg(v_a_1189_);
return v___x_1190_;
}
else
{
lean_object* v_head_1191_; lean_object* v_tail_1192_; lean_object* v___x_1194_; uint8_t v_isShared_1195_; uint8_t v_isSharedCheck_1204_; 
v_head_1191_ = lean_ctor_get(v_a_1188_, 0);
v_tail_1192_ = lean_ctor_get(v_a_1188_, 1);
v_isSharedCheck_1204_ = !lean_is_exclusive(v_a_1188_);
if (v_isSharedCheck_1204_ == 0)
{
v___x_1194_ = v_a_1188_;
v_isShared_1195_ = v_isSharedCheck_1204_;
goto v_resetjp_1193_;
}
else
{
lean_inc(v_tail_1192_);
lean_inc(v_head_1191_);
lean_dec(v_a_1188_);
v___x_1194_ = lean_box(0);
v_isShared_1195_ = v_isSharedCheck_1204_;
goto v_resetjp_1193_;
}
v_resetjp_1193_:
{
lean_object* v___x_1196_; lean_object* v___x_1197_; lean_object* v___x_1198_; lean_object* v___x_1199_; lean_object* v___x_1201_; 
v___x_1196_ = l_List_lengthTR___redArg(v_head_1191_);
v___x_1197_ = lean_unsigned_to_nat(1u);
v___x_1198_ = lean_nat_sub(v___x_1196_, v___x_1197_);
lean_dec(v___x_1196_);
v___x_1199_ = l_List_drop___redArg(v___x_1198_, v_head_1191_);
lean_dec(v_head_1191_);
if (v_isShared_1195_ == 0)
{
lean_ctor_set(v___x_1194_, 1, v_a_1189_);
lean_ctor_set(v___x_1194_, 0, v___x_1199_);
v___x_1201_ = v___x_1194_;
goto v_reusejp_1200_;
}
else
{
lean_object* v_reuseFailAlloc_1203_; 
v_reuseFailAlloc_1203_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v_reuseFailAlloc_1203_, 0, v___x_1199_);
lean_ctor_set(v_reuseFailAlloc_1203_, 1, v_a_1189_);
v___x_1201_ = v_reuseFailAlloc_1203_;
goto v_reusejp_1200_;
}
v_reusejp_1200_:
{
v_a_1188_ = v_tail_1192_;
v_a_1189_ = v___x_1201_;
goto _start;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_semantics_List_mapTR_loop___at___00Try_deriveWrongly_spec__1(lean_object* v_a_1205_, lean_object* v_a_1206_){
_start:
{
if (lean_obj_tag(v_a_1205_) == 0)
{
lean_object* v___x_1207_; 
v___x_1207_ = l_List_reverse___redArg(v_a_1206_);
return v___x_1207_;
}
else
{
lean_object* v_head_1208_; lean_object* v_tail_1209_; lean_object* v___x_1211_; uint8_t v_isShared_1212_; uint8_t v_isSharedCheck_1230_; 
v_head_1208_ = lean_ctor_get(v_a_1205_, 0);
v_tail_1209_ = lean_ctor_get(v_a_1205_, 1);
v_isSharedCheck_1230_ = !lean_is_exclusive(v_a_1205_);
if (v_isSharedCheck_1230_ == 0)
{
v___x_1211_ = v_a_1205_;
v_isShared_1212_ = v_isSharedCheck_1230_;
goto v_resetjp_1210_;
}
else
{
lean_inc(v_tail_1209_);
lean_inc(v_head_1208_);
lean_dec(v_a_1205_);
v___x_1211_ = lean_box(0);
v_isShared_1212_ = v_isSharedCheck_1230_;
goto v_resetjp_1210_;
}
v_resetjp_1210_:
{
lean_object* v_step_1213_; uint8_t v_certain_1214_; lean_object* v_goneWith_1215_; lean_object* v_backWith_1216_; lean_object* v___x_1218_; uint8_t v_isShared_1219_; uint8_t v_isSharedCheck_1229_; 
v_step_1213_ = lean_ctor_get(v_head_1208_, 0);
v_certain_1214_ = lean_ctor_get_uint8(v_head_1208_, sizeof(void*)*3);
v_goneWith_1215_ = lean_ctor_get(v_head_1208_, 1);
v_backWith_1216_ = lean_ctor_get(v_head_1208_, 2);
v_isSharedCheck_1229_ = !lean_is_exclusive(v_head_1208_);
if (v_isSharedCheck_1229_ == 0)
{
v___x_1218_ = v_head_1208_;
v_isShared_1219_ = v_isSharedCheck_1229_;
goto v_resetjp_1217_;
}
else
{
lean_inc(v_backWith_1216_);
lean_inc(v_goneWith_1215_);
lean_inc(v_step_1213_);
lean_dec(v_head_1208_);
v___x_1218_ = lean_box(0);
v_isShared_1219_ = v_isSharedCheck_1229_;
goto v_resetjp_1217_;
}
v_resetjp_1217_:
{
lean_object* v___x_1220_; lean_object* v___x_1221_; lean_object* v___x_1223_; 
v___x_1220_ = lean_box(0);
v___x_1221_ = lp_semantics_List_mapTR_loop___at___00Try_deriveWrongly_spec__0(v_goneWith_1215_, v___x_1220_);
if (v_isShared_1219_ == 0)
{
lean_ctor_set(v___x_1218_, 1, v___x_1221_);
v___x_1223_ = v___x_1218_;
goto v_reusejp_1222_;
}
else
{
lean_object* v_reuseFailAlloc_1228_; 
v_reuseFailAlloc_1228_ = lean_alloc_ctor(0, 3, 1);
lean_ctor_set(v_reuseFailAlloc_1228_, 0, v_step_1213_);
lean_ctor_set(v_reuseFailAlloc_1228_, 1, v___x_1221_);
lean_ctor_set(v_reuseFailAlloc_1228_, 2, v_backWith_1216_);
lean_ctor_set_uint8(v_reuseFailAlloc_1228_, sizeof(void*)*3, v_certain_1214_);
v___x_1223_ = v_reuseFailAlloc_1228_;
goto v_reusejp_1222_;
}
v_reusejp_1222_:
{
lean_object* v___x_1225_; 
if (v_isShared_1212_ == 0)
{
lean_ctor_set(v___x_1211_, 1, v_a_1206_);
lean_ctor_set(v___x_1211_, 0, v___x_1223_);
v___x_1225_ = v___x_1211_;
goto v_reusejp_1224_;
}
else
{
lean_object* v_reuseFailAlloc_1227_; 
v_reuseFailAlloc_1227_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v_reuseFailAlloc_1227_, 0, v___x_1223_);
lean_ctor_set(v_reuseFailAlloc_1227_, 1, v_a_1206_);
v___x_1225_ = v_reuseFailAlloc_1227_;
goto v_reusejp_1224_;
}
v_reusejp_1224_:
{
v_a_1205_ = v_tail_1209_;
v_a_1206_ = v___x_1225_;
goto _start;
}
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_semantics_Try_deriveWrongly(lean_object* v_p_1231_, lean_object* v_f_1232_){
_start:
{
lean_object* v___x_1233_; 
v___x_1233_ = lp_semantics_PS_derive(v_p_1231_, v_f_1232_);
if (lean_obj_tag(v___x_1233_) == 0)
{
return v___x_1233_;
}
else
{
lean_object* v_parts_1234_; lean_object* v_stops_1235_; lean_object* v___x_1237_; uint8_t v_isShared_1238_; uint8_t v_isSharedCheck_1244_; 
v_parts_1234_ = lean_ctor_get(v___x_1233_, 0);
v_stops_1235_ = lean_ctor_get(v___x_1233_, 1);
v_isSharedCheck_1244_ = !lean_is_exclusive(v___x_1233_);
if (v_isSharedCheck_1244_ == 0)
{
v___x_1237_ = v___x_1233_;
v_isShared_1238_ = v_isSharedCheck_1244_;
goto v_resetjp_1236_;
}
else
{
lean_inc(v_stops_1235_);
lean_inc(v_parts_1234_);
lean_dec(v___x_1233_);
v___x_1237_ = lean_box(0);
v_isShared_1238_ = v_isSharedCheck_1244_;
goto v_resetjp_1236_;
}
v_resetjp_1236_:
{
lean_object* v___x_1239_; lean_object* v___x_1240_; lean_object* v___x_1242_; 
v___x_1239_ = lean_box(0);
v___x_1240_ = lp_semantics_List_mapTR_loop___at___00Try_deriveWrongly_spec__1(v_parts_1234_, v___x_1239_);
if (v_isShared_1238_ == 0)
{
lean_ctor_set(v___x_1237_, 0, v___x_1240_);
v___x_1242_ = v___x_1237_;
goto v_reusejp_1241_;
}
else
{
lean_object* v_reuseFailAlloc_1243_; 
v_reuseFailAlloc_1243_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v_reuseFailAlloc_1243_, 0, v___x_1240_);
lean_ctor_set(v_reuseFailAlloc_1243_, 1, v_stops_1235_);
v___x_1242_ = v_reuseFailAlloc_1243_;
goto v_reusejp_1241_;
}
v_reusejp_1241_:
{
return v___x_1242_;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_semantics_Try_deriveWrongly___boxed(lean_object* v_p_1245_, lean_object* v_f_1246_){
_start:
{
lean_object* v_res_1247_; 
v_res_1247_ = lp_semantics_Try_deriveWrongly(v_p_1245_, v_f_1246_);
lean_dec(v_p_1245_);
return v_res_1247_;
}
}
LEAN_EXPORT lean_object* lp_semantics_List_mapTR_loop___at___00Try_deriveForgetful_spec__0(lean_object* v_a_1248_, lean_object* v_a_1249_){
_start:
{
if (lean_obj_tag(v_a_1248_) == 0)
{
lean_object* v___x_1250_; 
v___x_1250_ = l_List_reverse___redArg(v_a_1249_);
return v___x_1250_;
}
else
{
lean_object* v_head_1251_; lean_object* v_tail_1252_; lean_object* v___x_1254_; uint8_t v_isShared_1255_; uint8_t v_isSharedCheck_1272_; 
v_head_1251_ = lean_ctor_get(v_a_1248_, 0);
v_tail_1252_ = lean_ctor_get(v_a_1248_, 1);
v_isSharedCheck_1272_ = !lean_is_exclusive(v_a_1248_);
if (v_isSharedCheck_1272_ == 0)
{
v___x_1254_ = v_a_1248_;
v_isShared_1255_ = v_isSharedCheck_1272_;
goto v_resetjp_1253_;
}
else
{
lean_inc(v_tail_1252_);
lean_inc(v_head_1251_);
lean_dec(v_a_1248_);
v___x_1254_ = lean_box(0);
v_isShared_1255_ = v_isSharedCheck_1272_;
goto v_resetjp_1253_;
}
v_resetjp_1253_:
{
lean_object* v_step_1256_; uint8_t v_certain_1257_; lean_object* v_goneWith_1258_; lean_object* v___x_1260_; uint8_t v_isShared_1261_; uint8_t v_isSharedCheck_1270_; 
v_step_1256_ = lean_ctor_get(v_head_1251_, 0);
v_certain_1257_ = lean_ctor_get_uint8(v_head_1251_, sizeof(void*)*3);
v_goneWith_1258_ = lean_ctor_get(v_head_1251_, 1);
v_isSharedCheck_1270_ = !lean_is_exclusive(v_head_1251_);
if (v_isSharedCheck_1270_ == 0)
{
lean_object* v_unused_1271_; 
v_unused_1271_ = lean_ctor_get(v_head_1251_, 2);
lean_dec(v_unused_1271_);
v___x_1260_ = v_head_1251_;
v_isShared_1261_ = v_isSharedCheck_1270_;
goto v_resetjp_1259_;
}
else
{
lean_inc(v_goneWith_1258_);
lean_inc(v_step_1256_);
lean_dec(v_head_1251_);
v___x_1260_ = lean_box(0);
v_isShared_1261_ = v_isSharedCheck_1270_;
goto v_resetjp_1259_;
}
v_resetjp_1259_:
{
lean_object* v___x_1262_; lean_object* v___x_1264_; 
v___x_1262_ = lean_box(0);
if (v_isShared_1261_ == 0)
{
lean_ctor_set(v___x_1260_, 2, v___x_1262_);
v___x_1264_ = v___x_1260_;
goto v_reusejp_1263_;
}
else
{
lean_object* v_reuseFailAlloc_1269_; 
v_reuseFailAlloc_1269_ = lean_alloc_ctor(0, 3, 1);
lean_ctor_set(v_reuseFailAlloc_1269_, 0, v_step_1256_);
lean_ctor_set(v_reuseFailAlloc_1269_, 1, v_goneWith_1258_);
lean_ctor_set(v_reuseFailAlloc_1269_, 2, v___x_1262_);
lean_ctor_set_uint8(v_reuseFailAlloc_1269_, sizeof(void*)*3, v_certain_1257_);
v___x_1264_ = v_reuseFailAlloc_1269_;
goto v_reusejp_1263_;
}
v_reusejp_1263_:
{
lean_object* v___x_1266_; 
if (v_isShared_1255_ == 0)
{
lean_ctor_set(v___x_1254_, 1, v_a_1249_);
lean_ctor_set(v___x_1254_, 0, v___x_1264_);
v___x_1266_ = v___x_1254_;
goto v_reusejp_1265_;
}
else
{
lean_object* v_reuseFailAlloc_1268_; 
v_reuseFailAlloc_1268_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v_reuseFailAlloc_1268_, 0, v___x_1264_);
lean_ctor_set(v_reuseFailAlloc_1268_, 1, v_a_1249_);
v___x_1266_ = v_reuseFailAlloc_1268_;
goto v_reusejp_1265_;
}
v_reusejp_1265_:
{
v_a_1248_ = v_tail_1252_;
v_a_1249_ = v___x_1266_;
goto _start;
}
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_semantics_Try_deriveForgetful(lean_object* v_p_1273_, lean_object* v_f_1274_){
_start:
{
lean_object* v___x_1275_; 
v___x_1275_ = lp_semantics_PS_derive(v_p_1273_, v_f_1274_);
if (lean_obj_tag(v___x_1275_) == 0)
{
return v___x_1275_;
}
else
{
lean_object* v_parts_1276_; lean_object* v_stops_1277_; lean_object* v___x_1279_; uint8_t v_isShared_1280_; uint8_t v_isSharedCheck_1286_; 
v_parts_1276_ = lean_ctor_get(v___x_1275_, 0);
v_stops_1277_ = lean_ctor_get(v___x_1275_, 1);
v_isSharedCheck_1286_ = !lean_is_exclusive(v___x_1275_);
if (v_isSharedCheck_1286_ == 0)
{
v___x_1279_ = v___x_1275_;
v_isShared_1280_ = v_isSharedCheck_1286_;
goto v_resetjp_1278_;
}
else
{
lean_inc(v_stops_1277_);
lean_inc(v_parts_1276_);
lean_dec(v___x_1275_);
v___x_1279_ = lean_box(0);
v_isShared_1280_ = v_isSharedCheck_1286_;
goto v_resetjp_1278_;
}
v_resetjp_1278_:
{
lean_object* v___x_1281_; lean_object* v___x_1282_; lean_object* v___x_1284_; 
v___x_1281_ = lean_box(0);
v___x_1282_ = lp_semantics_List_mapTR_loop___at___00Try_deriveForgetful_spec__0(v_parts_1276_, v___x_1281_);
if (v_isShared_1280_ == 0)
{
lean_ctor_set(v___x_1279_, 0, v___x_1282_);
v___x_1284_ = v___x_1279_;
goto v_reusejp_1283_;
}
else
{
lean_object* v_reuseFailAlloc_1285_; 
v_reuseFailAlloc_1285_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v_reuseFailAlloc_1285_, 0, v___x_1282_);
lean_ctor_set(v_reuseFailAlloc_1285_, 1, v_stops_1277_);
v___x_1284_ = v_reuseFailAlloc_1285_;
goto v_reusejp_1283_;
}
v_reusejp_1283_:
{
return v___x_1284_;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_semantics_Try_deriveForgetful___boxed(lean_object* v_p_1287_, lean_object* v_f_1288_){
_start:
{
lean_object* v_res_1289_; 
v_res_1289_ = lp_semantics_Try_deriveForgetful(v_p_1287_, v_f_1288_);
lean_dec(v_p_1287_);
return v_res_1289_;
}
}
LEAN_EXPORT lean_object* lp_semantics_List_mapTR_loop___at___00Try_giveBack_spec__0(lean_object* v_a_1362_, lean_object* v_a_1363_){
_start:
{
if (lean_obj_tag(v_a_1362_) == 0)
{
lean_object* v___x_1364_; 
v___x_1364_ = l_List_reverse___redArg(v_a_1363_);
return v___x_1364_;
}
else
{
lean_object* v_head_1365_; lean_object* v_tail_1366_; lean_object* v___x_1368_; uint8_t v_isShared_1369_; uint8_t v_isSharedCheck_1397_; 
v_head_1365_ = lean_ctor_get(v_a_1362_, 0);
v_tail_1366_ = lean_ctor_get(v_a_1362_, 1);
v_isSharedCheck_1397_ = !lean_is_exclusive(v_a_1362_);
if (v_isSharedCheck_1397_ == 0)
{
v___x_1368_ = v_a_1362_;
v_isShared_1369_ = v_isSharedCheck_1397_;
goto v_resetjp_1367_;
}
else
{
lean_inc(v_tail_1366_);
lean_inc(v_head_1365_);
lean_dec(v_a_1362_);
v___x_1368_ = lean_box(0);
v_isShared_1369_ = v_isSharedCheck_1397_;
goto v_resetjp_1367_;
}
v_resetjp_1367_:
{
lean_object* v___y_1371_; lean_object* v_name_1376_; lean_object* v_uses_1377_; lean_object* v_gives_1378_; lean_object* v_replaces_1379_; lean_object* v_condition_1380_; lean_object* v___x_1381_; uint8_t v___x_1382_; 
v_name_1376_ = lean_ctor_get(v_head_1365_, 0);
v_uses_1377_ = lean_ctor_get(v_head_1365_, 1);
v_gives_1378_ = lean_ctor_get(v_head_1365_, 2);
v_replaces_1379_ = lean_ctor_get(v_head_1365_, 3);
v_condition_1380_ = lean_ctor_get(v_head_1365_, 5);
v___x_1381_ = ((lean_object*)(lp_semantics_Try_takePlace___closed__14));
v___x_1382_ = lean_string_dec_eq(v_name_1376_, v___x_1381_);
if (v___x_1382_ == 0)
{
v___y_1371_ = v_head_1365_;
goto v___jp_1370_;
}
else
{
lean_object* v___x_1384_; uint8_t v_isShared_1385_; uint8_t v_isSharedCheck_1390_; 
lean_inc(v_condition_1380_);
lean_inc(v_replaces_1379_);
lean_inc(v_gives_1378_);
lean_inc(v_uses_1377_);
lean_inc_ref(v_name_1376_);
v_isSharedCheck_1390_ = !lean_is_exclusive(v_head_1365_);
if (v_isSharedCheck_1390_ == 0)
{
lean_object* v_unused_1391_; lean_object* v_unused_1392_; lean_object* v_unused_1393_; lean_object* v_unused_1394_; lean_object* v_unused_1395_; lean_object* v_unused_1396_; 
v_unused_1391_ = lean_ctor_get(v_head_1365_, 5);
lean_dec(v_unused_1391_);
v_unused_1392_ = lean_ctor_get(v_head_1365_, 4);
lean_dec(v_unused_1392_);
v_unused_1393_ = lean_ctor_get(v_head_1365_, 3);
lean_dec(v_unused_1393_);
v_unused_1394_ = lean_ctor_get(v_head_1365_, 2);
lean_dec(v_unused_1394_);
v_unused_1395_ = lean_ctor_get(v_head_1365_, 1);
lean_dec(v_unused_1395_);
v_unused_1396_ = lean_ctor_get(v_head_1365_, 0);
lean_dec(v_unused_1396_);
v___x_1384_ = v_head_1365_;
v_isShared_1385_ = v_isSharedCheck_1390_;
goto v_resetjp_1383_;
}
else
{
lean_dec(v_head_1365_);
v___x_1384_ = lean_box(0);
v_isShared_1385_ = v_isSharedCheck_1390_;
goto v_resetjp_1383_;
}
v_resetjp_1383_:
{
lean_object* v___x_1386_; lean_object* v___x_1388_; 
v___x_1386_ = ((lean_object*)(lp_semantics_List_mapTR_loop___at___00Try_giveBack_spec__0___closed__0));
if (v_isShared_1385_ == 0)
{
lean_ctor_set(v___x_1384_, 4, v___x_1386_);
v___x_1388_ = v___x_1384_;
goto v_reusejp_1387_;
}
else
{
lean_object* v_reuseFailAlloc_1389_; 
v_reuseFailAlloc_1389_ = lean_alloc_ctor(0, 6, 0);
lean_ctor_set(v_reuseFailAlloc_1389_, 0, v_name_1376_);
lean_ctor_set(v_reuseFailAlloc_1389_, 1, v_uses_1377_);
lean_ctor_set(v_reuseFailAlloc_1389_, 2, v_gives_1378_);
lean_ctor_set(v_reuseFailAlloc_1389_, 3, v_replaces_1379_);
lean_ctor_set(v_reuseFailAlloc_1389_, 4, v___x_1386_);
lean_ctor_set(v_reuseFailAlloc_1389_, 5, v_condition_1380_);
v___x_1388_ = v_reuseFailAlloc_1389_;
goto v_reusejp_1387_;
}
v_reusejp_1387_:
{
v___y_1371_ = v___x_1388_;
goto v___jp_1370_;
}
}
}
v___jp_1370_:
{
lean_object* v___x_1373_; 
if (v_isShared_1369_ == 0)
{
lean_ctor_set(v___x_1368_, 1, v_a_1363_);
lean_ctor_set(v___x_1368_, 0, v___y_1371_);
v___x_1373_ = v___x_1368_;
goto v_reusejp_1372_;
}
else
{
lean_object* v_reuseFailAlloc_1375_; 
v_reuseFailAlloc_1375_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v_reuseFailAlloc_1375_, 0, v___y_1371_);
lean_ctor_set(v_reuseFailAlloc_1375_, 1, v_a_1363_);
v___x_1373_ = v_reuseFailAlloc_1375_;
goto v_reusejp_1372_;
}
v_reusejp_1372_:
{
v_a_1362_ = v_tail_1366_;
v_a_1363_ = v___x_1373_;
goto _start;
}
}
}
}
}
}
static lean_object* _init_lp_semantics_Try_giveBack___closed__0(void){
_start:
{
lean_object* v___x_1398_; lean_object* v___x_1399_; lean_object* v___x_1400_; 
v___x_1398_ = lean_box(0);
v___x_1399_ = ((lean_object*)(lp_semantics_Try_takePlace));
v___x_1400_ = lp_semantics_List_mapTR_loop___at___00Try_giveBack_spec__0(v___x_1399_, v___x_1398_);
return v___x_1400_;
}
}
static lean_object* _init_lp_semantics_Try_giveBack(void){
_start:
{
lean_object* v___x_1401_; 
v___x_1401_ = lean_obj_once(&lp_semantics_Try_giveBack___closed__0, &lp_semantics_Try_giveBack___closed__0_once, _init_lp_semantics_Try_giveBack___closed__0);
return v___x_1401_;
}
}
LEAN_EXPORT lean_object* lp_semantics_List_mapTR_loop___at___00Try_deriveWithoutTheWay_spec__0(lean_object* v_a_1402_, lean_object* v_a_1403_){
_start:
{
if (lean_obj_tag(v_a_1402_) == 0)
{
lean_object* v___x_1404_; 
v___x_1404_ = l_List_reverse___redArg(v_a_1403_);
return v___x_1404_;
}
else
{
lean_object* v_head_1405_; lean_object* v_tail_1406_; lean_object* v___x_1408_; uint8_t v_isShared_1409_; uint8_t v_isSharedCheck_1427_; 
v_head_1405_ = lean_ctor_get(v_a_1402_, 0);
v_tail_1406_ = lean_ctor_get(v_a_1402_, 1);
v_isSharedCheck_1427_ = !lean_is_exclusive(v_a_1402_);
if (v_isSharedCheck_1427_ == 0)
{
v___x_1408_ = v_a_1402_;
v_isShared_1409_ = v_isSharedCheck_1427_;
goto v_resetjp_1407_;
}
else
{
lean_inc(v_tail_1406_);
lean_inc(v_head_1405_);
lean_dec(v_a_1402_);
v___x_1408_ = lean_box(0);
v_isShared_1409_ = v_isSharedCheck_1427_;
goto v_resetjp_1407_;
}
v_resetjp_1407_:
{
lean_object* v_step_1410_; uint8_t v_certain_1411_; lean_object* v_goneWith_1412_; lean_object* v_backWith_1413_; lean_object* v___x_1415_; uint8_t v_isShared_1416_; uint8_t v_isSharedCheck_1426_; 
v_step_1410_ = lean_ctor_get(v_head_1405_, 0);
v_certain_1411_ = lean_ctor_get_uint8(v_head_1405_, sizeof(void*)*3);
v_goneWith_1412_ = lean_ctor_get(v_head_1405_, 1);
v_backWith_1413_ = lean_ctor_get(v_head_1405_, 2);
v_isSharedCheck_1426_ = !lean_is_exclusive(v_head_1405_);
if (v_isSharedCheck_1426_ == 0)
{
v___x_1415_ = v_head_1405_;
v_isShared_1416_ = v_isSharedCheck_1426_;
goto v_resetjp_1414_;
}
else
{
lean_inc(v_backWith_1413_);
lean_inc(v_goneWith_1412_);
lean_inc(v_step_1410_);
lean_dec(v_head_1405_);
v___x_1415_ = lean_box(0);
v_isShared_1416_ = v_isSharedCheck_1426_;
goto v_resetjp_1414_;
}
v_resetjp_1414_:
{
lean_object* v___x_1417_; lean_object* v___x_1418_; lean_object* v___x_1420_; 
v___x_1417_ = lean_box(0);
v___x_1418_ = lp_semantics_List_mapTR_loop___at___00Try_deriveWrongly_spec__0(v_backWith_1413_, v___x_1417_);
if (v_isShared_1416_ == 0)
{
lean_ctor_set(v___x_1415_, 2, v___x_1418_);
v___x_1420_ = v___x_1415_;
goto v_reusejp_1419_;
}
else
{
lean_object* v_reuseFailAlloc_1425_; 
v_reuseFailAlloc_1425_ = lean_alloc_ctor(0, 3, 1);
lean_ctor_set(v_reuseFailAlloc_1425_, 0, v_step_1410_);
lean_ctor_set(v_reuseFailAlloc_1425_, 1, v_goneWith_1412_);
lean_ctor_set(v_reuseFailAlloc_1425_, 2, v___x_1418_);
lean_ctor_set_uint8(v_reuseFailAlloc_1425_, sizeof(void*)*3, v_certain_1411_);
v___x_1420_ = v_reuseFailAlloc_1425_;
goto v_reusejp_1419_;
}
v_reusejp_1419_:
{
lean_object* v___x_1422_; 
if (v_isShared_1409_ == 0)
{
lean_ctor_set(v___x_1408_, 1, v_a_1403_);
lean_ctor_set(v___x_1408_, 0, v___x_1420_);
v___x_1422_ = v___x_1408_;
goto v_reusejp_1421_;
}
else
{
lean_object* v_reuseFailAlloc_1424_; 
v_reuseFailAlloc_1424_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v_reuseFailAlloc_1424_, 0, v___x_1420_);
lean_ctor_set(v_reuseFailAlloc_1424_, 1, v_a_1403_);
v___x_1422_ = v_reuseFailAlloc_1424_;
goto v_reusejp_1421_;
}
v_reusejp_1421_:
{
v_a_1402_ = v_tail_1406_;
v_a_1403_ = v___x_1422_;
goto _start;
}
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_semantics_Try_deriveWithoutTheWay(lean_object* v_p_1428_, lean_object* v_f_1429_){
_start:
{
lean_object* v___x_1430_; 
v___x_1430_ = lp_semantics_PS_derive(v_p_1428_, v_f_1429_);
if (lean_obj_tag(v___x_1430_) == 0)
{
return v___x_1430_;
}
else
{
lean_object* v_parts_1431_; lean_object* v_stops_1432_; lean_object* v___x_1434_; uint8_t v_isShared_1435_; uint8_t v_isSharedCheck_1441_; 
v_parts_1431_ = lean_ctor_get(v___x_1430_, 0);
v_stops_1432_ = lean_ctor_get(v___x_1430_, 1);
v_isSharedCheck_1441_ = !lean_is_exclusive(v___x_1430_);
if (v_isSharedCheck_1441_ == 0)
{
v___x_1434_ = v___x_1430_;
v_isShared_1435_ = v_isSharedCheck_1441_;
goto v_resetjp_1433_;
}
else
{
lean_inc(v_stops_1432_);
lean_inc(v_parts_1431_);
lean_dec(v___x_1430_);
v___x_1434_ = lean_box(0);
v_isShared_1435_ = v_isSharedCheck_1441_;
goto v_resetjp_1433_;
}
v_resetjp_1433_:
{
lean_object* v___x_1436_; lean_object* v___x_1437_; lean_object* v___x_1439_; 
v___x_1436_ = lean_box(0);
v___x_1437_ = lp_semantics_List_mapTR_loop___at___00Try_deriveWithoutTheWay_spec__0(v_parts_1431_, v___x_1436_);
if (v_isShared_1435_ == 0)
{
lean_ctor_set(v___x_1434_, 0, v___x_1437_);
v___x_1439_ = v___x_1434_;
goto v_reusejp_1438_;
}
else
{
lean_object* v_reuseFailAlloc_1440_; 
v_reuseFailAlloc_1440_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v_reuseFailAlloc_1440_, 0, v___x_1437_);
lean_ctor_set(v_reuseFailAlloc_1440_, 1, v_stops_1432_);
v___x_1439_ = v_reuseFailAlloc_1440_;
goto v_reusejp_1438_;
}
v_reusejp_1438_:
{
return v___x_1439_;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_semantics_Try_deriveWithoutTheWay___boxed(lean_object* v_p_1442_, lean_object* v_f_1443_){
_start:
{
lean_object* v_res_1444_; 
v_res_1444_ = lp_semantics_Try_deriveWithoutTheWay(v_p_1442_, v_f_1443_);
lean_dec(v_p_1442_);
return v_res_1444_;
}
}
LEAN_EXPORT lean_object* lp_semantics_List_foldl___at___00List_toString___at___00Try_run_spec__2_spec__4(lean_object* v_x_1446_, lean_object* v_x_1447_){
_start:
{
if (lean_obj_tag(v_x_1447_) == 0)
{
return v_x_1446_;
}
else
{
lean_object* v_head_1448_; lean_object* v_tail_1449_; lean_object* v___x_1450_; lean_object* v___x_1451_; lean_object* v___x_1452_; lean_object* v___x_1453_; 
v_head_1448_ = lean_ctor_get(v_x_1447_, 0);
lean_inc(v_head_1448_);
v_tail_1449_ = lean_ctor_get(v_x_1447_, 1);
lean_inc(v_tail_1449_);
lean_dec_ref_known(v_x_1447_, 2);
v___x_1450_ = ((lean_object*)(lp_semantics_List_foldl___at___00List_toString___at___00Try_run_spec__2_spec__4___closed__0));
v___x_1451_ = lean_string_append(v_x_1446_, v___x_1450_);
v___x_1452_ = l_Nat_reprFast(v_head_1448_);
v___x_1453_ = lean_string_append(v___x_1451_, v___x_1452_);
lean_dec_ref(v___x_1452_);
v_x_1446_ = v___x_1453_;
v_x_1447_ = v_tail_1449_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_semantics_List_toString___at___00Try_run_spec__2(lean_object* v_x_1458_){
_start:
{
if (lean_obj_tag(v_x_1458_) == 0)
{
lean_object* v___x_1459_; 
v___x_1459_ = ((lean_object*)(lp_semantics_List_toString___at___00Try_run_spec__2___closed__0));
return v___x_1459_;
}
else
{
lean_object* v_tail_1460_; 
v_tail_1460_ = lean_ctor_get(v_x_1458_, 1);
if (lean_obj_tag(v_tail_1460_) == 0)
{
lean_object* v_head_1461_; lean_object* v___x_1462_; lean_object* v___x_1463_; lean_object* v___x_1464_; lean_object* v___x_1465_; lean_object* v___x_1466_; 
v_head_1461_ = lean_ctor_get(v_x_1458_, 0);
lean_inc(v_head_1461_);
lean_dec_ref_known(v_x_1458_, 2);
v___x_1462_ = ((lean_object*)(lp_semantics_List_toString___at___00Try_run_spec__2___closed__1));
v___x_1463_ = l_Nat_reprFast(v_head_1461_);
v___x_1464_ = lean_string_append(v___x_1462_, v___x_1463_);
lean_dec_ref(v___x_1463_);
v___x_1465_ = ((lean_object*)(lp_semantics_List_toString___at___00Try_run_spec__2___closed__2));
v___x_1466_ = lean_string_append(v___x_1464_, v___x_1465_);
return v___x_1466_;
}
else
{
lean_object* v_head_1467_; lean_object* v___x_1468_; lean_object* v___x_1469_; lean_object* v___x_1470_; lean_object* v___x_1471_; uint32_t v___x_1472_; lean_object* v___x_1473_; 
lean_inc(v_tail_1460_);
v_head_1467_ = lean_ctor_get(v_x_1458_, 0);
lean_inc(v_head_1467_);
lean_dec_ref_known(v_x_1458_, 2);
v___x_1468_ = ((lean_object*)(lp_semantics_List_toString___at___00Try_run_spec__2___closed__1));
v___x_1469_ = l_Nat_reprFast(v_head_1467_);
v___x_1470_ = lean_string_append(v___x_1468_, v___x_1469_);
lean_dec_ref(v___x_1469_);
v___x_1471_ = lp_semantics_List_foldl___at___00List_toString___at___00Try_run_spec__2_spec__4(v___x_1470_, v_tail_1460_);
v___x_1472_ = 93;
v___x_1473_ = lean_string_push(v___x_1471_, v___x_1472_);
return v___x_1473_;
}
}
}
}
LEAN_EXPORT lean_object* lp_semantics_List_foldl___at___00List_foldl___at___00Std_Format_joinSep___at___00List_repr___at___00Try_run_spec__0_spec__0_spec__1_spec__6(lean_object* v_x_1474_, lean_object* v_x_1475_, lean_object* v_x_1476_){
_start:
{
if (lean_obj_tag(v_x_1476_) == 0)
{
lean_dec(v_x_1474_);
return v_x_1475_;
}
else
{
lean_object* v_head_1477_; lean_object* v_tail_1478_; lean_object* v___x_1480_; uint8_t v_isShared_1481_; uint8_t v_isSharedCheck_1488_; 
v_head_1477_ = lean_ctor_get(v_x_1476_, 0);
v_tail_1478_ = lean_ctor_get(v_x_1476_, 1);
v_isSharedCheck_1488_ = !lean_is_exclusive(v_x_1476_);
if (v_isSharedCheck_1488_ == 0)
{
v___x_1480_ = v_x_1476_;
v_isShared_1481_ = v_isSharedCheck_1488_;
goto v_resetjp_1479_;
}
else
{
lean_inc(v_tail_1478_);
lean_inc(v_head_1477_);
lean_dec(v_x_1476_);
v___x_1480_ = lean_box(0);
v_isShared_1481_ = v_isSharedCheck_1488_;
goto v_resetjp_1479_;
}
v_resetjp_1479_:
{
lean_object* v___x_1483_; 
lean_inc(v_x_1474_);
if (v_isShared_1481_ == 0)
{
lean_ctor_set_tag(v___x_1480_, 5);
lean_ctor_set(v___x_1480_, 1, v_x_1474_);
lean_ctor_set(v___x_1480_, 0, v_x_1475_);
v___x_1483_ = v___x_1480_;
goto v_reusejp_1482_;
}
else
{
lean_object* v_reuseFailAlloc_1487_; 
v_reuseFailAlloc_1487_ = lean_alloc_ctor(5, 2, 0);
lean_ctor_set(v_reuseFailAlloc_1487_, 0, v_x_1475_);
lean_ctor_set(v_reuseFailAlloc_1487_, 1, v_x_1474_);
v___x_1483_ = v_reuseFailAlloc_1487_;
goto v_reusejp_1482_;
}
v_reusejp_1482_:
{
lean_object* v___x_1484_; lean_object* v___x_1485_; 
v___x_1484_ = lp_semantics_PS_instReprStep_repr___redArg(v_head_1477_);
v___x_1485_ = lean_alloc_ctor(5, 2, 0);
lean_ctor_set(v___x_1485_, 0, v___x_1483_);
lean_ctor_set(v___x_1485_, 1, v___x_1484_);
v_x_1475_ = v___x_1485_;
v_x_1476_ = v_tail_1478_;
goto _start;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_semantics_List_foldl___at___00Std_Format_joinSep___at___00List_repr___at___00Try_run_spec__0_spec__0_spec__1(lean_object* v_x_1489_, lean_object* v_x_1490_, lean_object* v_x_1491_){
_start:
{
if (lean_obj_tag(v_x_1491_) == 0)
{
lean_dec(v_x_1489_);
return v_x_1490_;
}
else
{
lean_object* v_head_1492_; lean_object* v_tail_1493_; lean_object* v___x_1495_; uint8_t v_isShared_1496_; uint8_t v_isSharedCheck_1503_; 
v_head_1492_ = lean_ctor_get(v_x_1491_, 0);
v_tail_1493_ = lean_ctor_get(v_x_1491_, 1);
v_isSharedCheck_1503_ = !lean_is_exclusive(v_x_1491_);
if (v_isSharedCheck_1503_ == 0)
{
v___x_1495_ = v_x_1491_;
v_isShared_1496_ = v_isSharedCheck_1503_;
goto v_resetjp_1494_;
}
else
{
lean_inc(v_tail_1493_);
lean_inc(v_head_1492_);
lean_dec(v_x_1491_);
v___x_1495_ = lean_box(0);
v_isShared_1496_ = v_isSharedCheck_1503_;
goto v_resetjp_1494_;
}
v_resetjp_1494_:
{
lean_object* v___x_1498_; 
lean_inc(v_x_1489_);
if (v_isShared_1496_ == 0)
{
lean_ctor_set_tag(v___x_1495_, 5);
lean_ctor_set(v___x_1495_, 1, v_x_1489_);
lean_ctor_set(v___x_1495_, 0, v_x_1490_);
v___x_1498_ = v___x_1495_;
goto v_reusejp_1497_;
}
else
{
lean_object* v_reuseFailAlloc_1502_; 
v_reuseFailAlloc_1502_ = lean_alloc_ctor(5, 2, 0);
lean_ctor_set(v_reuseFailAlloc_1502_, 0, v_x_1490_);
lean_ctor_set(v_reuseFailAlloc_1502_, 1, v_x_1489_);
v___x_1498_ = v_reuseFailAlloc_1502_;
goto v_reusejp_1497_;
}
v_reusejp_1497_:
{
lean_object* v___x_1499_; lean_object* v___x_1500_; lean_object* v___x_1501_; 
v___x_1499_ = lp_semantics_PS_instReprStep_repr___redArg(v_head_1492_);
v___x_1500_ = lean_alloc_ctor(5, 2, 0);
lean_ctor_set(v___x_1500_, 0, v___x_1498_);
lean_ctor_set(v___x_1500_, 1, v___x_1499_);
v___x_1501_ = lp_semantics_List_foldl___at___00List_foldl___at___00Std_Format_joinSep___at___00List_repr___at___00Try_run_spec__0_spec__0_spec__1_spec__6(v_x_1489_, v___x_1500_, v_tail_1493_);
return v___x_1501_;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_semantics_Std_Format_joinSep___at___00List_repr___at___00Try_run_spec__0_spec__0(lean_object* v_x_1504_, lean_object* v_x_1505_){
_start:
{
if (lean_obj_tag(v_x_1504_) == 0)
{
lean_object* v___x_1506_; 
lean_dec(v_x_1505_);
v___x_1506_ = lean_box(0);
return v___x_1506_;
}
else
{
lean_object* v_tail_1507_; 
v_tail_1507_ = lean_ctor_get(v_x_1504_, 1);
if (lean_obj_tag(v_tail_1507_) == 0)
{
lean_object* v_head_1508_; lean_object* v___x_1509_; 
lean_dec(v_x_1505_);
v_head_1508_ = lean_ctor_get(v_x_1504_, 0);
lean_inc(v_head_1508_);
lean_dec_ref_known(v_x_1504_, 2);
v___x_1509_ = lp_semantics_PS_instReprStep_repr___redArg(v_head_1508_);
return v___x_1509_;
}
else
{
lean_object* v_head_1510_; lean_object* v___x_1511_; lean_object* v___x_1512_; 
lean_inc(v_tail_1507_);
v_head_1510_ = lean_ctor_get(v_x_1504_, 0);
lean_inc(v_head_1510_);
lean_dec_ref_known(v_x_1504_, 2);
v___x_1511_ = lp_semantics_PS_instReprStep_repr___redArg(v_head_1510_);
v___x_1512_ = lp_semantics_List_foldl___at___00Std_Format_joinSep___at___00List_repr___at___00Try_run_spec__0_spec__0_spec__1(v_x_1505_, v___x_1511_, v_tail_1507_);
return v___x_1512_;
}
}
}
}
static lean_object* _init_lp_semantics_List_repr___at___00Try_run_spec__0___redArg___closed__4(void){
_start:
{
lean_object* v___x_1521_; lean_object* v___x_1522_; 
v___x_1521_ = ((lean_object*)(lp_semantics_List_toString___at___00Try_run_spec__2___closed__1));
v___x_1522_ = lean_string_length(v___x_1521_);
return v___x_1522_;
}
}
static lean_object* _init_lp_semantics_List_repr___at___00Try_run_spec__0___redArg___closed__5(void){
_start:
{
lean_object* v___x_1523_; lean_object* v___x_1524_; 
v___x_1523_ = lean_obj_once(&lp_semantics_List_repr___at___00Try_run_spec__0___redArg___closed__4, &lp_semantics_List_repr___at___00Try_run_spec__0___redArg___closed__4_once, _init_lp_semantics_List_repr___at___00Try_run_spec__0___redArg___closed__4);
v___x_1524_ = lean_nat_to_int(v___x_1523_);
return v___x_1524_;
}
}
LEAN_EXPORT lean_object* lp_semantics_List_repr___at___00Try_run_spec__0___redArg(lean_object* v_a_1529_){
_start:
{
if (lean_obj_tag(v_a_1529_) == 0)
{
lean_object* v___x_1530_; 
v___x_1530_ = ((lean_object*)(lp_semantics_List_repr___at___00Try_run_spec__0___redArg___closed__0));
return v___x_1530_;
}
else
{
lean_object* v___x_1531_; lean_object* v___x_1532_; lean_object* v___x_1533_; lean_object* v___x_1534_; lean_object* v___x_1535_; lean_object* v___x_1536_; lean_object* v___x_1537_; lean_object* v___x_1538_; uint8_t v___x_1539_; lean_object* v___x_1540_; 
v___x_1531_ = ((lean_object*)(lp_semantics_List_repr___at___00Try_run_spec__0___redArg___closed__3));
v___x_1532_ = lp_semantics_Std_Format_joinSep___at___00List_repr___at___00Try_run_spec__0_spec__0(v_a_1529_, v___x_1531_);
v___x_1533_ = lean_obj_once(&lp_semantics_List_repr___at___00Try_run_spec__0___redArg___closed__5, &lp_semantics_List_repr___at___00Try_run_spec__0___redArg___closed__5_once, _init_lp_semantics_List_repr___at___00Try_run_spec__0___redArg___closed__5);
v___x_1534_ = ((lean_object*)(lp_semantics_List_repr___at___00Try_run_spec__0___redArg___closed__6));
v___x_1535_ = lean_alloc_ctor(5, 2, 0);
lean_ctor_set(v___x_1535_, 0, v___x_1534_);
lean_ctor_set(v___x_1535_, 1, v___x_1532_);
v___x_1536_ = ((lean_object*)(lp_semantics_List_repr___at___00Try_run_spec__0___redArg___closed__7));
v___x_1537_ = lean_alloc_ctor(5, 2, 0);
lean_ctor_set(v___x_1537_, 0, v___x_1535_);
lean_ctor_set(v___x_1537_, 1, v___x_1536_);
v___x_1538_ = lean_alloc_ctor(4, 2, 0);
lean_ctor_set(v___x_1538_, 0, v___x_1533_);
lean_ctor_set(v___x_1538_, 1, v___x_1537_);
v___x_1539_ = 0;
v___x_1540_ = lean_alloc_ctor(6, 1, 1);
lean_ctor_set(v___x_1540_, 0, v___x_1538_);
lean_ctor_set_uint8(v___x_1540_, sizeof(void*)*1, v___x_1539_);
return v___x_1540_;
}
}
}
LEAN_EXPORT lean_object* lp_semantics_IO_print___at___00IO_println___at___00Try_run_spec__1_spec__2(lean_object* v_s_1541_){
_start:
{
lean_object* v___x_1543_; lean_object* v_putStr_1544_; lean_object* v___x_1545_; 
v___x_1543_ = lean_get_stdout();
v_putStr_1544_ = lean_ctor_get(v___x_1543_, 4);
lean_inc_ref(v_putStr_1544_);
lean_dec_ref(v___x_1543_);
v___x_1545_ = lean_apply_2(v_putStr_1544_, v_s_1541_, lean_box(0));
return v___x_1545_;
}
}
LEAN_EXPORT lean_object* lp_semantics_IO_print___at___00IO_println___at___00Try_run_spec__1_spec__2___boxed(lean_object* v_s_1546_, lean_object* v_a_1547_){
_start:
{
lean_object* v_res_1548_; 
v_res_1548_ = lp_semantics_IO_print___at___00IO_println___at___00Try_run_spec__1_spec__2(v_s_1546_);
return v_res_1548_;
}
}
LEAN_EXPORT lean_object* lp_semantics_IO_println___at___00Try_run_spec__1(lean_object* v_s_1549_){
_start:
{
uint32_t v___x_1551_; lean_object* v___x_1552_; lean_object* v___x_1553_; 
v___x_1551_ = 10;
v___x_1552_ = lean_string_push(v_s_1549_, v___x_1551_);
v___x_1553_ = lp_semantics_IO_print___at___00IO_println___at___00Try_run_spec__1_spec__2(v___x_1552_);
return v___x_1553_;
}
}
LEAN_EXPORT lean_object* lp_semantics_IO_println___at___00Try_run_spec__1___boxed(lean_object* v_s_1554_, lean_object* v_a_1555_){
_start:
{
lean_object* v_res_1556_; 
v_res_1556_ = lp_semantics_IO_println___at___00Try_run_spec__1(v_s_1554_);
return v_res_1556_;
}
}
LEAN_EXPORT uint8_t lp_semantics_List_forIn_x27_loop___at___00Try_run_spec__3___redArg___lam__0(lean_object* v_snd_1557_, lean_object* v___y_1558_){
_start:
{
uint8_t v___x_1559_; 
v___x_1559_ = l_List_elem___at___00Lean_Meta_Occurrences_contains_spec__0(v___y_1558_, v_snd_1557_);
return v___x_1559_;
}
}
LEAN_EXPORT lean_object* lp_semantics_List_forIn_x27_loop___at___00Try_run_spec__3___redArg___lam__0___boxed(lean_object* v_snd_1560_, lean_object* v___y_1561_){
_start:
{
uint8_t v_res_1562_; lean_object* v_r_1563_; 
v_res_1562_ = lp_semantics_List_forIn_x27_loop___at___00Try_run_spec__3___redArg___lam__0(v_snd_1560_, v___y_1561_);
lean_dec(v___y_1561_);
lean_dec(v_snd_1560_);
v_r_1563_ = lean_box(v_res_1562_);
return v_r_1563_;
}
}
LEAN_EXPORT lean_object* lp_semantics_List_forIn_x27_loop___at___00Try_run_spec__3___redArg(lean_object* v_make_1572_, lean_object* v_derive_1573_, lean_object* v_as_x27_1574_, lean_object* v_b_1575_){
_start:
{
if (lean_obj_tag(v_as_x27_1574_) == 0)
{
lean_object* v___x_1577_; 
lean_dec_ref(v_derive_1573_);
lean_dec_ref(v_make_1572_);
v___x_1577_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_1577_, 0, v_b_1575_);
return v___x_1577_;
}
else
{
lean_object* v_head_1578_; lean_object* v_tail_1579_; lean_object* v___x_1580_; lean_object* v___x_1581_; lean_object* v___x_1582_; lean_object* v___x_1583_; lean_object* v___x_1584_; lean_object* v___x_1585_; lean_object* v_fst_1586_; lean_object* v___x_1588_; uint8_t v_isShared_1589_; uint8_t v_isSharedCheck_1726_; 
v_head_1578_ = lean_ctor_get(v_as_x27_1574_, 0);
v_tail_1579_ = lean_ctor_get(v_as_x27_1574_, 1);
v___x_1580_ = lean_unsigned_to_nat(2u);
v___x_1581_ = lean_unsigned_to_nat(4u);
v___x_1582_ = lean_nat_mod(v_head_1578_, v___x_1581_);
v___x_1583_ = lean_nat_add(v___x_1580_, v___x_1582_);
lean_dec(v___x_1582_);
v___x_1584_ = l_mkStdGen(v_head_1578_);
lean_inc_ref(v_make_1572_);
v___x_1585_ = lean_apply_2(v_make_1572_, v___x_1583_, v___x_1584_);
v_fst_1586_ = lean_ctor_get(v___x_1585_, 0);
v_isSharedCheck_1726_ = !lean_is_exclusive(v___x_1585_);
if (v_isSharedCheck_1726_ == 0)
{
lean_object* v_unused_1727_; 
v_unused_1727_ = lean_ctor_get(v___x_1585_, 1);
lean_dec(v_unused_1727_);
v___x_1588_ = v___x_1585_;
v_isShared_1589_ = v_isSharedCheck_1726_;
goto v_resetjp_1587_;
}
else
{
lean_inc(v_fst_1586_);
lean_dec(v___x_1585_);
v___x_1588_ = lean_box(0);
v_isShared_1589_ = v_isSharedCheck_1726_;
goto v_resetjp_1587_;
}
v_resetjp_1587_:
{
lean_object* v_snd_1590_; lean_object* v___x_1592_; uint8_t v_isShared_1593_; uint8_t v_isSharedCheck_1724_; 
v_snd_1590_ = lean_ctor_get(v_b_1575_, 1);
v_isSharedCheck_1724_ = !lean_is_exclusive(v_b_1575_);
if (v_isSharedCheck_1724_ == 0)
{
lean_object* v_unused_1725_; 
v_unused_1725_ = lean_ctor_get(v_b_1575_, 0);
lean_dec(v_unused_1725_);
v___x_1592_ = v_b_1575_;
v_isShared_1593_ = v_isSharedCheck_1724_;
goto v_resetjp_1591_;
}
else
{
lean_inc(v_snd_1590_);
lean_dec(v_b_1575_);
v___x_1592_ = lean_box(0);
v_isShared_1593_ = v_isSharedCheck_1724_;
goto v_resetjp_1591_;
}
v_resetjp_1591_:
{
uint8_t v___x_1594_; 
lean_inc(v_fst_1586_);
v___x_1594_ = lp_semantics_PS_wellFormed(v_fst_1586_);
if (v___x_1594_ == 0)
{
lean_object* v___x_1595_; lean_object* v___x_1596_; lean_object* v___x_1597_; lean_object* v___x_1598_; lean_object* v___x_1599_; lean_object* v___x_1600_; lean_object* v___x_1601_; lean_object* v___x_1602_; lean_object* v___x_1603_; lean_object* v___x_1604_; lean_object* v___x_1605_; 
lean_dec_ref(v_derive_1573_);
lean_dec_ref(v_make_1572_);
v___x_1595_ = ((lean_object*)(lp_semantics_List_forIn_x27_loop___at___00Try_run_spec__3___redArg___closed__0));
lean_inc(v_head_1578_);
v___x_1596_ = l_Nat_reprFast(v_head_1578_);
v___x_1597_ = lean_string_append(v___x_1595_, v___x_1596_);
lean_dec_ref(v___x_1596_);
v___x_1598_ = ((lean_object*)(lp_semantics_List_forIn_x27_loop___at___00Try_run_spec__3___redArg___closed__1));
v___x_1599_ = lean_string_append(v___x_1597_, v___x_1598_);
v___x_1600_ = lean_unsigned_to_nat(0u);
v___x_1601_ = lp_semantics_List_repr___at___00Try_run_spec__0___redArg(v_fst_1586_);
v___x_1602_ = lean_unsigned_to_nat(120u);
v___x_1603_ = l_Std_Format_pretty(v___x_1601_, v___x_1602_, v___x_1600_, v___x_1600_);
v___x_1604_ = lean_string_append(v___x_1599_, v___x_1603_);
lean_dec_ref(v___x_1603_);
v___x_1605_ = lp_semantics_IO_println___at___00Try_run_spec__1(v___x_1604_);
if (lean_obj_tag(v___x_1605_) == 0)
{
lean_object* v___x_1607_; uint8_t v_isShared_1608_; uint8_t v_isSharedCheck_1620_; 
v_isSharedCheck_1620_ = !lean_is_exclusive(v___x_1605_);
if (v_isSharedCheck_1620_ == 0)
{
lean_object* v_unused_1621_; 
v_unused_1621_ = lean_ctor_get(v___x_1605_, 0);
lean_dec(v_unused_1621_);
v___x_1607_ = v___x_1605_;
v_isShared_1608_ = v_isSharedCheck_1620_;
goto v_resetjp_1606_;
}
else
{
lean_dec(v___x_1605_);
v___x_1607_ = lean_box(0);
v_isShared_1608_ = v_isSharedCheck_1620_;
goto v_resetjp_1606_;
}
v_resetjp_1606_:
{
lean_object* v___x_1609_; lean_object* v___x_1611_; 
v___x_1609_ = lean_box(v___x_1594_);
lean_inc(v_snd_1590_);
if (v_isShared_1593_ == 0)
{
lean_ctor_set(v___x_1592_, 1, v___x_1609_);
lean_ctor_set(v___x_1592_, 0, v_snd_1590_);
v___x_1611_ = v___x_1592_;
goto v_reusejp_1610_;
}
else
{
lean_object* v_reuseFailAlloc_1619_; 
v_reuseFailAlloc_1619_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_1619_, 0, v_snd_1590_);
lean_ctor_set(v_reuseFailAlloc_1619_, 1, v___x_1609_);
v___x_1611_ = v_reuseFailAlloc_1619_;
goto v_reusejp_1610_;
}
v_reusejp_1610_:
{
lean_object* v___x_1612_; lean_object* v___x_1614_; 
v___x_1612_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_1612_, 0, v___x_1611_);
if (v_isShared_1589_ == 0)
{
lean_ctor_set(v___x_1588_, 1, v_snd_1590_);
lean_ctor_set(v___x_1588_, 0, v___x_1612_);
v___x_1614_ = v___x_1588_;
goto v_reusejp_1613_;
}
else
{
lean_object* v_reuseFailAlloc_1618_; 
v_reuseFailAlloc_1618_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_1618_, 0, v___x_1612_);
lean_ctor_set(v_reuseFailAlloc_1618_, 1, v_snd_1590_);
v___x_1614_ = v_reuseFailAlloc_1618_;
goto v_reusejp_1613_;
}
v_reusejp_1613_:
{
lean_object* v___x_1616_; 
if (v_isShared_1608_ == 0)
{
lean_ctor_set(v___x_1607_, 0, v___x_1614_);
v___x_1616_ = v___x_1607_;
goto v_reusejp_1615_;
}
else
{
lean_object* v_reuseFailAlloc_1617_; 
v_reuseFailAlloc_1617_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1617_, 0, v___x_1614_);
v___x_1616_ = v_reuseFailAlloc_1617_;
goto v_reusejp_1615_;
}
v_reusejp_1615_:
{
return v___x_1616_;
}
}
}
}
}
else
{
lean_object* v_a_1622_; lean_object* v___x_1624_; uint8_t v_isShared_1625_; uint8_t v_isSharedCheck_1629_; 
lean_del_object(v___x_1592_);
lean_dec(v_snd_1590_);
lean_del_object(v___x_1588_);
v_a_1622_ = lean_ctor_get(v___x_1605_, 0);
v_isSharedCheck_1629_ = !lean_is_exclusive(v___x_1605_);
if (v_isSharedCheck_1629_ == 0)
{
v___x_1624_ = v___x_1605_;
v_isShared_1625_ = v_isSharedCheck_1629_;
goto v_resetjp_1623_;
}
else
{
lean_inc(v_a_1622_);
lean_dec(v___x_1605_);
v___x_1624_ = lean_box(0);
v_isShared_1625_ = v_isSharedCheck_1629_;
goto v_resetjp_1623_;
}
v_resetjp_1623_:
{
lean_object* v___x_1627_; 
if (v_isShared_1625_ == 0)
{
v___x_1627_ = v___x_1624_;
goto v_reusejp_1626_;
}
else
{
lean_object* v_reuseFailAlloc_1628_; 
v_reuseFailAlloc_1628_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1628_, 0, v_a_1622_);
v___x_1627_ = v_reuseFailAlloc_1628_;
goto v_reusejp_1626_;
}
v_reusejp_1626_:
{
return v___x_1627_;
}
}
}
}
else
{
lean_object* v___x_1630_; lean_object* v_fst_1631_; lean_object* v_snd_1632_; lean_object* v___x_1634_; uint8_t v_isShared_1635_; uint8_t v_isSharedCheck_1723_; 
lean_del_object(v___x_1592_);
lean_del_object(v___x_1588_);
lean_inc(v_fst_1586_);
lean_inc_ref(v_derive_1573_);
v___x_1630_ = lp_semantics_Try_check(v_derive_1573_, v_fst_1586_);
v_fst_1631_ = lean_ctor_get(v___x_1630_, 0);
v_snd_1632_ = lean_ctor_get(v___x_1630_, 1);
v_isSharedCheck_1723_ = !lean_is_exclusive(v___x_1630_);
if (v_isSharedCheck_1723_ == 0)
{
v___x_1634_ = v___x_1630_;
v_isShared_1635_ = v_isSharedCheck_1723_;
goto v_resetjp_1633_;
}
else
{
lean_inc(v_snd_1632_);
lean_inc(v_fst_1631_);
lean_dec(v___x_1630_);
v___x_1634_ = lean_box(0);
v_isShared_1635_ = v_isSharedCheck_1723_;
goto v_resetjp_1633_;
}
v_resetjp_1633_:
{
lean_object* v___x_1636_; 
v___x_1636_ = lean_nat_add(v_snd_1590_, v_fst_1631_);
lean_dec(v_fst_1631_);
lean_dec(v_snd_1590_);
if (lean_obj_tag(v_snd_1632_) == 1)
{
lean_object* v_val_1637_; lean_object* v___x_1639_; uint8_t v_isShared_1640_; uint8_t v_isSharedCheck_1717_; 
lean_del_object(v___x_1634_);
lean_dec_ref(v_make_1572_);
v_val_1637_ = lean_ctor_get(v_snd_1632_, 0);
v_isSharedCheck_1717_ = !lean_is_exclusive(v_snd_1632_);
if (v_isSharedCheck_1717_ == 0)
{
v___x_1639_ = v_snd_1632_;
v_isShared_1640_ = v_isSharedCheck_1717_;
goto v_resetjp_1638_;
}
else
{
lean_inc(v_val_1637_);
lean_dec(v_snd_1632_);
v___x_1639_ = lean_box(0);
v_isShared_1640_ = v_isSharedCheck_1717_;
goto v_resetjp_1638_;
}
v_resetjp_1638_:
{
lean_object* v_snd_1641_; lean_object* v_fst_1642_; lean_object* v___x_1644_; uint8_t v_isShared_1645_; uint8_t v_isSharedCheck_1716_; 
v_snd_1641_ = lean_ctor_get(v_val_1637_, 1);
v_fst_1642_ = lean_ctor_get(v_val_1637_, 0);
v_isSharedCheck_1716_ = !lean_is_exclusive(v_val_1637_);
if (v_isSharedCheck_1716_ == 0)
{
v___x_1644_ = v_val_1637_;
v_isShared_1645_ = v_isSharedCheck_1716_;
goto v_resetjp_1643_;
}
else
{
lean_inc(v_snd_1641_);
lean_inc(v_fst_1642_);
lean_dec(v_val_1637_);
v___x_1644_ = lean_box(0);
v_isShared_1645_ = v_isSharedCheck_1716_;
goto v_resetjp_1643_;
}
v_resetjp_1643_:
{
lean_object* v_fst_1646_; lean_object* v_snd_1647_; lean_object* v___x_1649_; uint8_t v_isShared_1650_; uint8_t v_isSharedCheck_1715_; 
v_fst_1646_ = lean_ctor_get(v_snd_1641_, 0);
v_snd_1647_ = lean_ctor_get(v_snd_1641_, 1);
v_isSharedCheck_1715_ = !lean_is_exclusive(v_snd_1641_);
if (v_isSharedCheck_1715_ == 0)
{
v___x_1649_ = v_snd_1641_;
v_isShared_1650_ = v_isSharedCheck_1715_;
goto v_resetjp_1648_;
}
else
{
lean_inc(v_snd_1647_);
lean_inc(v_fst_1646_);
lean_dec(v_snd_1641_);
v___x_1649_ = lean_box(0);
v_isShared_1650_ = v_isSharedCheck_1715_;
goto v_resetjp_1648_;
}
v_resetjp_1648_:
{
lean_object* v___f_1651_; uint8_t v___x_1652_; lean_object* v___x_1653_; lean_object* v___x_1654_; lean_object* v___x_1655_; lean_object* v___x_1656_; lean_object* v___x_1657_; lean_object* v___x_1658_; lean_object* v___x_1659_; lean_object* v___x_1660_; lean_object* v___x_1661_; lean_object* v___x_1662_; lean_object* v___x_1663_; lean_object* v___x_1664_; lean_object* v___x_1665_; lean_object* v___x_1666_; lean_object* v___x_1667_; lean_object* v___x_1668_; lean_object* v___x_1669_; lean_object* v___x_1670_; lean_object* v___x_1671_; lean_object* v___x_1672_; lean_object* v___x_1673_; lean_object* v___x_1674_; lean_object* v___x_1675_; lean_object* v___x_1676_; lean_object* v___x_1677_; lean_object* v___x_1678_; lean_object* v___x_1679_; lean_object* v___x_1680_; lean_object* v___x_1681_; lean_object* v___x_1682_; lean_object* v___x_1683_; lean_object* v___x_1684_; lean_object* v___x_1685_; lean_object* v___x_1686_; lean_object* v___x_1687_; lean_object* v___x_1688_; 
lean_inc(v_snd_1647_);
v___f_1651_ = lean_alloc_closure((void*)(lp_semantics_List_forIn_x27_loop___at___00Try_run_spec__3___redArg___lam__0___boxed), 2, 1);
lean_closure_set(v___f_1651_, 0, v_snd_1647_);
v___x_1652_ = 0;
v___x_1653_ = ((lean_object*)(lp_semantics_List_forIn_x27_loop___at___00Try_run_spec__3___redArg___closed__0));
lean_inc(v_head_1578_);
v___x_1654_ = l_Nat_reprFast(v_head_1578_);
v___x_1655_ = lean_string_append(v___x_1653_, v___x_1654_);
lean_dec_ref(v___x_1654_);
v___x_1656_ = ((lean_object*)(lp_semantics_List_forIn_x27_loop___at___00Try_run_spec__3___redArg___closed__2));
v___x_1657_ = lean_string_append(v___x_1655_, v___x_1656_);
lean_inc(v_fst_1642_);
v___x_1658_ = l_Nat_reprFast(v_fst_1642_);
v___x_1659_ = lean_string_append(v___x_1657_, v___x_1658_);
lean_dec_ref(v___x_1658_);
v___x_1660_ = ((lean_object*)(lp_semantics_List_forIn_x27_loop___at___00Try_run_spec__3___redArg___closed__3));
v___x_1661_ = lean_string_append(v___x_1659_, v___x_1660_);
lean_inc(v_fst_1646_);
v___x_1662_ = l_List_reverse___redArg(v_fst_1646_);
v___x_1663_ = lp_semantics_List_toString___at___00Try_run_spec__2(v___x_1662_);
v___x_1664_ = lean_string_append(v___x_1661_, v___x_1663_);
lean_dec_ref(v___x_1663_);
v___x_1665_ = ((lean_object*)(lp_semantics_List_forIn_x27_loop___at___00Try_run_spec__3___redArg___closed__4));
v___x_1666_ = lean_string_append(v___x_1664_, v___x_1665_);
v___x_1667_ = lp_semantics_List_toString___at___00Try_run_spec__2(v_snd_1647_);
v___x_1668_ = lean_string_append(v___x_1666_, v___x_1667_);
lean_dec_ref(v___x_1667_);
v___x_1669_ = ((lean_object*)(lp_semantics_List_forIn_x27_loop___at___00Try_run_spec__3___redArg___closed__5));
v___x_1670_ = lean_string_append(v___x_1668_, v___x_1669_);
v___x_1671_ = lean_unsigned_to_nat(0u);
lean_inc_n(v_fst_1586_, 2);
v___x_1672_ = lp_semantics_List_repr___at___00Try_run_spec__0___redArg(v_fst_1586_);
v___x_1673_ = lean_unsigned_to_nat(120u);
v___x_1674_ = l_Std_Format_pretty(v___x_1672_, v___x_1673_, v___x_1671_, v___x_1671_);
v___x_1675_ = lean_string_append(v___x_1670_, v___x_1674_);
lean_dec_ref(v___x_1674_);
v___x_1676_ = ((lean_object*)(lp_semantics_List_forIn_x27_loop___at___00Try_run_spec__3___redArg___closed__6));
v___x_1677_ = lean_string_append(v___x_1675_, v___x_1676_);
v___x_1678_ = lean_apply_2(v_derive_1573_, v_fst_1586_, v_fst_1642_);
v___x_1679_ = lp_semantics_PS_instReprTold_repr(v___x_1678_, v___x_1671_);
v___x_1680_ = l_Std_Format_pretty(v___x_1679_, v___x_1673_, v___x_1671_, v___x_1671_);
v___x_1681_ = lean_string_append(v___x_1677_, v___x_1680_);
lean_dec_ref(v___x_1680_);
v___x_1682_ = ((lean_object*)(lp_semantics_List_forIn_x27_loop___at___00Try_run_spec__3___redArg___closed__7));
v___x_1683_ = lean_string_append(v___x_1681_, v___x_1682_);
v___x_1684_ = lp_semantics_PS_ending(v_fst_1586_, v_fst_1646_, v___f_1651_);
lean_dec(v_fst_1586_);
v___x_1685_ = lp_semantics_PS_instReprEnding_repr(v___x_1684_, v___x_1671_);
v___x_1686_ = l_Std_Format_pretty(v___x_1685_, v___x_1673_, v___x_1671_, v___x_1671_);
v___x_1687_ = lean_string_append(v___x_1683_, v___x_1686_);
lean_dec_ref(v___x_1686_);
v___x_1688_ = lp_semantics_IO_println___at___00Try_run_spec__1(v___x_1687_);
if (lean_obj_tag(v___x_1688_) == 0)
{
lean_object* v___x_1690_; uint8_t v_isShared_1691_; uint8_t v_isSharedCheck_1705_; 
v_isSharedCheck_1705_ = !lean_is_exclusive(v___x_1688_);
if (v_isSharedCheck_1705_ == 0)
{
lean_object* v_unused_1706_; 
v_unused_1706_ = lean_ctor_get(v___x_1688_, 0);
lean_dec(v_unused_1706_);
v___x_1690_ = v___x_1688_;
v_isShared_1691_ = v_isSharedCheck_1705_;
goto v_resetjp_1689_;
}
else
{
lean_dec(v___x_1688_);
v___x_1690_ = lean_box(0);
v_isShared_1691_ = v_isSharedCheck_1705_;
goto v_resetjp_1689_;
}
v_resetjp_1689_:
{
lean_object* v___x_1692_; lean_object* v___x_1694_; 
v___x_1692_ = lean_box(v___x_1652_);
lean_inc(v___x_1636_);
if (v_isShared_1650_ == 0)
{
lean_ctor_set(v___x_1649_, 1, v___x_1692_);
lean_ctor_set(v___x_1649_, 0, v___x_1636_);
v___x_1694_ = v___x_1649_;
goto v_reusejp_1693_;
}
else
{
lean_object* v_reuseFailAlloc_1704_; 
v_reuseFailAlloc_1704_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_1704_, 0, v___x_1636_);
lean_ctor_set(v_reuseFailAlloc_1704_, 1, v___x_1692_);
v___x_1694_ = v_reuseFailAlloc_1704_;
goto v_reusejp_1693_;
}
v_reusejp_1693_:
{
lean_object* v___x_1696_; 
if (v_isShared_1640_ == 0)
{
lean_ctor_set(v___x_1639_, 0, v___x_1694_);
v___x_1696_ = v___x_1639_;
goto v_reusejp_1695_;
}
else
{
lean_object* v_reuseFailAlloc_1703_; 
v_reuseFailAlloc_1703_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1703_, 0, v___x_1694_);
v___x_1696_ = v_reuseFailAlloc_1703_;
goto v_reusejp_1695_;
}
v_reusejp_1695_:
{
lean_object* v___x_1698_; 
if (v_isShared_1645_ == 0)
{
lean_ctor_set(v___x_1644_, 1, v___x_1636_);
lean_ctor_set(v___x_1644_, 0, v___x_1696_);
v___x_1698_ = v___x_1644_;
goto v_reusejp_1697_;
}
else
{
lean_object* v_reuseFailAlloc_1702_; 
v_reuseFailAlloc_1702_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_1702_, 0, v___x_1696_);
lean_ctor_set(v_reuseFailAlloc_1702_, 1, v___x_1636_);
v___x_1698_ = v_reuseFailAlloc_1702_;
goto v_reusejp_1697_;
}
v_reusejp_1697_:
{
lean_object* v___x_1700_; 
if (v_isShared_1691_ == 0)
{
lean_ctor_set(v___x_1690_, 0, v___x_1698_);
v___x_1700_ = v___x_1690_;
goto v_reusejp_1699_;
}
else
{
lean_object* v_reuseFailAlloc_1701_; 
v_reuseFailAlloc_1701_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1701_, 0, v___x_1698_);
v___x_1700_ = v_reuseFailAlloc_1701_;
goto v_reusejp_1699_;
}
v_reusejp_1699_:
{
return v___x_1700_;
}
}
}
}
}
}
else
{
lean_object* v_a_1707_; lean_object* v___x_1709_; uint8_t v_isShared_1710_; uint8_t v_isSharedCheck_1714_; 
lean_del_object(v___x_1649_);
lean_del_object(v___x_1644_);
lean_del_object(v___x_1639_);
lean_dec(v___x_1636_);
v_a_1707_ = lean_ctor_get(v___x_1688_, 0);
v_isSharedCheck_1714_ = !lean_is_exclusive(v___x_1688_);
if (v_isSharedCheck_1714_ == 0)
{
v___x_1709_ = v___x_1688_;
v_isShared_1710_ = v_isSharedCheck_1714_;
goto v_resetjp_1708_;
}
else
{
lean_inc(v_a_1707_);
lean_dec(v___x_1688_);
v___x_1709_ = lean_box(0);
v_isShared_1710_ = v_isSharedCheck_1714_;
goto v_resetjp_1708_;
}
v_resetjp_1708_:
{
lean_object* v___x_1712_; 
if (v_isShared_1710_ == 0)
{
v___x_1712_ = v___x_1709_;
goto v_reusejp_1711_;
}
else
{
lean_object* v_reuseFailAlloc_1713_; 
v_reuseFailAlloc_1713_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1713_, 0, v_a_1707_);
v___x_1712_ = v_reuseFailAlloc_1713_;
goto v_reusejp_1711_;
}
v_reusejp_1711_:
{
return v___x_1712_;
}
}
}
}
}
}
}
else
{
lean_object* v___x_1718_; lean_object* v___x_1720_; 
lean_dec(v_snd_1632_);
lean_dec(v_fst_1586_);
v___x_1718_ = lean_box(0);
if (v_isShared_1635_ == 0)
{
lean_ctor_set(v___x_1634_, 1, v___x_1636_);
lean_ctor_set(v___x_1634_, 0, v___x_1718_);
v___x_1720_ = v___x_1634_;
goto v_reusejp_1719_;
}
else
{
lean_object* v_reuseFailAlloc_1722_; 
v_reuseFailAlloc_1722_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_1722_, 0, v___x_1718_);
lean_ctor_set(v_reuseFailAlloc_1722_, 1, v___x_1636_);
v___x_1720_ = v_reuseFailAlloc_1722_;
goto v_reusejp_1719_;
}
v_reusejp_1719_:
{
v_as_x27_1574_ = v_tail_1579_;
v_b_1575_ = v___x_1720_;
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
LEAN_EXPORT lean_object* lp_semantics_List_forIn_x27_loop___at___00Try_run_spec__3___redArg___boxed(lean_object* v_make_1728_, lean_object* v_derive_1729_, lean_object* v_as_x27_1730_, lean_object* v_b_1731_, lean_object* v___y_1732_){
_start:
{
lean_object* v_res_1733_; 
v_res_1733_ = lp_semantics_List_forIn_x27_loop___at___00Try_run_spec__3___redArg(v_make_1728_, v_derive_1729_, v_as_x27_1730_, v_b_1731_);
lean_dec(v_as_x27_1730_);
return v_res_1733_;
}
}
LEAN_EXPORT lean_object* lp_semantics_Try_run(lean_object* v_make_1737_, lean_object* v_derive_1738_, lean_object* v_processes_1739_){
_start:
{
lean_object* v___x_1741_; lean_object* v___x_1742_; lean_object* v___x_1743_; 
v___x_1741_ = l_List_range(v_processes_1739_);
v___x_1742_ = ((lean_object*)(lp_semantics_Try_run___closed__0));
v___x_1743_ = lp_semantics_List_forIn_x27_loop___at___00Try_run_spec__3___redArg(v_make_1737_, v_derive_1738_, v___x_1741_, v___x_1742_);
lean_dec(v___x_1741_);
if (lean_obj_tag(v___x_1743_) == 0)
{
lean_object* v_a_1744_; lean_object* v___x_1746_; uint8_t v_isShared_1747_; uint8_t v_isSharedCheck_1767_; 
v_a_1744_ = lean_ctor_get(v___x_1743_, 0);
v_isSharedCheck_1767_ = !lean_is_exclusive(v___x_1743_);
if (v_isSharedCheck_1767_ == 0)
{
v___x_1746_ = v___x_1743_;
v_isShared_1747_ = v_isSharedCheck_1767_;
goto v_resetjp_1745_;
}
else
{
lean_inc(v_a_1744_);
lean_dec(v___x_1743_);
v___x_1746_ = lean_box(0);
v_isShared_1747_ = v_isSharedCheck_1767_;
goto v_resetjp_1745_;
}
v_resetjp_1745_:
{
lean_object* v_fst_1748_; 
v_fst_1748_ = lean_ctor_get(v_a_1744_, 0);
if (lean_obj_tag(v_fst_1748_) == 0)
{
lean_object* v_snd_1749_; lean_object* v___x_1751_; uint8_t v_isShared_1752_; uint8_t v_isSharedCheck_1761_; 
v_snd_1749_ = lean_ctor_get(v_a_1744_, 1);
v_isSharedCheck_1761_ = !lean_is_exclusive(v_a_1744_);
if (v_isSharedCheck_1761_ == 0)
{
lean_object* v_unused_1762_; 
v_unused_1762_ = lean_ctor_get(v_a_1744_, 0);
lean_dec(v_unused_1762_);
v___x_1751_ = v_a_1744_;
v_isShared_1752_ = v_isSharedCheck_1761_;
goto v_resetjp_1750_;
}
else
{
lean_inc(v_snd_1749_);
lean_dec(v_a_1744_);
v___x_1751_ = lean_box(0);
v_isShared_1752_ = v_isSharedCheck_1761_;
goto v_resetjp_1750_;
}
v_resetjp_1750_:
{
uint8_t v___x_1753_; lean_object* v___x_1754_; lean_object* v___x_1756_; 
v___x_1753_ = 1;
v___x_1754_ = lean_box(v___x_1753_);
if (v_isShared_1752_ == 0)
{
lean_ctor_set(v___x_1751_, 1, v___x_1754_);
lean_ctor_set(v___x_1751_, 0, v_snd_1749_);
v___x_1756_ = v___x_1751_;
goto v_reusejp_1755_;
}
else
{
lean_object* v_reuseFailAlloc_1760_; 
v_reuseFailAlloc_1760_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_1760_, 0, v_snd_1749_);
lean_ctor_set(v_reuseFailAlloc_1760_, 1, v___x_1754_);
v___x_1756_ = v_reuseFailAlloc_1760_;
goto v_reusejp_1755_;
}
v_reusejp_1755_:
{
lean_object* v___x_1758_; 
if (v_isShared_1747_ == 0)
{
lean_ctor_set(v___x_1746_, 0, v___x_1756_);
v___x_1758_ = v___x_1746_;
goto v_reusejp_1757_;
}
else
{
lean_object* v_reuseFailAlloc_1759_; 
v_reuseFailAlloc_1759_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1759_, 0, v___x_1756_);
v___x_1758_ = v_reuseFailAlloc_1759_;
goto v_reusejp_1757_;
}
v_reusejp_1757_:
{
return v___x_1758_;
}
}
}
}
else
{
lean_object* v_val_1763_; lean_object* v___x_1765_; 
lean_inc_ref(v_fst_1748_);
lean_dec(v_a_1744_);
v_val_1763_ = lean_ctor_get(v_fst_1748_, 0);
lean_inc(v_val_1763_);
lean_dec_ref_known(v_fst_1748_, 1);
if (v_isShared_1747_ == 0)
{
lean_ctor_set(v___x_1746_, 0, v_val_1763_);
v___x_1765_ = v___x_1746_;
goto v_reusejp_1764_;
}
else
{
lean_object* v_reuseFailAlloc_1766_; 
v_reuseFailAlloc_1766_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1766_, 0, v_val_1763_);
v___x_1765_ = v_reuseFailAlloc_1766_;
goto v_reusejp_1764_;
}
v_reusejp_1764_:
{
return v___x_1765_;
}
}
}
}
else
{
lean_object* v_a_1768_; lean_object* v___x_1770_; uint8_t v_isShared_1771_; uint8_t v_isSharedCheck_1775_; 
v_a_1768_ = lean_ctor_get(v___x_1743_, 0);
v_isSharedCheck_1775_ = !lean_is_exclusive(v___x_1743_);
if (v_isSharedCheck_1775_ == 0)
{
v___x_1770_ = v___x_1743_;
v_isShared_1771_ = v_isSharedCheck_1775_;
goto v_resetjp_1769_;
}
else
{
lean_inc(v_a_1768_);
lean_dec(v___x_1743_);
v___x_1770_ = lean_box(0);
v_isShared_1771_ = v_isSharedCheck_1775_;
goto v_resetjp_1769_;
}
v_resetjp_1769_:
{
lean_object* v___x_1773_; 
if (v_isShared_1771_ == 0)
{
v___x_1773_ = v___x_1770_;
goto v_reusejp_1772_;
}
else
{
lean_object* v_reuseFailAlloc_1774_; 
v_reuseFailAlloc_1774_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1774_, 0, v_a_1768_);
v___x_1773_ = v_reuseFailAlloc_1774_;
goto v_reusejp_1772_;
}
v_reusejp_1772_:
{
return v___x_1773_;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_semantics_Try_run___boxed(lean_object* v_make_1776_, lean_object* v_derive_1777_, lean_object* v_processes_1778_, lean_object* v_a_1779_){
_start:
{
lean_object* v_res_1780_; 
v_res_1780_ = lp_semantics_Try_run(v_make_1776_, v_derive_1777_, v_processes_1778_);
return v_res_1780_;
}
}
LEAN_EXPORT lean_object* lp_semantics_List_repr___at___00Try_run_spec__0(lean_object* v_a_1781_, lean_object* v_n_1782_){
_start:
{
lean_object* v___x_1783_; 
v___x_1783_ = lp_semantics_List_repr___at___00Try_run_spec__0___redArg(v_a_1781_);
return v___x_1783_;
}
}
LEAN_EXPORT lean_object* lp_semantics_List_repr___at___00Try_run_spec__0___boxed(lean_object* v_a_1784_, lean_object* v_n_1785_){
_start:
{
lean_object* v_res_1786_; 
v_res_1786_ = lp_semantics_List_repr___at___00Try_run_spec__0(v_a_1784_, v_n_1785_);
lean_dec(v_n_1785_);
return v_res_1786_;
}
}
LEAN_EXPORT lean_object* lp_semantics_List_forIn_x27_loop___at___00Try_run_spec__3(lean_object* v_make_1787_, lean_object* v_derive_1788_, lean_object* v_as_1789_, lean_object* v_as_x27_1790_, lean_object* v_b_1791_, lean_object* v_a_1792_){
_start:
{
lean_object* v___x_1794_; 
v___x_1794_ = lp_semantics_List_forIn_x27_loop___at___00Try_run_spec__3___redArg(v_make_1787_, v_derive_1788_, v_as_x27_1790_, v_b_1791_);
return v___x_1794_;
}
}
LEAN_EXPORT lean_object* lp_semantics_List_forIn_x27_loop___at___00Try_run_spec__3___boxed(lean_object* v_make_1795_, lean_object* v_derive_1796_, lean_object* v_as_1797_, lean_object* v_as_x27_1798_, lean_object* v_b_1799_, lean_object* v_a_1800_, lean_object* v___y_1801_){
_start:
{
lean_object* v_res_1802_; 
v_res_1802_ = lp_semantics_List_forIn_x27_loop___at___00Try_run_spec__3(v_make_1795_, v_derive_1796_, v_as_1797_, v_as_x27_1798_, v_b_1799_, v_a_1800_);
lean_dec(v_as_x27_1798_);
lean_dec(v_as_1797_);
return v_res_1802_;
}
}
static lean_object* _init_lp_semantics_List_forIn_x27_loop___at___00main_spec__0___redArg___closed__2___boxed__const__1(void){
_start:
{
uint32_t v___x_1807_; lean_object* v___x_1808_; 
v___x_1807_ = 1;
v___x_1808_ = lean_box_uint32(v___x_1807_);
return v___x_1808_;
}
}
static lean_object* _init_lp_semantics_List_forIn_x27_loop___at___00main_spec__0___redArg___closed__2(void){
_start:
{
lean_object* v___x_1809_; lean_object* v___x_1810_; 
v___x_1809_ = lp_semantics_List_forIn_x27_loop___at___00main_spec__0___redArg___closed__2___boxed__const__1;
v___x_1810_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_1810_, 0, v___x_1809_);
return v___x_1810_;
}
}
static lean_object* _init_lp_semantics_List_forIn_x27_loop___at___00main_spec__0___redArg___closed__3(void){
_start:
{
lean_object* v___x_1811_; lean_object* v___x_1812_; lean_object* v___x_1813_; 
v___x_1811_ = lean_box(0);
v___x_1812_ = lean_obj_once(&lp_semantics_List_forIn_x27_loop___at___00main_spec__0___redArg___closed__2, &lp_semantics_List_forIn_x27_loop___at___00main_spec__0___redArg___closed__2_once, _init_lp_semantics_List_forIn_x27_loop___at___00main_spec__0___redArg___closed__2);
v___x_1813_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_1813_, 0, v___x_1812_);
lean_ctor_set(v___x_1813_, 1, v___x_1811_);
return v___x_1813_;
}
}
LEAN_EXPORT lean_object* lp_semantics_List_forIn_x27_loop___at___00main_spec__0___redArg(lean_object* v___y_1817_, lean_object* v_as_x27_1818_, lean_object* v_b_1819_){
_start:
{
if (lean_obj_tag(v_as_x27_1818_) == 0)
{
lean_object* v___x_1821_; 
lean_dec(v___y_1817_);
v___x_1821_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_1821_, 0, v_b_1819_);
return v___x_1821_;
}
else
{
lean_object* v_head_1822_; lean_object* v_tail_1823_; lean_object* v_fst_1824_; lean_object* v_snd_1825_; lean_object* v___x_1826_; lean_object* v___x_1827_; lean_object* v___x_1828_; 
lean_dec_ref(v_b_1819_);
v_head_1822_ = lean_ctor_get(v_as_x27_1818_, 0);
v_tail_1823_ = lean_ctor_get(v_as_x27_1818_, 1);
v_fst_1824_ = lean_ctor_get(v_head_1822_, 0);
v_snd_1825_ = lean_ctor_get(v_head_1822_, 1);
v___x_1826_ = ((lean_object*)(lp_semantics_List_forIn_x27_loop___at___00main_spec__0___redArg___closed__0));
v___x_1827_ = ((lean_object*)(lp_semantics_List_forIn_x27_loop___at___00main_spec__0___redArg___closed__1));
lean_inc(v___y_1817_);
lean_inc(v_snd_1825_);
v___x_1828_ = lp_semantics_Try_run(v_snd_1825_, v___x_1827_, v___y_1817_);
if (lean_obj_tag(v___x_1828_) == 0)
{
lean_object* v_a_1829_; lean_object* v___x_1831_; uint8_t v_isShared_1832_; uint8_t v_isSharedCheck_1860_; 
v_a_1829_ = lean_ctor_get(v___x_1828_, 0);
v_isSharedCheck_1860_ = !lean_is_exclusive(v___x_1828_);
if (v_isSharedCheck_1860_ == 0)
{
v___x_1831_ = v___x_1828_;
v_isShared_1832_ = v_isSharedCheck_1860_;
goto v_resetjp_1830_;
}
else
{
lean_inc(v_a_1829_);
lean_dec(v___x_1828_);
v___x_1831_ = lean_box(0);
v_isShared_1832_ = v_isSharedCheck_1860_;
goto v_resetjp_1830_;
}
v_resetjp_1830_:
{
lean_object* v_snd_1833_; uint8_t v___x_1834_; 
v_snd_1833_ = lean_ctor_get(v_a_1829_, 1);
v___x_1834_ = lean_unbox(v_snd_1833_);
if (v___x_1834_ == 0)
{
lean_object* v___x_1835_; lean_object* v___x_1837_; 
lean_dec(v_a_1829_);
lean_dec(v___y_1817_);
v___x_1835_ = lean_obj_once(&lp_semantics_List_forIn_x27_loop___at___00main_spec__0___redArg___closed__3, &lp_semantics_List_forIn_x27_loop___at___00main_spec__0___redArg___closed__3_once, _init_lp_semantics_List_forIn_x27_loop___at___00main_spec__0___redArg___closed__3);
if (v_isShared_1832_ == 0)
{
lean_ctor_set(v___x_1831_, 0, v___x_1835_);
v___x_1837_ = v___x_1831_;
goto v_reusejp_1836_;
}
else
{
lean_object* v_reuseFailAlloc_1838_; 
v_reuseFailAlloc_1838_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1838_, 0, v___x_1835_);
v___x_1837_ = v_reuseFailAlloc_1838_;
goto v_reusejp_1836_;
}
v_reusejp_1836_:
{
return v___x_1837_;
}
}
else
{
lean_object* v_fst_1839_; lean_object* v___x_1840_; lean_object* v___x_1841_; lean_object* v___x_1842_; lean_object* v___x_1843_; lean_object* v___x_1844_; lean_object* v___x_1845_; lean_object* v___x_1846_; lean_object* v___x_1847_; lean_object* v___x_1848_; lean_object* v___x_1849_; lean_object* v___x_1850_; 
lean_del_object(v___x_1831_);
v_fst_1839_ = lean_ctor_get(v_a_1829_, 0);
lean_inc(v_fst_1839_);
lean_dec(v_a_1829_);
lean_inc(v___y_1817_);
v___x_1840_ = l_Nat_reprFast(v___y_1817_);
v___x_1841_ = ((lean_object*)(lp_semantics_List_forIn_x27_loop___at___00main_spec__0___redArg___closed__4));
v___x_1842_ = lean_string_append(v___x_1840_, v___x_1841_);
v___x_1843_ = lean_string_append(v___x_1842_, v_fst_1824_);
v___x_1844_ = ((lean_object*)(lp_semantics_List_forIn_x27_loop___at___00main_spec__0___redArg___closed__5));
v___x_1845_ = lean_string_append(v___x_1843_, v___x_1844_);
v___x_1846_ = l_Nat_reprFast(v_fst_1839_);
v___x_1847_ = lean_string_append(v___x_1845_, v___x_1846_);
lean_dec_ref(v___x_1846_);
v___x_1848_ = ((lean_object*)(lp_semantics_List_forIn_x27_loop___at___00main_spec__0___redArg___closed__6));
v___x_1849_ = lean_string_append(v___x_1847_, v___x_1848_);
v___x_1850_ = lp_semantics_IO_println___at___00Try_run_spec__1(v___x_1849_);
if (lean_obj_tag(v___x_1850_) == 0)
{
lean_dec_ref_known(v___x_1850_, 1);
v_as_x27_1818_ = v_tail_1823_;
v_b_1819_ = v___x_1826_;
goto _start;
}
else
{
lean_object* v_a_1852_; lean_object* v___x_1854_; uint8_t v_isShared_1855_; uint8_t v_isSharedCheck_1859_; 
lean_dec(v___y_1817_);
v_a_1852_ = lean_ctor_get(v___x_1850_, 0);
v_isSharedCheck_1859_ = !lean_is_exclusive(v___x_1850_);
if (v_isSharedCheck_1859_ == 0)
{
v___x_1854_ = v___x_1850_;
v_isShared_1855_ = v_isSharedCheck_1859_;
goto v_resetjp_1853_;
}
else
{
lean_inc(v_a_1852_);
lean_dec(v___x_1850_);
v___x_1854_ = lean_box(0);
v_isShared_1855_ = v_isSharedCheck_1859_;
goto v_resetjp_1853_;
}
v_resetjp_1853_:
{
lean_object* v___x_1857_; 
if (v_isShared_1855_ == 0)
{
v___x_1857_ = v___x_1854_;
goto v_reusejp_1856_;
}
else
{
lean_object* v_reuseFailAlloc_1858_; 
v_reuseFailAlloc_1858_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1858_, 0, v_a_1852_);
v___x_1857_ = v_reuseFailAlloc_1858_;
goto v_reusejp_1856_;
}
v_reusejp_1856_:
{
return v___x_1857_;
}
}
}
}
}
}
else
{
lean_object* v_a_1861_; lean_object* v___x_1863_; uint8_t v_isShared_1864_; uint8_t v_isSharedCheck_1868_; 
lean_dec(v___y_1817_);
v_a_1861_ = lean_ctor_get(v___x_1828_, 0);
v_isSharedCheck_1868_ = !lean_is_exclusive(v___x_1828_);
if (v_isSharedCheck_1868_ == 0)
{
v___x_1863_ = v___x_1828_;
v_isShared_1864_ = v_isSharedCheck_1868_;
goto v_resetjp_1862_;
}
else
{
lean_inc(v_a_1861_);
lean_dec(v___x_1828_);
v___x_1863_ = lean_box(0);
v_isShared_1864_ = v_isSharedCheck_1868_;
goto v_resetjp_1862_;
}
v_resetjp_1862_:
{
lean_object* v___x_1866_; 
if (v_isShared_1864_ == 0)
{
v___x_1866_ = v___x_1863_;
goto v_reusejp_1865_;
}
else
{
lean_object* v_reuseFailAlloc_1867_; 
v_reuseFailAlloc_1867_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1867_, 0, v_a_1861_);
v___x_1866_ = v_reuseFailAlloc_1867_;
goto v_reusejp_1865_;
}
v_reusejp_1865_:
{
return v___x_1866_;
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_semantics_List_forIn_x27_loop___at___00main_spec__0___redArg___boxed(lean_object* v___y_1869_, lean_object* v_as_x27_1870_, lean_object* v_b_1871_, lean_object* v___y_1872_){
_start:
{
lean_object* v_res_1873_; 
v_res_1873_ = lp_semantics_List_forIn_x27_loop___at___00main_spec__0___redArg(v___y_1869_, v_as_x27_1870_, v_b_1871_);
lean_dec(v_as_x27_1870_);
return v_res_1873_;
}
}
LEAN_EXPORT lean_object* lp_semantics_List_forIn_x27_loop___at___00main_spec__2___redArg(lean_object* v_as_x27_1876_, lean_object* v_b_1877_){
_start:
{
if (lean_obj_tag(v_as_x27_1876_) == 0)
{
lean_object* v___x_1879_; 
v___x_1879_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_1879_, 0, v_b_1877_);
return v___x_1879_;
}
else
{
lean_object* v_head_1880_; lean_object* v_snd_1881_; lean_object* v_tail_1882_; lean_object* v_fst_1883_; lean_object* v_fst_1884_; lean_object* v_snd_1885_; lean_object* v___x_1886_; lean_object* v_snd_1887_; 
lean_dec_ref(v_b_1877_);
v_head_1880_ = lean_ctor_get(v_as_x27_1876_, 0);
v_snd_1881_ = lean_ctor_get(v_head_1880_, 1);
v_tail_1882_ = lean_ctor_get(v_as_x27_1876_, 1);
v_fst_1883_ = lean_ctor_get(v_head_1880_, 0);
v_fst_1884_ = lean_ctor_get(v_snd_1881_, 0);
v_snd_1885_ = lean_ctor_get(v_snd_1881_, 1);
lean_inc(v_snd_1885_);
lean_inc(v_fst_1884_);
v___x_1886_ = lp_semantics_Try_check(v_fst_1884_, v_snd_1885_);
v_snd_1887_ = lean_ctor_get(v___x_1886_, 1);
lean_inc(v_snd_1887_);
lean_dec_ref(v___x_1886_);
if (lean_obj_tag(v_snd_1887_) == 0)
{
lean_object* v___x_1888_; lean_object* v___x_1889_; lean_object* v___x_1890_; lean_object* v___x_1891_; lean_object* v___x_1892_; 
v___x_1888_ = ((lean_object*)(lp_semantics_List_forIn_x27_loop___at___00main_spec__2___redArg___closed__0));
v___x_1889_ = lean_string_append(v___x_1888_, v_fst_1883_);
v___x_1890_ = ((lean_object*)(lp_semantics_List_forIn_x27_loop___at___00main_spec__2___redArg___closed__1));
v___x_1891_ = lean_string_append(v___x_1889_, v___x_1890_);
v___x_1892_ = lp_semantics_IO_println___at___00Try_run_spec__1(v___x_1891_);
if (lean_obj_tag(v___x_1892_) == 0)
{
lean_object* v___x_1894_; uint8_t v_isShared_1895_; uint8_t v_isSharedCheck_1900_; 
v_isSharedCheck_1900_ = !lean_is_exclusive(v___x_1892_);
if (v_isSharedCheck_1900_ == 0)
{
lean_object* v_unused_1901_; 
v_unused_1901_ = lean_ctor_get(v___x_1892_, 0);
lean_dec(v_unused_1901_);
v___x_1894_ = v___x_1892_;
v_isShared_1895_ = v_isSharedCheck_1900_;
goto v_resetjp_1893_;
}
else
{
lean_dec(v___x_1892_);
v___x_1894_ = lean_box(0);
v_isShared_1895_ = v_isSharedCheck_1900_;
goto v_resetjp_1893_;
}
v_resetjp_1893_:
{
lean_object* v___x_1896_; lean_object* v___x_1898_; 
v___x_1896_ = lean_obj_once(&lp_semantics_List_forIn_x27_loop___at___00main_spec__0___redArg___closed__3, &lp_semantics_List_forIn_x27_loop___at___00main_spec__0___redArg___closed__3_once, _init_lp_semantics_List_forIn_x27_loop___at___00main_spec__0___redArg___closed__3);
if (v_isShared_1895_ == 0)
{
lean_ctor_set(v___x_1894_, 0, v___x_1896_);
v___x_1898_ = v___x_1894_;
goto v_reusejp_1897_;
}
else
{
lean_object* v_reuseFailAlloc_1899_; 
v_reuseFailAlloc_1899_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1899_, 0, v___x_1896_);
v___x_1898_ = v_reuseFailAlloc_1899_;
goto v_reusejp_1897_;
}
v_reusejp_1897_:
{
return v___x_1898_;
}
}
}
else
{
lean_object* v_a_1902_; lean_object* v___x_1904_; uint8_t v_isShared_1905_; uint8_t v_isSharedCheck_1909_; 
v_a_1902_ = lean_ctor_get(v___x_1892_, 0);
v_isSharedCheck_1909_ = !lean_is_exclusive(v___x_1892_);
if (v_isSharedCheck_1909_ == 0)
{
v___x_1904_ = v___x_1892_;
v_isShared_1905_ = v_isSharedCheck_1909_;
goto v_resetjp_1903_;
}
else
{
lean_inc(v_a_1902_);
lean_dec(v___x_1892_);
v___x_1904_ = lean_box(0);
v_isShared_1905_ = v_isSharedCheck_1909_;
goto v_resetjp_1903_;
}
v_resetjp_1903_:
{
lean_object* v___x_1907_; 
if (v_isShared_1905_ == 0)
{
v___x_1907_ = v___x_1904_;
goto v_reusejp_1906_;
}
else
{
lean_object* v_reuseFailAlloc_1908_; 
v_reuseFailAlloc_1908_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1908_, 0, v_a_1902_);
v___x_1907_ = v_reuseFailAlloc_1908_;
goto v_reusejp_1906_;
}
v_reusejp_1906_:
{
return v___x_1907_;
}
}
}
}
else
{
lean_object* v___x_1910_; 
lean_dec_ref_known(v_snd_1887_, 1);
v___x_1910_ = ((lean_object*)(lp_semantics_List_forIn_x27_loop___at___00main_spec__0___redArg___closed__0));
v_as_x27_1876_ = v_tail_1882_;
v_b_1877_ = v___x_1910_;
goto _start;
}
}
}
}
LEAN_EXPORT lean_object* lp_semantics_List_forIn_x27_loop___at___00main_spec__2___redArg___boxed(lean_object* v_as_x27_1912_, lean_object* v_b_1913_, lean_object* v___y_1914_){
_start:
{
lean_object* v_res_1915_; 
v_res_1915_ = lp_semantics_List_forIn_x27_loop___at___00main_spec__2___redArg(v_as_x27_1912_, v_b_1913_);
lean_dec(v_as_x27_1912_);
return v_res_1915_;
}
}
LEAN_EXPORT lean_object* lp_semantics_List_forIn_x27_loop___at___00main_spec__1___redArg(lean_object* v_as_x27_1917_, lean_object* v_b_1918_){
_start:
{
if (lean_obj_tag(v_as_x27_1917_) == 0)
{
lean_object* v___x_1920_; 
v___x_1920_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_1920_, 0, v_b_1918_);
return v___x_1920_;
}
else
{
lean_object* v_head_1921_; lean_object* v_tail_1922_; uint8_t v___x_1948_; 
lean_dec_ref(v_b_1918_);
v_head_1921_ = lean_ctor_get(v_as_x27_1917_, 0);
v_tail_1922_ = lean_ctor_get(v_as_x27_1917_, 1);
lean_inc(v_head_1921_);
v___x_1948_ = lp_semantics_PS_wellFormed(v_head_1921_);
if (v___x_1948_ == 0)
{
goto v___jp_1923_;
}
else
{
lean_object* v___x_1949_; lean_object* v___x_1950_; lean_object* v_snd_1951_; 
v___x_1949_ = ((lean_object*)(lp_semantics_List_forIn_x27_loop___at___00main_spec__0___redArg___closed__1));
lean_inc(v_head_1921_);
v___x_1950_ = lp_semantics_Try_check(v___x_1949_, v_head_1921_);
v_snd_1951_ = lean_ctor_get(v___x_1950_, 1);
lean_inc(v_snd_1951_);
lean_dec_ref(v___x_1950_);
if (lean_obj_tag(v_snd_1951_) == 0)
{
lean_object* v___x_1952_; 
v___x_1952_ = ((lean_object*)(lp_semantics_List_forIn_x27_loop___at___00main_spec__0___redArg___closed__0));
v_as_x27_1917_ = v_tail_1922_;
v_b_1918_ = v___x_1952_;
goto _start;
}
else
{
lean_dec_ref_known(v_snd_1951_, 1);
goto v___jp_1923_;
}
}
v___jp_1923_:
{
lean_object* v___x_1924_; lean_object* v___x_1925_; lean_object* v___x_1926_; lean_object* v___x_1927_; lean_object* v___x_1928_; lean_object* v___x_1929_; lean_object* v___x_1930_; 
v___x_1924_ = ((lean_object*)(lp_semantics_List_forIn_x27_loop___at___00main_spec__1___redArg___closed__0));
v___x_1925_ = lean_unsigned_to_nat(0u);
lean_inc(v_head_1921_);
v___x_1926_ = lp_semantics_List_repr___at___00Try_run_spec__0___redArg(v_head_1921_);
v___x_1927_ = lean_unsigned_to_nat(120u);
v___x_1928_ = l_Std_Format_pretty(v___x_1926_, v___x_1927_, v___x_1925_, v___x_1925_);
v___x_1929_ = lean_string_append(v___x_1924_, v___x_1928_);
lean_dec_ref(v___x_1928_);
v___x_1930_ = lp_semantics_IO_println___at___00Try_run_spec__1(v___x_1929_);
if (lean_obj_tag(v___x_1930_) == 0)
{
lean_object* v___x_1932_; uint8_t v_isShared_1933_; uint8_t v_isSharedCheck_1938_; 
v_isSharedCheck_1938_ = !lean_is_exclusive(v___x_1930_);
if (v_isSharedCheck_1938_ == 0)
{
lean_object* v_unused_1939_; 
v_unused_1939_ = lean_ctor_get(v___x_1930_, 0);
lean_dec(v_unused_1939_);
v___x_1932_ = v___x_1930_;
v_isShared_1933_ = v_isSharedCheck_1938_;
goto v_resetjp_1931_;
}
else
{
lean_dec(v___x_1930_);
v___x_1932_ = lean_box(0);
v_isShared_1933_ = v_isSharedCheck_1938_;
goto v_resetjp_1931_;
}
v_resetjp_1931_:
{
lean_object* v___x_1934_; lean_object* v___x_1936_; 
v___x_1934_ = lean_obj_once(&lp_semantics_List_forIn_x27_loop___at___00main_spec__0___redArg___closed__3, &lp_semantics_List_forIn_x27_loop___at___00main_spec__0___redArg___closed__3_once, _init_lp_semantics_List_forIn_x27_loop___at___00main_spec__0___redArg___closed__3);
if (v_isShared_1933_ == 0)
{
lean_ctor_set(v___x_1932_, 0, v___x_1934_);
v___x_1936_ = v___x_1932_;
goto v_reusejp_1935_;
}
else
{
lean_object* v_reuseFailAlloc_1937_; 
v_reuseFailAlloc_1937_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1937_, 0, v___x_1934_);
v___x_1936_ = v_reuseFailAlloc_1937_;
goto v_reusejp_1935_;
}
v_reusejp_1935_:
{
return v___x_1936_;
}
}
}
else
{
lean_object* v_a_1940_; lean_object* v___x_1942_; uint8_t v_isShared_1943_; uint8_t v_isSharedCheck_1947_; 
v_a_1940_ = lean_ctor_get(v___x_1930_, 0);
v_isSharedCheck_1947_ = !lean_is_exclusive(v___x_1930_);
if (v_isSharedCheck_1947_ == 0)
{
v___x_1942_ = v___x_1930_;
v_isShared_1943_ = v_isSharedCheck_1947_;
goto v_resetjp_1941_;
}
else
{
lean_inc(v_a_1940_);
lean_dec(v___x_1930_);
v___x_1942_ = lean_box(0);
v_isShared_1943_ = v_isSharedCheck_1947_;
goto v_resetjp_1941_;
}
v_resetjp_1941_:
{
lean_object* v___x_1945_; 
if (v_isShared_1943_ == 0)
{
v___x_1945_ = v___x_1942_;
goto v_reusejp_1944_;
}
else
{
lean_object* v_reuseFailAlloc_1946_; 
v_reuseFailAlloc_1946_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1946_, 0, v_a_1940_);
v___x_1945_ = v_reuseFailAlloc_1946_;
goto v_reusejp_1944_;
}
v_reusejp_1944_:
{
return v___x_1945_;
}
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_semantics_List_forIn_x27_loop___at___00main_spec__1___redArg___boxed(lean_object* v_as_x27_1954_, lean_object* v_b_1955_, lean_object* v___y_1956_){
_start:
{
lean_object* v_res_1957_; 
v_res_1957_ = lp_semantics_List_forIn_x27_loop___at___00main_spec__1___redArg(v_as_x27_1954_, v_b_1955_);
lean_dec(v_as_x27_1954_);
return v_res_1957_;
}
}
static lean_object* _init_lp_semantics_main___closed__8(void){
_start:
{
lean_object* v___x_1974_; lean_object* v___x_1975_; lean_object* v___x_1976_; 
v___x_1974_ = lean_box(0);
v___x_1975_ = lp_semantics_Try_giveBack;
v___x_1976_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_1976_, 0, v___x_1975_);
lean_ctor_set(v___x_1976_, 1, v___x_1974_);
return v___x_1976_;
}
}
static lean_object* _init_lp_semantics_main___closed__9(void){
_start:
{
lean_object* v___x_1977_; lean_object* v___x_1978_; lean_object* v___x_1979_; 
v___x_1977_ = lean_obj_once(&lp_semantics_main___closed__8, &lp_semantics_main___closed__8_once, _init_lp_semantics_main___closed__8);
v___x_1978_ = ((lean_object*)(lp_semantics_Try_takePlace));
v___x_1979_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_1979_, 0, v___x_1978_);
lean_ctor_set(v___x_1979_, 1, v___x_1977_);
return v___x_1979_;
}
}
static lean_object* _init_lp_semantics_main___closed__16(void){
_start:
{
lean_object* v___x_1990_; lean_object* v___x_1991_; lean_object* v___x_1992_; 
v___x_1990_ = lp_semantics_Try_giveBack;
v___x_1991_ = ((lean_object*)(lp_semantics_main___closed__15));
v___x_1992_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_1992_, 0, v___x_1991_);
lean_ctor_set(v___x_1992_, 1, v___x_1990_);
return v___x_1992_;
}
}
static lean_object* _init_lp_semantics_main___closed__17(void){
_start:
{
lean_object* v___x_1993_; lean_object* v___x_1994_; lean_object* v___x_1995_; 
v___x_1993_ = lean_obj_once(&lp_semantics_main___closed__16, &lp_semantics_main___closed__16_once, _init_lp_semantics_main___closed__16);
v___x_1994_ = ((lean_object*)(lp_semantics_main___closed__14));
v___x_1995_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_1995_, 0, v___x_1994_);
lean_ctor_set(v___x_1995_, 1, v___x_1993_);
return v___x_1995_;
}
}
static lean_object* _init_lp_semantics_main___closed__20(void){
_start:
{
lean_object* v___x_1998_; lean_object* v___x_1999_; lean_object* v___x_2000_; 
v___x_1998_ = lp_semantics_Try_giveBack;
v___x_1999_ = ((lean_object*)(lp_semantics_main___closed__19));
v___x_2000_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_2000_, 0, v___x_1999_);
lean_ctor_set(v___x_2000_, 1, v___x_1998_);
return v___x_2000_;
}
}
static lean_object* _init_lp_semantics_main___closed__21(void){
_start:
{
lean_object* v___x_2001_; lean_object* v___x_2002_; lean_object* v___x_2003_; 
v___x_2001_ = lean_obj_once(&lp_semantics_main___closed__20, &lp_semantics_main___closed__20_once, _init_lp_semantics_main___closed__20);
v___x_2002_ = ((lean_object*)(lp_semantics_main___closed__18));
v___x_2003_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_2003_, 0, v___x_2002_);
lean_ctor_set(v___x_2003_, 1, v___x_2001_);
return v___x_2003_;
}
}
static lean_object* _init_lp_semantics_main___closed__22(void){
_start:
{
lean_object* v___x_2004_; lean_object* v___x_2005_; lean_object* v___x_2006_; 
v___x_2004_ = lean_box(0);
v___x_2005_ = lean_obj_once(&lp_semantics_main___closed__21, &lp_semantics_main___closed__21_once, _init_lp_semantics_main___closed__21);
v___x_2006_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_2006_, 0, v___x_2005_);
lean_ctor_set(v___x_2006_, 1, v___x_2004_);
return v___x_2006_;
}
}
static lean_object* _init_lp_semantics_main___closed__23(void){
_start:
{
lean_object* v___x_2007_; lean_object* v___x_2008_; lean_object* v___x_2009_; 
v___x_2007_ = lean_obj_once(&lp_semantics_main___closed__22, &lp_semantics_main___closed__22_once, _init_lp_semantics_main___closed__22);
v___x_2008_ = lean_obj_once(&lp_semantics_main___closed__17, &lp_semantics_main___closed__17_once, _init_lp_semantics_main___closed__17);
v___x_2009_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_2009_, 0, v___x_2008_);
lean_ctor_set(v___x_2009_, 1, v___x_2007_);
return v___x_2009_;
}
}
static lean_object* _init_lp_semantics_main___closed__24(void){
_start:
{
lean_object* v___x_2010_; lean_object* v___x_2011_; lean_object* v___x_2012_; 
v___x_2010_ = lean_obj_once(&lp_semantics_main___closed__23, &lp_semantics_main___closed__23_once, _init_lp_semantics_main___closed__23);
v___x_2011_ = ((lean_object*)(lp_semantics_main___closed__13));
v___x_2012_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_2012_, 0, v___x_2011_);
lean_ctor_set(v___x_2012_, 1, v___x_2010_);
return v___x_2012_;
}
}
static lean_object* _init_lp_semantics_main___boxed__const__1(void){
_start:
{
uint32_t v___x_2014_; lean_object* v___x_2015_; 
v___x_2014_ = 0;
v___x_2015_ = lean_box_uint32(v___x_2014_);
return v___x_2015_;
}
}
LEAN_EXPORT lean_object* _lean_main(lean_object* v_args_2016_){
_start:
{
lean_object* v___y_2019_; lean_object* v___x_2102_; 
v___x_2102_ = l_List_head_x3f___redArg(v_args_2016_);
lean_dec(v_args_2016_);
if (lean_obj_tag(v___x_2102_) == 0)
{
goto v___jp_2100_;
}
else
{
lean_object* v_val_2103_; lean_object* v___x_2104_; lean_object* v___x_2105_; lean_object* v___x_2106_; lean_object* v___x_2107_; 
v_val_2103_ = lean_ctor_get(v___x_2102_, 0);
lean_inc(v_val_2103_);
lean_dec_ref_known(v___x_2102_, 1);
v___x_2104_ = lean_unsigned_to_nat(0u);
v___x_2105_ = lean_string_utf8_byte_size(v_val_2103_);
v___x_2106_ = lean_alloc_ctor(0, 3, 0);
lean_ctor_set(v___x_2106_, 0, v_val_2103_);
lean_ctor_set(v___x_2106_, 1, v___x_2104_);
lean_ctor_set(v___x_2106_, 2, v___x_2105_);
v___x_2107_ = l_String_Slice_toNat_x3f(v___x_2106_);
lean_dec_ref_known(v___x_2106_, 3);
if (lean_obj_tag(v___x_2107_) == 0)
{
goto v___jp_2100_;
}
else
{
lean_object* v_val_2108_; 
v_val_2108_ = lean_ctor_get(v___x_2107_, 0);
lean_inc(v_val_2108_);
lean_dec_ref_known(v___x_2107_, 1);
v___y_2019_ = v_val_2108_;
goto v___jp_2018_;
}
}
v___jp_2018_:
{
lean_object* v___x_2020_; lean_object* v___x_2021_; lean_object* v___x_2022_; 
v___x_2020_ = ((lean_object*)(lp_semantics_main___closed__7));
v___x_2021_ = ((lean_object*)(lp_semantics_List_forIn_x27_loop___at___00main_spec__0___redArg___closed__0));
v___x_2022_ = lp_semantics_List_forIn_x27_loop___at___00main_spec__0___redArg(v___y_2019_, v___x_2020_, v___x_2021_);
if (lean_obj_tag(v___x_2022_) == 0)
{
lean_object* v_a_2023_; lean_object* v___x_2025_; uint8_t v_isShared_2026_; uint8_t v_isSharedCheck_2091_; 
v_a_2023_ = lean_ctor_get(v___x_2022_, 0);
v_isSharedCheck_2091_ = !lean_is_exclusive(v___x_2022_);
if (v_isSharedCheck_2091_ == 0)
{
v___x_2025_ = v___x_2022_;
v_isShared_2026_ = v_isSharedCheck_2091_;
goto v_resetjp_2024_;
}
else
{
lean_inc(v_a_2023_);
lean_dec(v___x_2022_);
v___x_2025_ = lean_box(0);
v_isShared_2026_ = v_isSharedCheck_2091_;
goto v_resetjp_2024_;
}
v_resetjp_2024_:
{
lean_object* v_fst_2027_; 
v_fst_2027_ = lean_ctor_get(v_a_2023_, 0);
lean_inc(v_fst_2027_);
lean_dec(v_a_2023_);
if (lean_obj_tag(v_fst_2027_) == 0)
{
lean_object* v___x_2028_; lean_object* v___x_2029_; 
lean_del_object(v___x_2025_);
v___x_2028_ = lean_obj_once(&lp_semantics_main___closed__9, &lp_semantics_main___closed__9_once, _init_lp_semantics_main___closed__9);
v___x_2029_ = lp_semantics_List_forIn_x27_loop___at___00main_spec__1___redArg(v___x_2028_, v___x_2021_);
if (lean_obj_tag(v___x_2029_) == 0)
{
lean_object* v_a_2030_; lean_object* v___x_2032_; uint8_t v_isShared_2033_; uint8_t v_isSharedCheck_2078_; 
v_a_2030_ = lean_ctor_get(v___x_2029_, 0);
v_isSharedCheck_2078_ = !lean_is_exclusive(v___x_2029_);
if (v_isSharedCheck_2078_ == 0)
{
v___x_2032_ = v___x_2029_;
v_isShared_2033_ = v_isSharedCheck_2078_;
goto v_resetjp_2031_;
}
else
{
lean_inc(v_a_2030_);
lean_dec(v___x_2029_);
v___x_2032_ = lean_box(0);
v_isShared_2033_ = v_isSharedCheck_2078_;
goto v_resetjp_2031_;
}
v_resetjp_2031_:
{
lean_object* v_fst_2034_; 
v_fst_2034_ = lean_ctor_get(v_a_2030_, 0);
lean_inc(v_fst_2034_);
lean_dec(v_a_2030_);
if (lean_obj_tag(v_fst_2034_) == 0)
{
lean_object* v___x_2035_; lean_object* v___x_2036_; 
lean_del_object(v___x_2032_);
v___x_2035_ = lean_obj_once(&lp_semantics_main___closed__24, &lp_semantics_main___closed__24_once, _init_lp_semantics_main___closed__24);
v___x_2036_ = lp_semantics_List_forIn_x27_loop___at___00main_spec__2___redArg(v___x_2035_, v___x_2021_);
if (lean_obj_tag(v___x_2036_) == 0)
{
lean_object* v_a_2037_; lean_object* v___x_2039_; uint8_t v_isShared_2040_; uint8_t v_isSharedCheck_2065_; 
v_a_2037_ = lean_ctor_get(v___x_2036_, 0);
v_isSharedCheck_2065_ = !lean_is_exclusive(v___x_2036_);
if (v_isSharedCheck_2065_ == 0)
{
v___x_2039_ = v___x_2036_;
v_isShared_2040_ = v_isSharedCheck_2065_;
goto v_resetjp_2038_;
}
else
{
lean_inc(v_a_2037_);
lean_dec(v___x_2036_);
v___x_2039_ = lean_box(0);
v_isShared_2040_ = v_isSharedCheck_2065_;
goto v_resetjp_2038_;
}
v_resetjp_2038_:
{
lean_object* v_fst_2041_; 
v_fst_2041_ = lean_ctor_get(v_a_2037_, 0);
lean_inc(v_fst_2041_);
lean_dec(v_a_2037_);
if (lean_obj_tag(v_fst_2041_) == 0)
{
lean_object* v___x_2042_; lean_object* v___x_2043_; 
lean_del_object(v___x_2039_);
v___x_2042_ = ((lean_object*)(lp_semantics_main___closed__25));
v___x_2043_ = lp_semantics_IO_println___at___00Try_run_spec__1(v___x_2042_);
if (lean_obj_tag(v___x_2043_) == 0)
{
lean_object* v___x_2045_; uint8_t v_isShared_2046_; uint8_t v_isSharedCheck_2051_; 
v_isSharedCheck_2051_ = !lean_is_exclusive(v___x_2043_);
if (v_isSharedCheck_2051_ == 0)
{
lean_object* v_unused_2052_; 
v_unused_2052_ = lean_ctor_get(v___x_2043_, 0);
lean_dec(v_unused_2052_);
v___x_2045_ = v___x_2043_;
v_isShared_2046_ = v_isSharedCheck_2051_;
goto v_resetjp_2044_;
}
else
{
lean_dec(v___x_2043_);
v___x_2045_ = lean_box(0);
v_isShared_2046_ = v_isSharedCheck_2051_;
goto v_resetjp_2044_;
}
v_resetjp_2044_:
{
lean_object* v___x_2047_; lean_object* v___x_2049_; 
v___x_2047_ = lp_semantics_main___boxed__const__1;
if (v_isShared_2046_ == 0)
{
lean_ctor_set(v___x_2045_, 0, v___x_2047_);
v___x_2049_ = v___x_2045_;
goto v_reusejp_2048_;
}
else
{
lean_object* v_reuseFailAlloc_2050_; 
v_reuseFailAlloc_2050_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_2050_, 0, v___x_2047_);
v___x_2049_ = v_reuseFailAlloc_2050_;
goto v_reusejp_2048_;
}
v_reusejp_2048_:
{
return v___x_2049_;
}
}
}
else
{
lean_object* v_a_2053_; lean_object* v___x_2055_; uint8_t v_isShared_2056_; uint8_t v_isSharedCheck_2060_; 
v_a_2053_ = lean_ctor_get(v___x_2043_, 0);
v_isSharedCheck_2060_ = !lean_is_exclusive(v___x_2043_);
if (v_isSharedCheck_2060_ == 0)
{
v___x_2055_ = v___x_2043_;
v_isShared_2056_ = v_isSharedCheck_2060_;
goto v_resetjp_2054_;
}
else
{
lean_inc(v_a_2053_);
lean_dec(v___x_2043_);
v___x_2055_ = lean_box(0);
v_isShared_2056_ = v_isSharedCheck_2060_;
goto v_resetjp_2054_;
}
v_resetjp_2054_:
{
lean_object* v___x_2058_; 
if (v_isShared_2056_ == 0)
{
v___x_2058_ = v___x_2055_;
goto v_reusejp_2057_;
}
else
{
lean_object* v_reuseFailAlloc_2059_; 
v_reuseFailAlloc_2059_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_2059_, 0, v_a_2053_);
v___x_2058_ = v_reuseFailAlloc_2059_;
goto v_reusejp_2057_;
}
v_reusejp_2057_:
{
return v___x_2058_;
}
}
}
}
else
{
lean_object* v_val_2061_; lean_object* v___x_2063_; 
v_val_2061_ = lean_ctor_get(v_fst_2041_, 0);
lean_inc(v_val_2061_);
lean_dec_ref_known(v_fst_2041_, 1);
if (v_isShared_2040_ == 0)
{
lean_ctor_set(v___x_2039_, 0, v_val_2061_);
v___x_2063_ = v___x_2039_;
goto v_reusejp_2062_;
}
else
{
lean_object* v_reuseFailAlloc_2064_; 
v_reuseFailAlloc_2064_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_2064_, 0, v_val_2061_);
v___x_2063_ = v_reuseFailAlloc_2064_;
goto v_reusejp_2062_;
}
v_reusejp_2062_:
{
return v___x_2063_;
}
}
}
}
else
{
lean_object* v_a_2066_; lean_object* v___x_2068_; uint8_t v_isShared_2069_; uint8_t v_isSharedCheck_2073_; 
v_a_2066_ = lean_ctor_get(v___x_2036_, 0);
v_isSharedCheck_2073_ = !lean_is_exclusive(v___x_2036_);
if (v_isSharedCheck_2073_ == 0)
{
v___x_2068_ = v___x_2036_;
v_isShared_2069_ = v_isSharedCheck_2073_;
goto v_resetjp_2067_;
}
else
{
lean_inc(v_a_2066_);
lean_dec(v___x_2036_);
v___x_2068_ = lean_box(0);
v_isShared_2069_ = v_isSharedCheck_2073_;
goto v_resetjp_2067_;
}
v_resetjp_2067_:
{
lean_object* v___x_2071_; 
if (v_isShared_2069_ == 0)
{
v___x_2071_ = v___x_2068_;
goto v_reusejp_2070_;
}
else
{
lean_object* v_reuseFailAlloc_2072_; 
v_reuseFailAlloc_2072_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_2072_, 0, v_a_2066_);
v___x_2071_ = v_reuseFailAlloc_2072_;
goto v_reusejp_2070_;
}
v_reusejp_2070_:
{
return v___x_2071_;
}
}
}
}
else
{
lean_object* v_val_2074_; lean_object* v___x_2076_; 
v_val_2074_ = lean_ctor_get(v_fst_2034_, 0);
lean_inc(v_val_2074_);
lean_dec_ref_known(v_fst_2034_, 1);
if (v_isShared_2033_ == 0)
{
lean_ctor_set(v___x_2032_, 0, v_val_2074_);
v___x_2076_ = v___x_2032_;
goto v_reusejp_2075_;
}
else
{
lean_object* v_reuseFailAlloc_2077_; 
v_reuseFailAlloc_2077_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_2077_, 0, v_val_2074_);
v___x_2076_ = v_reuseFailAlloc_2077_;
goto v_reusejp_2075_;
}
v_reusejp_2075_:
{
return v___x_2076_;
}
}
}
}
else
{
lean_object* v_a_2079_; lean_object* v___x_2081_; uint8_t v_isShared_2082_; uint8_t v_isSharedCheck_2086_; 
v_a_2079_ = lean_ctor_get(v___x_2029_, 0);
v_isSharedCheck_2086_ = !lean_is_exclusive(v___x_2029_);
if (v_isSharedCheck_2086_ == 0)
{
v___x_2081_ = v___x_2029_;
v_isShared_2082_ = v_isSharedCheck_2086_;
goto v_resetjp_2080_;
}
else
{
lean_inc(v_a_2079_);
lean_dec(v___x_2029_);
v___x_2081_ = lean_box(0);
v_isShared_2082_ = v_isSharedCheck_2086_;
goto v_resetjp_2080_;
}
v_resetjp_2080_:
{
lean_object* v___x_2084_; 
if (v_isShared_2082_ == 0)
{
v___x_2084_ = v___x_2081_;
goto v_reusejp_2083_;
}
else
{
lean_object* v_reuseFailAlloc_2085_; 
v_reuseFailAlloc_2085_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_2085_, 0, v_a_2079_);
v___x_2084_ = v_reuseFailAlloc_2085_;
goto v_reusejp_2083_;
}
v_reusejp_2083_:
{
return v___x_2084_;
}
}
}
}
else
{
lean_object* v_val_2087_; lean_object* v___x_2089_; 
v_val_2087_ = lean_ctor_get(v_fst_2027_, 0);
lean_inc(v_val_2087_);
lean_dec_ref_known(v_fst_2027_, 1);
if (v_isShared_2026_ == 0)
{
lean_ctor_set(v___x_2025_, 0, v_val_2087_);
v___x_2089_ = v___x_2025_;
goto v_reusejp_2088_;
}
else
{
lean_object* v_reuseFailAlloc_2090_; 
v_reuseFailAlloc_2090_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_2090_, 0, v_val_2087_);
v___x_2089_ = v_reuseFailAlloc_2090_;
goto v_reusejp_2088_;
}
v_reusejp_2088_:
{
return v___x_2089_;
}
}
}
}
else
{
lean_object* v_a_2092_; lean_object* v___x_2094_; uint8_t v_isShared_2095_; uint8_t v_isSharedCheck_2099_; 
v_a_2092_ = lean_ctor_get(v___x_2022_, 0);
v_isSharedCheck_2099_ = !lean_is_exclusive(v___x_2022_);
if (v_isSharedCheck_2099_ == 0)
{
v___x_2094_ = v___x_2022_;
v_isShared_2095_ = v_isSharedCheck_2099_;
goto v_resetjp_2093_;
}
else
{
lean_inc(v_a_2092_);
lean_dec(v___x_2022_);
v___x_2094_ = lean_box(0);
v_isShared_2095_ = v_isSharedCheck_2099_;
goto v_resetjp_2093_;
}
v_resetjp_2093_:
{
lean_object* v___x_2097_; 
if (v_isShared_2095_ == 0)
{
v___x_2097_ = v___x_2094_;
goto v_reusejp_2096_;
}
else
{
lean_object* v_reuseFailAlloc_2098_; 
v_reuseFailAlloc_2098_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_2098_, 0, v_a_2092_);
v___x_2097_ = v_reuseFailAlloc_2098_;
goto v_reusejp_2096_;
}
v_reusejp_2096_:
{
return v___x_2097_;
}
}
}
}
v___jp_2100_:
{
lean_object* v___x_2101_; 
v___x_2101_ = lean_unsigned_to_nat(10000u);
v___y_2019_ = v___x_2101_;
goto v___jp_2018_;
}
}
}
LEAN_EXPORT lean_object* lp_semantics_main___boxed(lean_object* v_args_2109_, lean_object* v_a_2110_){
_start:
{
lean_object* v_res_2111_; 
v_res_2111_ = _lean_main(v_args_2109_);
return v_res_2111_;
}
}
LEAN_EXPORT lean_object* lp_semantics_List_forIn_x27_loop___at___00main_spec__0(lean_object* v___y_2112_, lean_object* v_as_2113_, lean_object* v_as_x27_2114_, lean_object* v_b_2115_, lean_object* v_a_2116_){
_start:
{
lean_object* v___x_2118_; 
v___x_2118_ = lp_semantics_List_forIn_x27_loop___at___00main_spec__0___redArg(v___y_2112_, v_as_x27_2114_, v_b_2115_);
return v___x_2118_;
}
}
LEAN_EXPORT lean_object* lp_semantics_List_forIn_x27_loop___at___00main_spec__0___boxed(lean_object* v___y_2119_, lean_object* v_as_2120_, lean_object* v_as_x27_2121_, lean_object* v_b_2122_, lean_object* v_a_2123_, lean_object* v___y_2124_){
_start:
{
lean_object* v_res_2125_; 
v_res_2125_ = lp_semantics_List_forIn_x27_loop___at___00main_spec__0(v___y_2119_, v_as_2120_, v_as_x27_2121_, v_b_2122_, v_a_2123_);
lean_dec(v_as_x27_2121_);
lean_dec(v_as_2120_);
return v_res_2125_;
}
}
LEAN_EXPORT lean_object* lp_semantics_List_forIn_x27_loop___at___00main_spec__1(lean_object* v_as_2126_, lean_object* v_as_x27_2127_, lean_object* v_b_2128_, lean_object* v_a_2129_){
_start:
{
lean_object* v___x_2131_; 
v___x_2131_ = lp_semantics_List_forIn_x27_loop___at___00main_spec__1___redArg(v_as_x27_2127_, v_b_2128_);
return v___x_2131_;
}
}
LEAN_EXPORT lean_object* lp_semantics_List_forIn_x27_loop___at___00main_spec__1___boxed(lean_object* v_as_2132_, lean_object* v_as_x27_2133_, lean_object* v_b_2134_, lean_object* v_a_2135_, lean_object* v___y_2136_){
_start:
{
lean_object* v_res_2137_; 
v_res_2137_ = lp_semantics_List_forIn_x27_loop___at___00main_spec__1(v_as_2132_, v_as_x27_2133_, v_b_2134_, v_a_2135_);
lean_dec(v_as_x27_2133_);
lean_dec(v_as_2132_);
return v_res_2137_;
}
}
LEAN_EXPORT lean_object* lp_semantics_List_forIn_x27_loop___at___00main_spec__2(lean_object* v_as_2138_, lean_object* v_as_x27_2139_, lean_object* v_b_2140_, lean_object* v_a_2141_){
_start:
{
lean_object* v___x_2143_; 
v___x_2143_ = lp_semantics_List_forIn_x27_loop___at___00main_spec__2___redArg(v_as_x27_2139_, v_b_2140_);
return v___x_2143_;
}
}
LEAN_EXPORT lean_object* lp_semantics_List_forIn_x27_loop___at___00main_spec__2___boxed(lean_object* v_as_2144_, lean_object* v_as_x27_2145_, lean_object* v_b_2146_, lean_object* v_a_2147_, lean_object* v___y_2148_){
_start:
{
lean_object* v_res_2149_; 
v_res_2149_ = lp_semantics_List_forIn_x27_loop___at___00main_spec__2(v_as_2144_, v_as_x27_2145_, v_b_2146_, v_a_2147_);
lean_dec(v_as_x27_2145_);
lean_dec(v_as_2144_);
return v_res_2149_;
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
lp_semantics_Try_giveBack = _init_lp_semantics_Try_giveBack();
lean_mark_persistent(lp_semantics_Try_giveBack);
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

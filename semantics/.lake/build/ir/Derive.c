// Lean compiler output
// Module: Derive
// Imports: public import Init public meta import Init public import Process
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
lean_object* lean_nat_to_int(lean_object*);
lean_object* l_Nat_reprFast(lean_object*);
lean_object* l_Bool_repr___redArg(uint8_t);
lean_object* lp_semantics_List_repr_x27___at___00PS_instReprUndone_repr_spec__0___redArg(lean_object*);
lean_object* lean_string_length(lean_object*);
uint8_t l_List_elem___at___00Lean_Meta_Occurrences_contains_spec__0(lean_object*, lean_object*);
lean_object* lp_semantics_PS_Step_runsWith___boxed(lean_object*, lean_object*);
uint8_t lp_semantics_List_elem___at___00PS_meet_spec__0(lean_object*, lean_object*);
uint8_t lean_nat_dec_eq(lean_object*, lean_object*);
uint8_t lp_semantics_List_any___at___00PS_meet_spec__1(lean_object*, lean_object*);
uint8_t lp_semantics_PS_Step_excludes(lean_object*, lean_object*);
uint8_t lean_nat_dec_lt(lean_object*, lean_object*);
uint8_t lp_semantics_PS_both_x3f(lean_object*, lean_object*, lean_object*, lean_object*);
lean_object* lean_array_to_list(lean_object*);
lean_object* l_List_lengthTR___redArg(lean_object*);
lean_object* lean_nat_sub(lean_object*, lean_object*);
lean_object* l_List_reverse___redArg(lean_object*);
uint8_t lp_semantics_PS_usesUp(lean_object*, lean_object*, lean_object*);
lean_object* lp_semantics_PS_Step_isForGood___boxed(lean_object*);
uint8_t lp_semantics_PS_at_x3f(lean_object*, lean_object*, lean_object*);
lean_object* lean_mk_empty_array_with_capacity(lean_object*);
lean_object* l_List_foldl___at___00Array_appendList_spec__0___redArg(lean_object*, lean_object*);
lean_object* lp_semantics_PS_Step_restores(lean_object*);
uint8_t lp_semantics_PS_before(lean_object*, lean_object*, lean_object*);
lean_object* lean_array_push(lean_object*, lean_object*);
lean_object* l_List_getLast_x3f___redArg(lean_object*);
lean_object* lp_semantics_PS_Step_changes___boxed(lean_object*);
lean_object* lp_semantics_PS_Step_excludes___boxed(lean_object*, lean_object*);
lean_object* lean_obj_tag_nat(lean_object*);
uint8_t lean_nat_dec_le(lean_object*, lean_object*);
uint8_t lp_semantics_PS_Step_changes(lean_object*);
uint8_t l_List_isEmpty___redArg(lean_object*);
lean_object* l_List_range(lean_object*);
lean_object* l_Repr_addAppParen(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_List_foldl___at___00List_foldl___at___00Std_Format_joinSep___at___00List_repr___at___00PS_instReprReversal_repr_spec__0_spec__0_spec__1_spec__2(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_List_foldl___at___00Std_Format_joinSep___at___00List_repr___at___00PS_instReprReversal_repr_spec__0_spec__0_spec__1(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_Std_Format_joinSep___at___00List_repr___at___00PS_instReprReversal_repr_spec__0_spec__0(lean_object*, lean_object*);
static const lean_string_object lp_semantics_List_repr___at___00PS_instReprReversal_repr_spec__0___redArg___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 3, .m_capacity = 3, .m_length = 2, .m_data = "[]"};
static const lean_object* lp_semantics_List_repr___at___00PS_instReprReversal_repr_spec__0___redArg___closed__0 = (const lean_object*)&lp_semantics_List_repr___at___00PS_instReprReversal_repr_spec__0___redArg___closed__0_value;
static const lean_ctor_object lp_semantics_List_repr___at___00PS_instReprReversal_repr_spec__0___redArg___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 3}, .m_objs = {((lean_object*)&lp_semantics_List_repr___at___00PS_instReprReversal_repr_spec__0___redArg___closed__0_value)}};
static const lean_object* lp_semantics_List_repr___at___00PS_instReprReversal_repr_spec__0___redArg___closed__1 = (const lean_object*)&lp_semantics_List_repr___at___00PS_instReprReversal_repr_spec__0___redArg___closed__1_value;
static const lean_string_object lp_semantics_List_repr___at___00PS_instReprReversal_repr_spec__0___redArg___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 2, .m_capacity = 2, .m_length = 1, .m_data = "["};
static const lean_object* lp_semantics_List_repr___at___00PS_instReprReversal_repr_spec__0___redArg___closed__2 = (const lean_object*)&lp_semantics_List_repr___at___00PS_instReprReversal_repr_spec__0___redArg___closed__2_value;
static const lean_string_object lp_semantics_List_repr___at___00PS_instReprReversal_repr_spec__0___redArg___closed__3_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 2, .m_capacity = 2, .m_length = 1, .m_data = ","};
static const lean_object* lp_semantics_List_repr___at___00PS_instReprReversal_repr_spec__0___redArg___closed__3 = (const lean_object*)&lp_semantics_List_repr___at___00PS_instReprReversal_repr_spec__0___redArg___closed__3_value;
static const lean_ctor_object lp_semantics_List_repr___at___00PS_instReprReversal_repr_spec__0___redArg___closed__4_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 3}, .m_objs = {((lean_object*)&lp_semantics_List_repr___at___00PS_instReprReversal_repr_spec__0___redArg___closed__3_value)}};
static const lean_object* lp_semantics_List_repr___at___00PS_instReprReversal_repr_spec__0___redArg___closed__4 = (const lean_object*)&lp_semantics_List_repr___at___00PS_instReprReversal_repr_spec__0___redArg___closed__4_value;
static const lean_ctor_object lp_semantics_List_repr___at___00PS_instReprReversal_repr_spec__0___redArg___closed__5_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 5}, .m_objs = {((lean_object*)&lp_semantics_List_repr___at___00PS_instReprReversal_repr_spec__0___redArg___closed__4_value),((lean_object*)(((size_t)(1) << 1) | 1))}};
static const lean_object* lp_semantics_List_repr___at___00PS_instReprReversal_repr_spec__0___redArg___closed__5 = (const lean_object*)&lp_semantics_List_repr___at___00PS_instReprReversal_repr_spec__0___redArg___closed__5_value;
static const lean_string_object lp_semantics_List_repr___at___00PS_instReprReversal_repr_spec__0___redArg___closed__6_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 2, .m_capacity = 2, .m_length = 1, .m_data = "]"};
static const lean_object* lp_semantics_List_repr___at___00PS_instReprReversal_repr_spec__0___redArg___closed__6 = (const lean_object*)&lp_semantics_List_repr___at___00PS_instReprReversal_repr_spec__0___redArg___closed__6_value;
static lean_once_cell_t lp_semantics_List_repr___at___00PS_instReprReversal_repr_spec__0___redArg___closed__7_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_semantics_List_repr___at___00PS_instReprReversal_repr_spec__0___redArg___closed__7;
static lean_once_cell_t lp_semantics_List_repr___at___00PS_instReprReversal_repr_spec__0___redArg___closed__8_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_semantics_List_repr___at___00PS_instReprReversal_repr_spec__0___redArg___closed__8;
static const lean_ctor_object lp_semantics_List_repr___at___00PS_instReprReversal_repr_spec__0___redArg___closed__9_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 3}, .m_objs = {((lean_object*)&lp_semantics_List_repr___at___00PS_instReprReversal_repr_spec__0___redArg___closed__2_value)}};
static const lean_object* lp_semantics_List_repr___at___00PS_instReprReversal_repr_spec__0___redArg___closed__9 = (const lean_object*)&lp_semantics_List_repr___at___00PS_instReprReversal_repr_spec__0___redArg___closed__9_value;
static const lean_ctor_object lp_semantics_List_repr___at___00PS_instReprReversal_repr_spec__0___redArg___closed__10_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 3}, .m_objs = {((lean_object*)&lp_semantics_List_repr___at___00PS_instReprReversal_repr_spec__0___redArg___closed__6_value)}};
static const lean_object* lp_semantics_List_repr___at___00PS_instReprReversal_repr_spec__0___redArg___closed__10 = (const lean_object*)&lp_semantics_List_repr___at___00PS_instReprReversal_repr_spec__0___redArg___closed__10_value;
LEAN_EXPORT lean_object* lp_semantics_List_repr___at___00PS_instReprReversal_repr_spec__0___redArg(lean_object*);
static const lean_string_object lp_semantics_PS_instReprReversal_repr___redArg___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 3, .m_capacity = 3, .m_length = 2, .m_data = "{ "};
static const lean_object* lp_semantics_PS_instReprReversal_repr___redArg___closed__0 = (const lean_object*)&lp_semantics_PS_instReprReversal_repr___redArg___closed__0_value;
static const lean_string_object lp_semantics_PS_instReprReversal_repr___redArg___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 5, .m_capacity = 5, .m_length = 4, .m_data = "step"};
static const lean_object* lp_semantics_PS_instReprReversal_repr___redArg___closed__1 = (const lean_object*)&lp_semantics_PS_instReprReversal_repr___redArg___closed__1_value;
static const lean_ctor_object lp_semantics_PS_instReprReversal_repr___redArg___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 3}, .m_objs = {((lean_object*)&lp_semantics_PS_instReprReversal_repr___redArg___closed__1_value)}};
static const lean_object* lp_semantics_PS_instReprReversal_repr___redArg___closed__2 = (const lean_object*)&lp_semantics_PS_instReprReversal_repr___redArg___closed__2_value;
static const lean_ctor_object lp_semantics_PS_instReprReversal_repr___redArg___closed__3_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 5}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)&lp_semantics_PS_instReprReversal_repr___redArg___closed__2_value)}};
static const lean_object* lp_semantics_PS_instReprReversal_repr___redArg___closed__3 = (const lean_object*)&lp_semantics_PS_instReprReversal_repr___redArg___closed__3_value;
static const lean_string_object lp_semantics_PS_instReprReversal_repr___redArg___closed__4_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 5, .m_capacity = 5, .m_length = 4, .m_data = " := "};
static const lean_object* lp_semantics_PS_instReprReversal_repr___redArg___closed__4 = (const lean_object*)&lp_semantics_PS_instReprReversal_repr___redArg___closed__4_value;
static const lean_ctor_object lp_semantics_PS_instReprReversal_repr___redArg___closed__5_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 3}, .m_objs = {((lean_object*)&lp_semantics_PS_instReprReversal_repr___redArg___closed__4_value)}};
static const lean_object* lp_semantics_PS_instReprReversal_repr___redArg___closed__5 = (const lean_object*)&lp_semantics_PS_instReprReversal_repr___redArg___closed__5_value;
static const lean_ctor_object lp_semantics_PS_instReprReversal_repr___redArg___closed__6_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 5}, .m_objs = {((lean_object*)&lp_semantics_PS_instReprReversal_repr___redArg___closed__3_value),((lean_object*)&lp_semantics_PS_instReprReversal_repr___redArg___closed__5_value)}};
static const lean_object* lp_semantics_PS_instReprReversal_repr___redArg___closed__6 = (const lean_object*)&lp_semantics_PS_instReprReversal_repr___redArg___closed__6_value;
static lean_once_cell_t lp_semantics_PS_instReprReversal_repr___redArg___closed__7_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_semantics_PS_instReprReversal_repr___redArg___closed__7;
static const lean_string_object lp_semantics_PS_instReprReversal_repr___redArg___closed__8_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 8, .m_capacity = 8, .m_length = 7, .m_data = "certain"};
static const lean_object* lp_semantics_PS_instReprReversal_repr___redArg___closed__8 = (const lean_object*)&lp_semantics_PS_instReprReversal_repr___redArg___closed__8_value;
static const lean_ctor_object lp_semantics_PS_instReprReversal_repr___redArg___closed__9_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 3}, .m_objs = {((lean_object*)&lp_semantics_PS_instReprReversal_repr___redArg___closed__8_value)}};
static const lean_object* lp_semantics_PS_instReprReversal_repr___redArg___closed__9 = (const lean_object*)&lp_semantics_PS_instReprReversal_repr___redArg___closed__9_value;
static lean_once_cell_t lp_semantics_PS_instReprReversal_repr___redArg___closed__10_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_semantics_PS_instReprReversal_repr___redArg___closed__10;
static const lean_string_object lp_semantics_PS_instReprReversal_repr___redArg___closed__11_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 9, .m_capacity = 9, .m_length = 8, .m_data = "goneWith"};
static const lean_object* lp_semantics_PS_instReprReversal_repr___redArg___closed__11 = (const lean_object*)&lp_semantics_PS_instReprReversal_repr___redArg___closed__11_value;
static const lean_ctor_object lp_semantics_PS_instReprReversal_repr___redArg___closed__12_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 3}, .m_objs = {((lean_object*)&lp_semantics_PS_instReprReversal_repr___redArg___closed__11_value)}};
static const lean_object* lp_semantics_PS_instReprReversal_repr___redArg___closed__12 = (const lean_object*)&lp_semantics_PS_instReprReversal_repr___redArg___closed__12_value;
static lean_once_cell_t lp_semantics_PS_instReprReversal_repr___redArg___closed__13_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_semantics_PS_instReprReversal_repr___redArg___closed__13;
static const lean_string_object lp_semantics_PS_instReprReversal_repr___redArg___closed__14_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 9, .m_capacity = 9, .m_length = 8, .m_data = "backWith"};
static const lean_object* lp_semantics_PS_instReprReversal_repr___redArg___closed__14 = (const lean_object*)&lp_semantics_PS_instReprReversal_repr___redArg___closed__14_value;
static const lean_ctor_object lp_semantics_PS_instReprReversal_repr___redArg___closed__15_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 3}, .m_objs = {((lean_object*)&lp_semantics_PS_instReprReversal_repr___redArg___closed__14_value)}};
static const lean_object* lp_semantics_PS_instReprReversal_repr___redArg___closed__15 = (const lean_object*)&lp_semantics_PS_instReprReversal_repr___redArg___closed__15_value;
static const lean_string_object lp_semantics_PS_instReprReversal_repr___redArg___closed__16_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 3, .m_capacity = 3, .m_length = 2, .m_data = " }"};
static const lean_object* lp_semantics_PS_instReprReversal_repr___redArg___closed__16 = (const lean_object*)&lp_semantics_PS_instReprReversal_repr___redArg___closed__16_value;
static lean_once_cell_t lp_semantics_PS_instReprReversal_repr___redArg___closed__17_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_semantics_PS_instReprReversal_repr___redArg___closed__17;
static lean_once_cell_t lp_semantics_PS_instReprReversal_repr___redArg___closed__18_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_semantics_PS_instReprReversal_repr___redArg___closed__18;
static const lean_ctor_object lp_semantics_PS_instReprReversal_repr___redArg___closed__19_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 3}, .m_objs = {((lean_object*)&lp_semantics_PS_instReprReversal_repr___redArg___closed__0_value)}};
static const lean_object* lp_semantics_PS_instReprReversal_repr___redArg___closed__19 = (const lean_object*)&lp_semantics_PS_instReprReversal_repr___redArg___closed__19_value;
static const lean_ctor_object lp_semantics_PS_instReprReversal_repr___redArg___closed__20_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 3}, .m_objs = {((lean_object*)&lp_semantics_PS_instReprReversal_repr___redArg___closed__16_value)}};
static const lean_object* lp_semantics_PS_instReprReversal_repr___redArg___closed__20 = (const lean_object*)&lp_semantics_PS_instReprReversal_repr___redArg___closed__20_value;
LEAN_EXPORT lean_object* lp_semantics_PS_instReprReversal_repr___redArg(lean_object*);
LEAN_EXPORT lean_object* lp_semantics_PS_instReprReversal_repr(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_PS_instReprReversal_repr___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_List_repr___at___00PS_instReprReversal_repr_spec__0(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_List_repr___at___00PS_instReprReversal_repr_spec__0___boxed(lean_object*, lean_object*);
static const lean_closure_object lp_semantics_PS_instReprReversal___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_closure_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 245}, .m_fun = (void*)lp_semantics_PS_instReprReversal_repr___boxed, .m_arity = 2, .m_num_fixed = 0, .m_objs = {} };
static const lean_object* lp_semantics_PS_instReprReversal___closed__0 = (const lean_object*)&lp_semantics_PS_instReprReversal___closed__0_value;
LEAN_EXPORT const lean_object* lp_semantics_PS_instReprReversal = (const lean_object*)&lp_semantics_PS_instReprReversal___closed__0_value;
LEAN_EXPORT lean_object* lp_semantics_PS_Told_ctorIdx___impl(lean_object*);
LEAN_EXPORT lean_object* lp_semantics_PS_Told_ctorIdx___impl___boxed(lean_object*);
LEAN_EXPORT lean_object* lp_semantics_PS_Told_ctorElim___redArg(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_PS_Told_ctorElim(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_PS_Told_ctorElim___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_PS_Told_recorded_elim___redArg(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_PS_Told_recorded_elim(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_PS_Told_undo_elim___redArg(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_PS_Told_undo_elim(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_List_foldl___at___00List_foldl___at___00Std_Format_joinSep___at___00List_repr___at___00PS_instReprTold_repr_spec__0_spec__0_spec__1_spec__2(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_List_foldl___at___00Std_Format_joinSep___at___00List_repr___at___00PS_instReprTold_repr_spec__0_spec__0_spec__1(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_Std_Format_joinSep___at___00List_repr___at___00PS_instReprTold_repr_spec__0_spec__0(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_List_repr___at___00PS_instReprTold_repr_spec__0___redArg(lean_object*);
static const lean_string_object lp_semantics_PS_instReprTold_repr___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 17, .m_capacity = 17, .m_length = 16, .m_data = "PS.Told.recorded"};
static const lean_object* lp_semantics_PS_instReprTold_repr___closed__0 = (const lean_object*)&lp_semantics_PS_instReprTold_repr___closed__0_value;
static const lean_ctor_object lp_semantics_PS_instReprTold_repr___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 3}, .m_objs = {((lean_object*)&lp_semantics_PS_instReprTold_repr___closed__0_value)}};
static const lean_object* lp_semantics_PS_instReprTold_repr___closed__1 = (const lean_object*)&lp_semantics_PS_instReprTold_repr___closed__1_value;
static lean_once_cell_t lp_semantics_PS_instReprTold_repr___closed__2_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_semantics_PS_instReprTold_repr___closed__2;
static lean_once_cell_t lp_semantics_PS_instReprTold_repr___closed__3_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_semantics_PS_instReprTold_repr___closed__3;
static const lean_string_object lp_semantics_PS_instReprTold_repr___closed__4_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 13, .m_capacity = 13, .m_length = 12, .m_data = "PS.Told.undo"};
static const lean_object* lp_semantics_PS_instReprTold_repr___closed__4 = (const lean_object*)&lp_semantics_PS_instReprTold_repr___closed__4_value;
static const lean_ctor_object lp_semantics_PS_instReprTold_repr___closed__5_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 3}, .m_objs = {((lean_object*)&lp_semantics_PS_instReprTold_repr___closed__4_value)}};
static const lean_object* lp_semantics_PS_instReprTold_repr___closed__5 = (const lean_object*)&lp_semantics_PS_instReprTold_repr___closed__5_value;
static const lean_ctor_object lp_semantics_PS_instReprTold_repr___closed__6_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 5}, .m_objs = {((lean_object*)&lp_semantics_PS_instReprTold_repr___closed__5_value),((lean_object*)(((size_t)(1) << 1) | 1))}};
static const lean_object* lp_semantics_PS_instReprTold_repr___closed__6 = (const lean_object*)&lp_semantics_PS_instReprTold_repr___closed__6_value;
LEAN_EXPORT lean_object* lp_semantics_PS_instReprTold_repr(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_PS_instReprTold_repr___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_List_repr___at___00PS_instReprTold_repr_spec__0(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_List_repr___at___00PS_instReprTold_repr_spec__0___boxed(lean_object*, lean_object*);
static const lean_closure_object lp_semantics_PS_instReprTold___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_closure_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 245}, .m_fun = (void*)lp_semantics_PS_instReprTold_repr___boxed, .m_arity = 2, .m_num_fixed = 0, .m_objs = {} };
static const lean_object* lp_semantics_PS_instReprTold___closed__0 = (const lean_object*)&lp_semantics_PS_instReprTold___closed__0_value;
LEAN_EXPORT const lean_object* lp_semantics_PS_instReprTold = (const lean_object*)&lp_semantics_PS_instReprTold___closed__0_value;
static const lean_closure_object lp_semantics_PS_isDoneBy___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_closure_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 245}, .m_fun = (void*)lp_semantics_PS_Step_runsWith___boxed, .m_arity = 2, .m_num_fixed = 0, .m_objs = {} };
static const lean_object* lp_semantics_PS_isDoneBy___closed__0 = (const lean_object*)&lp_semantics_PS_isDoneBy___closed__0_value;
LEAN_EXPORT uint8_t lp_semantics_PS_isDoneBy(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_PS_isDoneBy___boxed(lean_object*, lean_object*, lean_object*);
static const lean_closure_object lp_semantics_List_filterTR_loop___at___00PS_possible_spec__0___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_closure_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 245}, .m_fun = (void*)lp_semantics_PS_Step_changes___boxed, .m_arity = 1, .m_num_fixed = 0, .m_objs = {} };
static const lean_object* lp_semantics_List_filterTR_loop___at___00PS_possible_spec__0___closed__0 = (const lean_object*)&lp_semantics_List_filterTR_loop___at___00PS_possible_spec__0___closed__0_value;
static const lean_closure_object lp_semantics_List_filterTR_loop___at___00PS_possible_spec__0___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_closure_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 245}, .m_fun = (void*)lp_semantics_PS_Step_excludes___boxed, .m_arity = 2, .m_num_fixed = 0, .m_objs = {} };
static const lean_object* lp_semantics_List_filterTR_loop___at___00PS_possible_spec__0___closed__1 = (const lean_object*)&lp_semantics_List_filterTR_loop___at___00PS_possible_spec__0___closed__1_value;
LEAN_EXPORT lean_object* lp_semantics_List_filterTR_loop___at___00PS_possible_spec__0(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_List_filterTR_loop___at___00PS_possible_spec__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_PS_possible(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_PS_possible___boxed(lean_object*, lean_object*);
static const lean_closure_object lp_semantics_List_filterTR_loop___at___00PS_removals_go_spec__1___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_closure_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 245}, .m_fun = (void*)lp_semantics_PS_Step_isForGood___boxed, .m_arity = 1, .m_num_fixed = 0, .m_objs = {} };
static const lean_object* lp_semantics_List_filterTR_loop___at___00PS_removals_go_spec__1___closed__0 = (const lean_object*)&lp_semantics_List_filterTR_loop___at___00PS_removals_go_spec__1___closed__0_value;
LEAN_EXPORT lean_object* lp_semantics_List_filterTR_loop___at___00PS_removals_go_spec__1(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_List_filterTR_loop___at___00PS_removals_go_spec__1___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_List_mapTR_loop___at___00PS_removals_go_spec__0(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_semantics___private_Init_Data_List_Impl_0__List_flatMapTR_go___at___00PS_removals_go_spec__2___lam__0(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics___private_Init_Data_List_Impl_0__List_flatMapTR_go___at___00PS_removals_go_spec__2___lam__0___boxed(lean_object*, lean_object*);
static const lean_array_object lp_semantics_PS_removals_go___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 246}, .m_size = 0, .m_capacity = 0, .m_data = {}};
static const lean_object* lp_semantics_PS_removals_go___closed__0 = (const lean_object*)&lp_semantics_PS_removals_go___closed__0_value;
static const lean_closure_object lp_semantics___private_Init_Data_List_Impl_0__List_flatMapTR_go___at___00PS_removals_go_spec__2___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_closure_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 245}, .m_fun = (void*)lp_semantics___private_Init_Data_List_Impl_0__List_flatMapTR_go___at___00PS_removals_go_spec__2___lam__0___boxed, .m_arity = 2, .m_num_fixed = 0, .m_objs = {} };
static const lean_object* lp_semantics___private_Init_Data_List_Impl_0__List_flatMapTR_go___at___00PS_removals_go_spec__2___closed__0 = (const lean_object*)&lp_semantics___private_Init_Data_List_Impl_0__List_flatMapTR_go___at___00PS_removals_go_spec__2___closed__0_value;
LEAN_EXPORT lean_object* lp_semantics___private_Init_Data_List_Impl_0__List_flatMapTR_go___at___00PS_removals_go_spec__2(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_PS_removals_go(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_PS_removals_go___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics___private_Init_Data_List_Impl_0__List_flatMapTR_go___at___00PS_removals_go_spec__2___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_PS_removals(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_PS_removals___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_List_filterTR_loop___at___00PS_returns_go_spec__0(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_List_filterTR_loop___at___00PS_returns_go_spec__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_PS_returns_go(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics___private_Init_Data_List_Impl_0__List_flatMapTR_go___at___00PS_returns_go_spec__1(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics___private_Init_Data_List_Impl_0__List_flatMapTR_go___at___00PS_returns_go_spec__1___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_PS_returns_go___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_PS_returns(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_PS_returns___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_List_filterTR_loop___at___00PS_derive_spec__0(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_List_filterTR_loop___at___00PS_derive_spec__0___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_semantics_List_beq___at___00List_elem___at___00PS_derive_spec__4_spec__4(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_List_beq___at___00List_elem___at___00PS_derive_spec__4_spec__4___boxed(lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_semantics_List_elem___at___00PS_derive_spec__4(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_List_elem___at___00PS_derive_spec__4___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_List_filterTR_loop___at___00PS_derive_spec__2(lean_object*, lean_object*, uint8_t, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_List_filterTR_loop___at___00PS_derive_spec__2___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_List_mapTR_loop___at___00PS_derive_spec__3(lean_object*, lean_object*, uint8_t, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_List_mapTR_loop___at___00PS_derive_spec__3___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_List_filterMapTR_go___at___00PS_derive_spec__5(lean_object*, lean_object*, lean_object*, lean_object*, uint8_t, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_List_filterMapTR_go___at___00PS_derive_spec__5___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_semantics_List_any___at___00PS_derive_spec__1(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_List_any___at___00PS_derive_spec__1___boxed(lean_object*, lean_object*, lean_object*);
static const lean_array_object lp_semantics_PS_derive___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 246}, .m_size = 0, .m_capacity = 0, .m_data = {}};
static const lean_object* lp_semantics_PS_derive___closed__0 = (const lean_object*)&lp_semantics_PS_derive___closed__0_value;
LEAN_EXPORT lean_object* lp_semantics_PS_derive(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_PS_derive___boxed(lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_semantics_List_any___at___00PS_Told_read_spec__1(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_List_any___at___00PS_Told_read_spec__1___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_List_filterTR_loop___at___00PS_Told_read_spec__7(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_List_mapTR_loop___at___00PS_Told_read_spec__5(lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_semantics_List_all___at___00PS_Told_read_spec__0(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_List_all___at___00PS_Told_read_spec__0___boxed(lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_semantics_List_any___at___00PS_Told_read_spec__2(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_List_any___at___00PS_Told_read_spec__2___boxed(lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_semantics_List_any___at___00PS_Told_read_spec__3(lean_object*, uint8_t, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_List_any___at___00PS_Told_read_spec__3___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_List_filterTR_loop___at___00PS_Told_read_spec__4(lean_object*, uint8_t, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_List_filterTR_loop___at___00PS_Told_read_spec__4___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_List_filterTR_loop___at___00PS_Told_read_spec__6(lean_object*, uint8_t, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_List_filterTR_loop___at___00PS_Told_read_spec__6___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_PS_Told_read(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_PS_Told_read___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_PS_Ending_read(lean_object*);
LEAN_EXPORT uint8_t lp_semantics_List_all___at___00PS_wellFormed_spec__2___lam__0(lean_object*, lean_object*, uint8_t, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_List_all___at___00PS_wellFormed_spec__2___lam__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_semantics_List_all___at___00PS_wellFormed_spec__2(lean_object*, uint8_t, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_List_all___at___00PS_wellFormed_spec__2___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_semantics_List_all___at___00PS_wellFormed_spec__3(uint8_t, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_List_all___at___00PS_wellFormed_spec__3___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_semantics_List_all___at___00PS_wellFormed_spec__0(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_List_all___at___00PS_wellFormed_spec__0___boxed(lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_semantics_List_all___at___00PS_wellFormed_spec__1(lean_object*);
LEAN_EXPORT lean_object* lp_semantics_List_all___at___00PS_wellFormed_spec__1___boxed(lean_object*);
LEAN_EXPORT uint8_t lp_semantics_PS_wellFormed(lean_object*);
LEAN_EXPORT lean_object* lp_semantics_PS_wellFormed___boxed(lean_object*);
LEAN_EXPORT lean_object* lp_semantics_List_foldl___at___00List_foldl___at___00Std_Format_joinSep___at___00List_repr___at___00PS_instReprReversal_repr_spec__0_spec__0_spec__1_spec__2(lean_object* v_x_1_, lean_object* v_x_2_, lean_object* v_x_3_){
_start:
{
if (lean_obj_tag(v_x_3_) == 0)
{
lean_dec(v_x_1_);
return v_x_2_;
}
else
{
lean_object* v_head_4_; lean_object* v_tail_5_; lean_object* v___x_7_; uint8_t v_isShared_8_; uint8_t v_isSharedCheck_15_; 
v_head_4_ = lean_ctor_get(v_x_3_, 0);
v_tail_5_ = lean_ctor_get(v_x_3_, 1);
v_isSharedCheck_15_ = !lean_is_exclusive(v_x_3_);
if (v_isSharedCheck_15_ == 0)
{
v___x_7_ = v_x_3_;
v_isShared_8_ = v_isSharedCheck_15_;
goto v_resetjp_6_;
}
else
{
lean_inc(v_tail_5_);
lean_inc(v_head_4_);
lean_dec(v_x_3_);
v___x_7_ = lean_box(0);
v_isShared_8_ = v_isSharedCheck_15_;
goto v_resetjp_6_;
}
v_resetjp_6_:
{
lean_object* v___x_10_; 
lean_inc(v_x_1_);
if (v_isShared_8_ == 0)
{
lean_ctor_set_tag(v___x_7_, 5);
lean_ctor_set(v___x_7_, 1, v_x_1_);
lean_ctor_set(v___x_7_, 0, v_x_2_);
v___x_10_ = v___x_7_;
goto v_reusejp_9_;
}
else
{
lean_object* v_reuseFailAlloc_14_; 
v_reuseFailAlloc_14_ = lean_alloc_ctor(5, 2, 0);
lean_ctor_set(v_reuseFailAlloc_14_, 0, v_x_2_);
lean_ctor_set(v_reuseFailAlloc_14_, 1, v_x_1_);
v___x_10_ = v_reuseFailAlloc_14_;
goto v_reusejp_9_;
}
v_reusejp_9_:
{
lean_object* v___x_11_; lean_object* v___x_12_; 
v___x_11_ = lp_semantics_List_repr_x27___at___00PS_instReprUndone_repr_spec__0___redArg(v_head_4_);
v___x_12_ = lean_alloc_ctor(5, 2, 0);
lean_ctor_set(v___x_12_, 0, v___x_10_);
lean_ctor_set(v___x_12_, 1, v___x_11_);
v_x_2_ = v___x_12_;
v_x_3_ = v_tail_5_;
goto _start;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_semantics_List_foldl___at___00Std_Format_joinSep___at___00List_repr___at___00PS_instReprReversal_repr_spec__0_spec__0_spec__1(lean_object* v_x_16_, lean_object* v_x_17_, lean_object* v_x_18_){
_start:
{
if (lean_obj_tag(v_x_18_) == 0)
{
lean_dec(v_x_16_);
return v_x_17_;
}
else
{
lean_object* v_head_19_; lean_object* v_tail_20_; lean_object* v___x_22_; uint8_t v_isShared_23_; uint8_t v_isSharedCheck_30_; 
v_head_19_ = lean_ctor_get(v_x_18_, 0);
v_tail_20_ = lean_ctor_get(v_x_18_, 1);
v_isSharedCheck_30_ = !lean_is_exclusive(v_x_18_);
if (v_isSharedCheck_30_ == 0)
{
v___x_22_ = v_x_18_;
v_isShared_23_ = v_isSharedCheck_30_;
goto v_resetjp_21_;
}
else
{
lean_inc(v_tail_20_);
lean_inc(v_head_19_);
lean_dec(v_x_18_);
v___x_22_ = lean_box(0);
v_isShared_23_ = v_isSharedCheck_30_;
goto v_resetjp_21_;
}
v_resetjp_21_:
{
lean_object* v___x_25_; 
lean_inc(v_x_16_);
if (v_isShared_23_ == 0)
{
lean_ctor_set_tag(v___x_22_, 5);
lean_ctor_set(v___x_22_, 1, v_x_16_);
lean_ctor_set(v___x_22_, 0, v_x_17_);
v___x_25_ = v___x_22_;
goto v_reusejp_24_;
}
else
{
lean_object* v_reuseFailAlloc_29_; 
v_reuseFailAlloc_29_ = lean_alloc_ctor(5, 2, 0);
lean_ctor_set(v_reuseFailAlloc_29_, 0, v_x_17_);
lean_ctor_set(v_reuseFailAlloc_29_, 1, v_x_16_);
v___x_25_ = v_reuseFailAlloc_29_;
goto v_reusejp_24_;
}
v_reusejp_24_:
{
lean_object* v___x_26_; lean_object* v___x_27_; lean_object* v___x_28_; 
v___x_26_ = lp_semantics_List_repr_x27___at___00PS_instReprUndone_repr_spec__0___redArg(v_head_19_);
v___x_27_ = lean_alloc_ctor(5, 2, 0);
lean_ctor_set(v___x_27_, 0, v___x_25_);
lean_ctor_set(v___x_27_, 1, v___x_26_);
v___x_28_ = lp_semantics_List_foldl___at___00List_foldl___at___00Std_Format_joinSep___at___00List_repr___at___00PS_instReprReversal_repr_spec__0_spec__0_spec__1_spec__2(v_x_16_, v___x_27_, v_tail_20_);
return v___x_28_;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_semantics_Std_Format_joinSep___at___00List_repr___at___00PS_instReprReversal_repr_spec__0_spec__0(lean_object* v_x_31_, lean_object* v_x_32_){
_start:
{
if (lean_obj_tag(v_x_31_) == 0)
{
lean_object* v___x_33_; 
lean_dec(v_x_32_);
v___x_33_ = lean_box(0);
return v___x_33_;
}
else
{
lean_object* v_tail_34_; 
v_tail_34_ = lean_ctor_get(v_x_31_, 1);
if (lean_obj_tag(v_tail_34_) == 0)
{
lean_object* v_head_35_; lean_object* v___x_36_; 
lean_dec(v_x_32_);
v_head_35_ = lean_ctor_get(v_x_31_, 0);
lean_inc(v_head_35_);
lean_dec_ref_known(v_x_31_, 2);
v___x_36_ = lp_semantics_List_repr_x27___at___00PS_instReprUndone_repr_spec__0___redArg(v_head_35_);
return v___x_36_;
}
else
{
lean_object* v_head_37_; lean_object* v___x_38_; lean_object* v___x_39_; 
lean_inc(v_tail_34_);
v_head_37_ = lean_ctor_get(v_x_31_, 0);
lean_inc(v_head_37_);
lean_dec_ref_known(v_x_31_, 2);
v___x_38_ = lp_semantics_List_repr_x27___at___00PS_instReprUndone_repr_spec__0___redArg(v_head_37_);
v___x_39_ = lp_semantics_List_foldl___at___00Std_Format_joinSep___at___00List_repr___at___00PS_instReprReversal_repr_spec__0_spec__0_spec__1(v_x_32_, v___x_38_, v_tail_34_);
return v___x_39_;
}
}
}
}
static lean_object* _init_lp_semantics_List_repr___at___00PS_instReprReversal_repr_spec__0___redArg___closed__7(void){
_start:
{
lean_object* v___x_51_; lean_object* v___x_52_; 
v___x_51_ = ((lean_object*)(lp_semantics_List_repr___at___00PS_instReprReversal_repr_spec__0___redArg___closed__2));
v___x_52_ = lean_string_length(v___x_51_);
return v___x_52_;
}
}
static lean_object* _init_lp_semantics_List_repr___at___00PS_instReprReversal_repr_spec__0___redArg___closed__8(void){
_start:
{
lean_object* v___x_53_; lean_object* v___x_54_; 
v___x_53_ = lean_obj_once(&lp_semantics_List_repr___at___00PS_instReprReversal_repr_spec__0___redArg___closed__7, &lp_semantics_List_repr___at___00PS_instReprReversal_repr_spec__0___redArg___closed__7_once, _init_lp_semantics_List_repr___at___00PS_instReprReversal_repr_spec__0___redArg___closed__7);
v___x_54_ = lean_nat_to_int(v___x_53_);
return v___x_54_;
}
}
LEAN_EXPORT lean_object* lp_semantics_List_repr___at___00PS_instReprReversal_repr_spec__0___redArg(lean_object* v_a_59_){
_start:
{
if (lean_obj_tag(v_a_59_) == 0)
{
lean_object* v___x_60_; 
v___x_60_ = ((lean_object*)(lp_semantics_List_repr___at___00PS_instReprReversal_repr_spec__0___redArg___closed__1));
return v___x_60_;
}
else
{
lean_object* v___x_61_; lean_object* v___x_62_; lean_object* v___x_63_; lean_object* v___x_64_; lean_object* v___x_65_; lean_object* v___x_66_; lean_object* v___x_67_; lean_object* v___x_68_; uint8_t v___x_69_; lean_object* v___x_70_; 
v___x_61_ = ((lean_object*)(lp_semantics_List_repr___at___00PS_instReprReversal_repr_spec__0___redArg___closed__5));
v___x_62_ = lp_semantics_Std_Format_joinSep___at___00List_repr___at___00PS_instReprReversal_repr_spec__0_spec__0(v_a_59_, v___x_61_);
v___x_63_ = lean_obj_once(&lp_semantics_List_repr___at___00PS_instReprReversal_repr_spec__0___redArg___closed__8, &lp_semantics_List_repr___at___00PS_instReprReversal_repr_spec__0___redArg___closed__8_once, _init_lp_semantics_List_repr___at___00PS_instReprReversal_repr_spec__0___redArg___closed__8);
v___x_64_ = ((lean_object*)(lp_semantics_List_repr___at___00PS_instReprReversal_repr_spec__0___redArg___closed__9));
v___x_65_ = lean_alloc_ctor(5, 2, 0);
lean_ctor_set(v___x_65_, 0, v___x_64_);
lean_ctor_set(v___x_65_, 1, v___x_62_);
v___x_66_ = ((lean_object*)(lp_semantics_List_repr___at___00PS_instReprReversal_repr_spec__0___redArg___closed__10));
v___x_67_ = lean_alloc_ctor(5, 2, 0);
lean_ctor_set(v___x_67_, 0, v___x_65_);
lean_ctor_set(v___x_67_, 1, v___x_66_);
v___x_68_ = lean_alloc_ctor(4, 2, 0);
lean_ctor_set(v___x_68_, 0, v___x_63_);
lean_ctor_set(v___x_68_, 1, v___x_67_);
v___x_69_ = 0;
v___x_70_ = lean_alloc_ctor(6, 1, 1);
lean_ctor_set(v___x_70_, 0, v___x_68_);
lean_ctor_set_uint8(v___x_70_, sizeof(void*)*1, v___x_69_);
return v___x_70_;
}
}
}
static lean_object* _init_lp_semantics_PS_instReprReversal_repr___redArg___closed__7(void){
_start:
{
lean_object* v___x_84_; lean_object* v___x_85_; 
v___x_84_ = lean_unsigned_to_nat(8u);
v___x_85_ = lean_nat_to_int(v___x_84_);
return v___x_85_;
}
}
static lean_object* _init_lp_semantics_PS_instReprReversal_repr___redArg___closed__10(void){
_start:
{
lean_object* v___x_89_; lean_object* v___x_90_; 
v___x_89_ = lean_unsigned_to_nat(11u);
v___x_90_ = lean_nat_to_int(v___x_89_);
return v___x_90_;
}
}
static lean_object* _init_lp_semantics_PS_instReprReversal_repr___redArg___closed__13(void){
_start:
{
lean_object* v___x_94_; lean_object* v___x_95_; 
v___x_94_ = lean_unsigned_to_nat(12u);
v___x_95_ = lean_nat_to_int(v___x_94_);
return v___x_95_;
}
}
static lean_object* _init_lp_semantics_PS_instReprReversal_repr___redArg___closed__17(void){
_start:
{
lean_object* v___x_100_; lean_object* v___x_101_; 
v___x_100_ = ((lean_object*)(lp_semantics_PS_instReprReversal_repr___redArg___closed__0));
v___x_101_ = lean_string_length(v___x_100_);
return v___x_101_;
}
}
static lean_object* _init_lp_semantics_PS_instReprReversal_repr___redArg___closed__18(void){
_start:
{
lean_object* v___x_102_; lean_object* v___x_103_; 
v___x_102_ = lean_obj_once(&lp_semantics_PS_instReprReversal_repr___redArg___closed__17, &lp_semantics_PS_instReprReversal_repr___redArg___closed__17_once, _init_lp_semantics_PS_instReprReversal_repr___redArg___closed__17);
v___x_103_ = lean_nat_to_int(v___x_102_);
return v___x_103_;
}
}
LEAN_EXPORT lean_object* lp_semantics_PS_instReprReversal_repr___redArg(lean_object* v_x_108_){
_start:
{
lean_object* v_step_109_; uint8_t v_certain_110_; lean_object* v_goneWith_111_; lean_object* v_backWith_112_; lean_object* v___x_113_; lean_object* v___x_114_; lean_object* v___x_115_; lean_object* v___x_116_; lean_object* v___x_117_; lean_object* v___x_118_; uint8_t v___x_119_; lean_object* v___x_120_; lean_object* v___x_121_; lean_object* v___x_122_; lean_object* v___x_123_; lean_object* v___x_124_; lean_object* v___x_125_; lean_object* v___x_126_; lean_object* v___x_127_; lean_object* v___x_128_; lean_object* v___x_129_; lean_object* v___x_130_; lean_object* v___x_131_; lean_object* v___x_132_; lean_object* v___x_133_; lean_object* v___x_134_; lean_object* v___x_135_; lean_object* v___x_136_; lean_object* v___x_137_; lean_object* v___x_138_; lean_object* v___x_139_; lean_object* v___x_140_; lean_object* v___x_141_; lean_object* v___x_142_; lean_object* v___x_143_; lean_object* v___x_144_; lean_object* v___x_145_; lean_object* v___x_146_; lean_object* v___x_147_; lean_object* v___x_148_; lean_object* v___x_149_; lean_object* v___x_150_; lean_object* v___x_151_; lean_object* v___x_152_; lean_object* v___x_153_; lean_object* v___x_154_; lean_object* v___x_155_; lean_object* v___x_156_; lean_object* v___x_157_; lean_object* v___x_158_; lean_object* v___x_159_; 
v_step_109_ = lean_ctor_get(v_x_108_, 0);
lean_inc(v_step_109_);
v_certain_110_ = lean_ctor_get_uint8(v_x_108_, sizeof(void*)*3);
v_goneWith_111_ = lean_ctor_get(v_x_108_, 1);
lean_inc(v_goneWith_111_);
v_backWith_112_ = lean_ctor_get(v_x_108_, 2);
lean_inc(v_backWith_112_);
lean_dec_ref(v_x_108_);
v___x_113_ = ((lean_object*)(lp_semantics_PS_instReprReversal_repr___redArg___closed__5));
v___x_114_ = ((lean_object*)(lp_semantics_PS_instReprReversal_repr___redArg___closed__6));
v___x_115_ = lean_obj_once(&lp_semantics_PS_instReprReversal_repr___redArg___closed__7, &lp_semantics_PS_instReprReversal_repr___redArg___closed__7_once, _init_lp_semantics_PS_instReprReversal_repr___redArg___closed__7);
v___x_116_ = l_Nat_reprFast(v_step_109_);
v___x_117_ = lean_alloc_ctor(3, 1, 0);
lean_ctor_set(v___x_117_, 0, v___x_116_);
v___x_118_ = lean_alloc_ctor(4, 2, 0);
lean_ctor_set(v___x_118_, 0, v___x_115_);
lean_ctor_set(v___x_118_, 1, v___x_117_);
v___x_119_ = 0;
v___x_120_ = lean_alloc_ctor(6, 1, 1);
lean_ctor_set(v___x_120_, 0, v___x_118_);
lean_ctor_set_uint8(v___x_120_, sizeof(void*)*1, v___x_119_);
v___x_121_ = lean_alloc_ctor(5, 2, 0);
lean_ctor_set(v___x_121_, 0, v___x_114_);
lean_ctor_set(v___x_121_, 1, v___x_120_);
v___x_122_ = ((lean_object*)(lp_semantics_List_repr___at___00PS_instReprReversal_repr_spec__0___redArg___closed__4));
v___x_123_ = lean_alloc_ctor(5, 2, 0);
lean_ctor_set(v___x_123_, 0, v___x_121_);
lean_ctor_set(v___x_123_, 1, v___x_122_);
v___x_124_ = lean_box(1);
v___x_125_ = lean_alloc_ctor(5, 2, 0);
lean_ctor_set(v___x_125_, 0, v___x_123_);
lean_ctor_set(v___x_125_, 1, v___x_124_);
v___x_126_ = ((lean_object*)(lp_semantics_PS_instReprReversal_repr___redArg___closed__9));
v___x_127_ = lean_alloc_ctor(5, 2, 0);
lean_ctor_set(v___x_127_, 0, v___x_125_);
lean_ctor_set(v___x_127_, 1, v___x_126_);
v___x_128_ = lean_alloc_ctor(5, 2, 0);
lean_ctor_set(v___x_128_, 0, v___x_127_);
lean_ctor_set(v___x_128_, 1, v___x_113_);
v___x_129_ = lean_obj_once(&lp_semantics_PS_instReprReversal_repr___redArg___closed__10, &lp_semantics_PS_instReprReversal_repr___redArg___closed__10_once, _init_lp_semantics_PS_instReprReversal_repr___redArg___closed__10);
v___x_130_ = l_Bool_repr___redArg(v_certain_110_);
v___x_131_ = lean_alloc_ctor(4, 2, 0);
lean_ctor_set(v___x_131_, 0, v___x_129_);
lean_ctor_set(v___x_131_, 1, v___x_130_);
v___x_132_ = lean_alloc_ctor(6, 1, 1);
lean_ctor_set(v___x_132_, 0, v___x_131_);
lean_ctor_set_uint8(v___x_132_, sizeof(void*)*1, v___x_119_);
v___x_133_ = lean_alloc_ctor(5, 2, 0);
lean_ctor_set(v___x_133_, 0, v___x_128_);
lean_ctor_set(v___x_133_, 1, v___x_132_);
v___x_134_ = lean_alloc_ctor(5, 2, 0);
lean_ctor_set(v___x_134_, 0, v___x_133_);
lean_ctor_set(v___x_134_, 1, v___x_122_);
v___x_135_ = lean_alloc_ctor(5, 2, 0);
lean_ctor_set(v___x_135_, 0, v___x_134_);
lean_ctor_set(v___x_135_, 1, v___x_124_);
v___x_136_ = ((lean_object*)(lp_semantics_PS_instReprReversal_repr___redArg___closed__12));
v___x_137_ = lean_alloc_ctor(5, 2, 0);
lean_ctor_set(v___x_137_, 0, v___x_135_);
lean_ctor_set(v___x_137_, 1, v___x_136_);
v___x_138_ = lean_alloc_ctor(5, 2, 0);
lean_ctor_set(v___x_138_, 0, v___x_137_);
lean_ctor_set(v___x_138_, 1, v___x_113_);
v___x_139_ = lean_obj_once(&lp_semantics_PS_instReprReversal_repr___redArg___closed__13, &lp_semantics_PS_instReprReversal_repr___redArg___closed__13_once, _init_lp_semantics_PS_instReprReversal_repr___redArg___closed__13);
v___x_140_ = lp_semantics_List_repr___at___00PS_instReprReversal_repr_spec__0___redArg(v_goneWith_111_);
v___x_141_ = lean_alloc_ctor(4, 2, 0);
lean_ctor_set(v___x_141_, 0, v___x_139_);
lean_ctor_set(v___x_141_, 1, v___x_140_);
v___x_142_ = lean_alloc_ctor(6, 1, 1);
lean_ctor_set(v___x_142_, 0, v___x_141_);
lean_ctor_set_uint8(v___x_142_, sizeof(void*)*1, v___x_119_);
v___x_143_ = lean_alloc_ctor(5, 2, 0);
lean_ctor_set(v___x_143_, 0, v___x_138_);
lean_ctor_set(v___x_143_, 1, v___x_142_);
v___x_144_ = lean_alloc_ctor(5, 2, 0);
lean_ctor_set(v___x_144_, 0, v___x_143_);
lean_ctor_set(v___x_144_, 1, v___x_122_);
v___x_145_ = lean_alloc_ctor(5, 2, 0);
lean_ctor_set(v___x_145_, 0, v___x_144_);
lean_ctor_set(v___x_145_, 1, v___x_124_);
v___x_146_ = ((lean_object*)(lp_semantics_PS_instReprReversal_repr___redArg___closed__15));
v___x_147_ = lean_alloc_ctor(5, 2, 0);
lean_ctor_set(v___x_147_, 0, v___x_145_);
lean_ctor_set(v___x_147_, 1, v___x_146_);
v___x_148_ = lean_alloc_ctor(5, 2, 0);
lean_ctor_set(v___x_148_, 0, v___x_147_);
lean_ctor_set(v___x_148_, 1, v___x_113_);
v___x_149_ = lp_semantics_List_repr___at___00PS_instReprReversal_repr_spec__0___redArg(v_backWith_112_);
v___x_150_ = lean_alloc_ctor(4, 2, 0);
lean_ctor_set(v___x_150_, 0, v___x_139_);
lean_ctor_set(v___x_150_, 1, v___x_149_);
v___x_151_ = lean_alloc_ctor(6, 1, 1);
lean_ctor_set(v___x_151_, 0, v___x_150_);
lean_ctor_set_uint8(v___x_151_, sizeof(void*)*1, v___x_119_);
v___x_152_ = lean_alloc_ctor(5, 2, 0);
lean_ctor_set(v___x_152_, 0, v___x_148_);
lean_ctor_set(v___x_152_, 1, v___x_151_);
v___x_153_ = lean_obj_once(&lp_semantics_PS_instReprReversal_repr___redArg___closed__18, &lp_semantics_PS_instReprReversal_repr___redArg___closed__18_once, _init_lp_semantics_PS_instReprReversal_repr___redArg___closed__18);
v___x_154_ = ((lean_object*)(lp_semantics_PS_instReprReversal_repr___redArg___closed__19));
v___x_155_ = lean_alloc_ctor(5, 2, 0);
lean_ctor_set(v___x_155_, 0, v___x_154_);
lean_ctor_set(v___x_155_, 1, v___x_152_);
v___x_156_ = ((lean_object*)(lp_semantics_PS_instReprReversal_repr___redArg___closed__20));
v___x_157_ = lean_alloc_ctor(5, 2, 0);
lean_ctor_set(v___x_157_, 0, v___x_155_);
lean_ctor_set(v___x_157_, 1, v___x_156_);
v___x_158_ = lean_alloc_ctor(4, 2, 0);
lean_ctor_set(v___x_158_, 0, v___x_153_);
lean_ctor_set(v___x_158_, 1, v___x_157_);
v___x_159_ = lean_alloc_ctor(6, 1, 1);
lean_ctor_set(v___x_159_, 0, v___x_158_);
lean_ctor_set_uint8(v___x_159_, sizeof(void*)*1, v___x_119_);
return v___x_159_;
}
}
LEAN_EXPORT lean_object* lp_semantics_PS_instReprReversal_repr(lean_object* v_x_160_, lean_object* v_prec_161_){
_start:
{
lean_object* v___x_162_; 
v___x_162_ = lp_semantics_PS_instReprReversal_repr___redArg(v_x_160_);
return v___x_162_;
}
}
LEAN_EXPORT lean_object* lp_semantics_PS_instReprReversal_repr___boxed(lean_object* v_x_163_, lean_object* v_prec_164_){
_start:
{
lean_object* v_res_165_; 
v_res_165_ = lp_semantics_PS_instReprReversal_repr(v_x_163_, v_prec_164_);
lean_dec(v_prec_164_);
return v_res_165_;
}
}
LEAN_EXPORT lean_object* lp_semantics_List_repr___at___00PS_instReprReversal_repr_spec__0(lean_object* v_a_166_, lean_object* v_n_167_){
_start:
{
lean_object* v___x_168_; 
v___x_168_ = lp_semantics_List_repr___at___00PS_instReprReversal_repr_spec__0___redArg(v_a_166_);
return v___x_168_;
}
}
LEAN_EXPORT lean_object* lp_semantics_List_repr___at___00PS_instReprReversal_repr_spec__0___boxed(lean_object* v_a_169_, lean_object* v_n_170_){
_start:
{
lean_object* v_res_171_; 
v_res_171_ = lp_semantics_List_repr___at___00PS_instReprReversal_repr_spec__0(v_a_169_, v_n_170_);
lean_dec(v_n_170_);
return v_res_171_;
}
}
LEAN_EXPORT lean_object* lp_semantics_PS_Told_ctorIdx___impl(lean_object* v_x_174_){
_start:
{
lean_object* v___x_175_; 
v___x_175_ = lean_obj_tag_nat(v_x_174_);
return v___x_175_;
}
}
LEAN_EXPORT lean_object* lp_semantics_PS_Told_ctorIdx___impl___boxed(lean_object* v_x_176_){
_start:
{
lean_object* v_res_177_; 
v_res_177_ = lp_semantics_PS_Told_ctorIdx___impl(v_x_176_);
lean_dec(v_x_176_);
return v_res_177_;
}
}
LEAN_EXPORT lean_object* lp_semantics_PS_Told_ctorElim___redArg(lean_object* v_t_178_, lean_object* v_k_179_){
_start:
{
if (lean_obj_tag(v_t_178_) == 0)
{
return v_k_179_;
}
else
{
lean_object* v_parts_180_; lean_object* v_stops_181_; lean_object* v___x_182_; 
v_parts_180_ = lean_ctor_get(v_t_178_, 0);
lean_inc(v_parts_180_);
v_stops_181_ = lean_ctor_get(v_t_178_, 1);
lean_inc(v_stops_181_);
lean_dec_ref_known(v_t_178_, 2);
v___x_182_ = lean_apply_2(v_k_179_, v_parts_180_, v_stops_181_);
return v___x_182_;
}
}
}
LEAN_EXPORT lean_object* lp_semantics_PS_Told_ctorElim(lean_object* v_motive_183_, lean_object* v_ctorIdx_184_, lean_object* v_t_185_, lean_object* v_h_186_, lean_object* v_k_187_){
_start:
{
lean_object* v___x_188_; 
v___x_188_ = lp_semantics_PS_Told_ctorElim___redArg(v_t_185_, v_k_187_);
return v___x_188_;
}
}
LEAN_EXPORT lean_object* lp_semantics_PS_Told_ctorElim___boxed(lean_object* v_motive_189_, lean_object* v_ctorIdx_190_, lean_object* v_t_191_, lean_object* v_h_192_, lean_object* v_k_193_){
_start:
{
lean_object* v_res_194_; 
v_res_194_ = lp_semantics_PS_Told_ctorElim(v_motive_189_, v_ctorIdx_190_, v_t_191_, v_h_192_, v_k_193_);
lean_dec(v_ctorIdx_190_);
return v_res_194_;
}
}
LEAN_EXPORT lean_object* lp_semantics_PS_Told_recorded_elim___redArg(lean_object* v_t_195_, lean_object* v_recorded_196_){
_start:
{
lean_object* v___x_197_; 
v___x_197_ = lp_semantics_PS_Told_ctorElim___redArg(v_t_195_, v_recorded_196_);
return v___x_197_;
}
}
LEAN_EXPORT lean_object* lp_semantics_PS_Told_recorded_elim(lean_object* v_motive_198_, lean_object* v_t_199_, lean_object* v_h_200_, lean_object* v_recorded_201_){
_start:
{
lean_object* v___x_202_; 
v___x_202_ = lp_semantics_PS_Told_ctorElim___redArg(v_t_199_, v_recorded_201_);
return v___x_202_;
}
}
LEAN_EXPORT lean_object* lp_semantics_PS_Told_undo_elim___redArg(lean_object* v_t_203_, lean_object* v_undo_204_){
_start:
{
lean_object* v___x_205_; 
v___x_205_ = lp_semantics_PS_Told_ctorElim___redArg(v_t_203_, v_undo_204_);
return v___x_205_;
}
}
LEAN_EXPORT lean_object* lp_semantics_PS_Told_undo_elim(lean_object* v_motive_206_, lean_object* v_t_207_, lean_object* v_h_208_, lean_object* v_undo_209_){
_start:
{
lean_object* v___x_210_; 
v___x_210_ = lp_semantics_PS_Told_ctorElim___redArg(v_t_207_, v_undo_209_);
return v___x_210_;
}
}
LEAN_EXPORT lean_object* lp_semantics_List_foldl___at___00List_foldl___at___00Std_Format_joinSep___at___00List_repr___at___00PS_instReprTold_repr_spec__0_spec__0_spec__1_spec__2(lean_object* v_x_211_, lean_object* v_x_212_, lean_object* v_x_213_){
_start:
{
if (lean_obj_tag(v_x_213_) == 0)
{
lean_dec(v_x_211_);
return v_x_212_;
}
else
{
lean_object* v_head_214_; lean_object* v_tail_215_; lean_object* v___x_217_; uint8_t v_isShared_218_; uint8_t v_isSharedCheck_225_; 
v_head_214_ = lean_ctor_get(v_x_213_, 0);
v_tail_215_ = lean_ctor_get(v_x_213_, 1);
v_isSharedCheck_225_ = !lean_is_exclusive(v_x_213_);
if (v_isSharedCheck_225_ == 0)
{
v___x_217_ = v_x_213_;
v_isShared_218_ = v_isSharedCheck_225_;
goto v_resetjp_216_;
}
else
{
lean_inc(v_tail_215_);
lean_inc(v_head_214_);
lean_dec(v_x_213_);
v___x_217_ = lean_box(0);
v_isShared_218_ = v_isSharedCheck_225_;
goto v_resetjp_216_;
}
v_resetjp_216_:
{
lean_object* v___x_220_; 
lean_inc(v_x_211_);
if (v_isShared_218_ == 0)
{
lean_ctor_set_tag(v___x_217_, 5);
lean_ctor_set(v___x_217_, 1, v_x_211_);
lean_ctor_set(v___x_217_, 0, v_x_212_);
v___x_220_ = v___x_217_;
goto v_reusejp_219_;
}
else
{
lean_object* v_reuseFailAlloc_224_; 
v_reuseFailAlloc_224_ = lean_alloc_ctor(5, 2, 0);
lean_ctor_set(v_reuseFailAlloc_224_, 0, v_x_212_);
lean_ctor_set(v_reuseFailAlloc_224_, 1, v_x_211_);
v___x_220_ = v_reuseFailAlloc_224_;
goto v_reusejp_219_;
}
v_reusejp_219_:
{
lean_object* v___x_221_; lean_object* v___x_222_; 
v___x_221_ = lp_semantics_PS_instReprReversal_repr___redArg(v_head_214_);
v___x_222_ = lean_alloc_ctor(5, 2, 0);
lean_ctor_set(v___x_222_, 0, v___x_220_);
lean_ctor_set(v___x_222_, 1, v___x_221_);
v_x_212_ = v___x_222_;
v_x_213_ = v_tail_215_;
goto _start;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_semantics_List_foldl___at___00Std_Format_joinSep___at___00List_repr___at___00PS_instReprTold_repr_spec__0_spec__0_spec__1(lean_object* v_x_226_, lean_object* v_x_227_, lean_object* v_x_228_){
_start:
{
if (lean_obj_tag(v_x_228_) == 0)
{
lean_dec(v_x_226_);
return v_x_227_;
}
else
{
lean_object* v_head_229_; lean_object* v_tail_230_; lean_object* v___x_232_; uint8_t v_isShared_233_; uint8_t v_isSharedCheck_240_; 
v_head_229_ = lean_ctor_get(v_x_228_, 0);
v_tail_230_ = lean_ctor_get(v_x_228_, 1);
v_isSharedCheck_240_ = !lean_is_exclusive(v_x_228_);
if (v_isSharedCheck_240_ == 0)
{
v___x_232_ = v_x_228_;
v_isShared_233_ = v_isSharedCheck_240_;
goto v_resetjp_231_;
}
else
{
lean_inc(v_tail_230_);
lean_inc(v_head_229_);
lean_dec(v_x_228_);
v___x_232_ = lean_box(0);
v_isShared_233_ = v_isSharedCheck_240_;
goto v_resetjp_231_;
}
v_resetjp_231_:
{
lean_object* v___x_235_; 
lean_inc(v_x_226_);
if (v_isShared_233_ == 0)
{
lean_ctor_set_tag(v___x_232_, 5);
lean_ctor_set(v___x_232_, 1, v_x_226_);
lean_ctor_set(v___x_232_, 0, v_x_227_);
v___x_235_ = v___x_232_;
goto v_reusejp_234_;
}
else
{
lean_object* v_reuseFailAlloc_239_; 
v_reuseFailAlloc_239_ = lean_alloc_ctor(5, 2, 0);
lean_ctor_set(v_reuseFailAlloc_239_, 0, v_x_227_);
lean_ctor_set(v_reuseFailAlloc_239_, 1, v_x_226_);
v___x_235_ = v_reuseFailAlloc_239_;
goto v_reusejp_234_;
}
v_reusejp_234_:
{
lean_object* v___x_236_; lean_object* v___x_237_; lean_object* v___x_238_; 
v___x_236_ = lp_semantics_PS_instReprReversal_repr___redArg(v_head_229_);
v___x_237_ = lean_alloc_ctor(5, 2, 0);
lean_ctor_set(v___x_237_, 0, v___x_235_);
lean_ctor_set(v___x_237_, 1, v___x_236_);
v___x_238_ = lp_semantics_List_foldl___at___00List_foldl___at___00Std_Format_joinSep___at___00List_repr___at___00PS_instReprTold_repr_spec__0_spec__0_spec__1_spec__2(v_x_226_, v___x_237_, v_tail_230_);
return v___x_238_;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_semantics_Std_Format_joinSep___at___00List_repr___at___00PS_instReprTold_repr_spec__0_spec__0(lean_object* v_x_241_, lean_object* v_x_242_){
_start:
{
if (lean_obj_tag(v_x_241_) == 0)
{
lean_object* v___x_243_; 
lean_dec(v_x_242_);
v___x_243_ = lean_box(0);
return v___x_243_;
}
else
{
lean_object* v_tail_244_; 
v_tail_244_ = lean_ctor_get(v_x_241_, 1);
if (lean_obj_tag(v_tail_244_) == 0)
{
lean_object* v_head_245_; lean_object* v___x_246_; 
lean_dec(v_x_242_);
v_head_245_ = lean_ctor_get(v_x_241_, 0);
lean_inc(v_head_245_);
lean_dec_ref_known(v_x_241_, 2);
v___x_246_ = lp_semantics_PS_instReprReversal_repr___redArg(v_head_245_);
return v___x_246_;
}
else
{
lean_object* v_head_247_; lean_object* v___x_248_; lean_object* v___x_249_; 
lean_inc(v_tail_244_);
v_head_247_ = lean_ctor_get(v_x_241_, 0);
lean_inc(v_head_247_);
lean_dec_ref_known(v_x_241_, 2);
v___x_248_ = lp_semantics_PS_instReprReversal_repr___redArg(v_head_247_);
v___x_249_ = lp_semantics_List_foldl___at___00Std_Format_joinSep___at___00List_repr___at___00PS_instReprTold_repr_spec__0_spec__0_spec__1(v_x_242_, v___x_248_, v_tail_244_);
return v___x_249_;
}
}
}
}
LEAN_EXPORT lean_object* lp_semantics_List_repr___at___00PS_instReprTold_repr_spec__0___redArg(lean_object* v_a_250_){
_start:
{
if (lean_obj_tag(v_a_250_) == 0)
{
lean_object* v___x_251_; 
v___x_251_ = ((lean_object*)(lp_semantics_List_repr___at___00PS_instReprReversal_repr_spec__0___redArg___closed__1));
return v___x_251_;
}
else
{
lean_object* v___x_252_; lean_object* v___x_253_; lean_object* v___x_254_; lean_object* v___x_255_; lean_object* v___x_256_; lean_object* v___x_257_; lean_object* v___x_258_; lean_object* v___x_259_; uint8_t v___x_260_; lean_object* v___x_261_; 
v___x_252_ = ((lean_object*)(lp_semantics_List_repr___at___00PS_instReprReversal_repr_spec__0___redArg___closed__5));
v___x_253_ = lp_semantics_Std_Format_joinSep___at___00List_repr___at___00PS_instReprTold_repr_spec__0_spec__0(v_a_250_, v___x_252_);
v___x_254_ = lean_obj_once(&lp_semantics_List_repr___at___00PS_instReprReversal_repr_spec__0___redArg___closed__8, &lp_semantics_List_repr___at___00PS_instReprReversal_repr_spec__0___redArg___closed__8_once, _init_lp_semantics_List_repr___at___00PS_instReprReversal_repr_spec__0___redArg___closed__8);
v___x_255_ = ((lean_object*)(lp_semantics_List_repr___at___00PS_instReprReversal_repr_spec__0___redArg___closed__9));
v___x_256_ = lean_alloc_ctor(5, 2, 0);
lean_ctor_set(v___x_256_, 0, v___x_255_);
lean_ctor_set(v___x_256_, 1, v___x_253_);
v___x_257_ = ((lean_object*)(lp_semantics_List_repr___at___00PS_instReprReversal_repr_spec__0___redArg___closed__10));
v___x_258_ = lean_alloc_ctor(5, 2, 0);
lean_ctor_set(v___x_258_, 0, v___x_256_);
lean_ctor_set(v___x_258_, 1, v___x_257_);
v___x_259_ = lean_alloc_ctor(4, 2, 0);
lean_ctor_set(v___x_259_, 0, v___x_254_);
lean_ctor_set(v___x_259_, 1, v___x_258_);
v___x_260_ = 0;
v___x_261_ = lean_alloc_ctor(6, 1, 1);
lean_ctor_set(v___x_261_, 0, v___x_259_);
lean_ctor_set_uint8(v___x_261_, sizeof(void*)*1, v___x_260_);
return v___x_261_;
}
}
}
static lean_object* _init_lp_semantics_PS_instReprTold_repr___closed__2(void){
_start:
{
lean_object* v___x_265_; lean_object* v___x_266_; 
v___x_265_ = lean_unsigned_to_nat(2u);
v___x_266_ = lean_nat_to_int(v___x_265_);
return v___x_266_;
}
}
static lean_object* _init_lp_semantics_PS_instReprTold_repr___closed__3(void){
_start:
{
lean_object* v___x_267_; lean_object* v___x_268_; 
v___x_267_ = lean_unsigned_to_nat(1u);
v___x_268_ = lean_nat_to_int(v___x_267_);
return v___x_268_;
}
}
LEAN_EXPORT lean_object* lp_semantics_PS_instReprTold_repr(lean_object* v_x_275_, lean_object* v_prec_276_){
_start:
{
lean_object* v___y_278_; 
if (lean_obj_tag(v_x_275_) == 0)
{
lean_object* v___x_284_; uint8_t v___x_285_; 
v___x_284_ = lean_unsigned_to_nat(1024u);
v___x_285_ = lean_nat_dec_le(v___x_284_, v_prec_276_);
if (v___x_285_ == 0)
{
lean_object* v___x_286_; 
v___x_286_ = lean_obj_once(&lp_semantics_PS_instReprTold_repr___closed__2, &lp_semantics_PS_instReprTold_repr___closed__2_once, _init_lp_semantics_PS_instReprTold_repr___closed__2);
v___y_278_ = v___x_286_;
goto v___jp_277_;
}
else
{
lean_object* v___x_287_; 
v___x_287_ = lean_obj_once(&lp_semantics_PS_instReprTold_repr___closed__3, &lp_semantics_PS_instReprTold_repr___closed__3_once, _init_lp_semantics_PS_instReprTold_repr___closed__3);
v___y_278_ = v___x_287_;
goto v___jp_277_;
}
}
else
{
lean_object* v_parts_288_; lean_object* v_stops_289_; lean_object* v___x_291_; uint8_t v_isShared_292_; uint8_t v_isSharedCheck_312_; 
v_parts_288_ = lean_ctor_get(v_x_275_, 0);
v_stops_289_ = lean_ctor_get(v_x_275_, 1);
v_isSharedCheck_312_ = !lean_is_exclusive(v_x_275_);
if (v_isSharedCheck_312_ == 0)
{
v___x_291_ = v_x_275_;
v_isShared_292_ = v_isSharedCheck_312_;
goto v_resetjp_290_;
}
else
{
lean_inc(v_stops_289_);
lean_inc(v_parts_288_);
lean_dec(v_x_275_);
v___x_291_ = lean_box(0);
v_isShared_292_ = v_isSharedCheck_312_;
goto v_resetjp_290_;
}
v_resetjp_290_:
{
lean_object* v___y_294_; lean_object* v___x_308_; uint8_t v___x_309_; 
v___x_308_ = lean_unsigned_to_nat(1024u);
v___x_309_ = lean_nat_dec_le(v___x_308_, v_prec_276_);
if (v___x_309_ == 0)
{
lean_object* v___x_310_; 
v___x_310_ = lean_obj_once(&lp_semantics_PS_instReprTold_repr___closed__2, &lp_semantics_PS_instReprTold_repr___closed__2_once, _init_lp_semantics_PS_instReprTold_repr___closed__2);
v___y_294_ = v___x_310_;
goto v___jp_293_;
}
else
{
lean_object* v___x_311_; 
v___x_311_ = lean_obj_once(&lp_semantics_PS_instReprTold_repr___closed__3, &lp_semantics_PS_instReprTold_repr___closed__3_once, _init_lp_semantics_PS_instReprTold_repr___closed__3);
v___y_294_ = v___x_311_;
goto v___jp_293_;
}
v___jp_293_:
{
lean_object* v___x_295_; lean_object* v___x_296_; lean_object* v___x_297_; lean_object* v___x_299_; 
v___x_295_ = lean_box(1);
v___x_296_ = ((lean_object*)(lp_semantics_PS_instReprTold_repr___closed__6));
v___x_297_ = lp_semantics_List_repr___at___00PS_instReprTold_repr_spec__0___redArg(v_parts_288_);
if (v_isShared_292_ == 0)
{
lean_ctor_set_tag(v___x_291_, 5);
lean_ctor_set(v___x_291_, 1, v___x_297_);
lean_ctor_set(v___x_291_, 0, v___x_296_);
v___x_299_ = v___x_291_;
goto v_reusejp_298_;
}
else
{
lean_object* v_reuseFailAlloc_307_; 
v_reuseFailAlloc_307_ = lean_alloc_ctor(5, 2, 0);
lean_ctor_set(v_reuseFailAlloc_307_, 0, v___x_296_);
lean_ctor_set(v_reuseFailAlloc_307_, 1, v___x_297_);
v___x_299_ = v_reuseFailAlloc_307_;
goto v_reusejp_298_;
}
v_reusejp_298_:
{
lean_object* v___x_300_; lean_object* v___x_301_; lean_object* v___x_302_; lean_object* v___x_303_; uint8_t v___x_304_; lean_object* v___x_305_; lean_object* v___x_306_; 
v___x_300_ = lean_alloc_ctor(5, 2, 0);
lean_ctor_set(v___x_300_, 0, v___x_299_);
lean_ctor_set(v___x_300_, 1, v___x_295_);
v___x_301_ = lp_semantics_List_repr_x27___at___00PS_instReprUndone_repr_spec__0___redArg(v_stops_289_);
v___x_302_ = lean_alloc_ctor(5, 2, 0);
lean_ctor_set(v___x_302_, 0, v___x_300_);
lean_ctor_set(v___x_302_, 1, v___x_301_);
lean_inc(v___y_294_);
v___x_303_ = lean_alloc_ctor(4, 2, 0);
lean_ctor_set(v___x_303_, 0, v___y_294_);
lean_ctor_set(v___x_303_, 1, v___x_302_);
v___x_304_ = 0;
v___x_305_ = lean_alloc_ctor(6, 1, 1);
lean_ctor_set(v___x_305_, 0, v___x_303_);
lean_ctor_set_uint8(v___x_305_, sizeof(void*)*1, v___x_304_);
v___x_306_ = l_Repr_addAppParen(v___x_305_, v_prec_276_);
return v___x_306_;
}
}
}
}
v___jp_277_:
{
lean_object* v___x_279_; lean_object* v___x_280_; uint8_t v___x_281_; lean_object* v___x_282_; lean_object* v___x_283_; 
v___x_279_ = ((lean_object*)(lp_semantics_PS_instReprTold_repr___closed__1));
lean_inc(v___y_278_);
v___x_280_ = lean_alloc_ctor(4, 2, 0);
lean_ctor_set(v___x_280_, 0, v___y_278_);
lean_ctor_set(v___x_280_, 1, v___x_279_);
v___x_281_ = 0;
v___x_282_ = lean_alloc_ctor(6, 1, 1);
lean_ctor_set(v___x_282_, 0, v___x_280_);
lean_ctor_set_uint8(v___x_282_, sizeof(void*)*1, v___x_281_);
v___x_283_ = l_Repr_addAppParen(v___x_282_, v_prec_276_);
return v___x_283_;
}
}
}
LEAN_EXPORT lean_object* lp_semantics_PS_instReprTold_repr___boxed(lean_object* v_x_313_, lean_object* v_prec_314_){
_start:
{
lean_object* v_res_315_; 
v_res_315_ = lp_semantics_PS_instReprTold_repr(v_x_313_, v_prec_314_);
lean_dec(v_prec_314_);
return v_res_315_;
}
}
LEAN_EXPORT lean_object* lp_semantics_List_repr___at___00PS_instReprTold_repr_spec__0(lean_object* v_a_316_, lean_object* v_n_317_){
_start:
{
lean_object* v___x_318_; 
v___x_318_ = lp_semantics_List_repr___at___00PS_instReprTold_repr_spec__0___redArg(v_a_316_);
return v___x_318_;
}
}
LEAN_EXPORT lean_object* lp_semantics_List_repr___at___00PS_instReprTold_repr_spec__0___boxed(lean_object* v_a_319_, lean_object* v_n_320_){
_start:
{
lean_object* v_res_321_; 
v_res_321_ = lp_semantics_List_repr___at___00PS_instReprTold_repr_spec__0(v_a_319_, v_n_320_);
lean_dec(v_n_320_);
return v_res_321_;
}
}
LEAN_EXPORT uint8_t lp_semantics_PS_isDoneBy(lean_object* v_p_325_, lean_object* v_i_326_, lean_object* v_j_327_){
_start:
{
uint8_t v___x_328_; 
lean_inc(v_j_327_);
lean_inc(v_i_326_);
v___x_328_ = lp_semantics_PS_before(v_p_325_, v_i_326_, v_j_327_);
if (v___x_328_ == 0)
{
lean_dec(v_j_327_);
lean_dec(v_i_326_);
return v___x_328_;
}
else
{
lean_object* v___x_329_; uint8_t v___x_330_; 
v___x_329_ = ((lean_object*)(lp_semantics_PS_isDoneBy___closed__0));
v___x_330_ = lp_semantics_PS_both_x3f(v_p_325_, v_i_326_, v_j_327_, v___x_329_);
return v___x_330_;
}
}
}
LEAN_EXPORT lean_object* lp_semantics_PS_isDoneBy___boxed(lean_object* v_p_331_, lean_object* v_i_332_, lean_object* v_j_333_){
_start:
{
uint8_t v_res_334_; lean_object* v_r_335_; 
v_res_334_ = lp_semantics_PS_isDoneBy(v_p_331_, v_i_332_, v_j_333_);
lean_dec(v_p_331_);
v_r_335_ = lean_box(v_res_334_);
return v_r_335_;
}
}
LEAN_EXPORT lean_object* lp_semantics_List_filterTR_loop___at___00PS_possible_spec__0(lean_object* v_f_338_, lean_object* v_p_339_, lean_object* v_a_340_, lean_object* v_a_341_){
_start:
{
if (lean_obj_tag(v_a_340_) == 0)
{
lean_object* v___x_342_; 
lean_dec(v_f_338_);
v___x_342_ = l_List_reverse___redArg(v_a_341_);
return v___x_342_;
}
else
{
lean_object* v_head_343_; lean_object* v_tail_344_; lean_object* v___x_346_; uint8_t v_isShared_347_; uint8_t v_isSharedCheck_362_; 
v_head_343_ = lean_ctor_get(v_a_340_, 0);
v_tail_344_ = lean_ctor_get(v_a_340_, 1);
v_isSharedCheck_362_ = !lean_is_exclusive(v_a_340_);
if (v_isSharedCheck_362_ == 0)
{
v___x_346_ = v_a_340_;
v_isShared_347_ = v_isSharedCheck_362_;
goto v_resetjp_345_;
}
else
{
lean_inc(v_tail_344_);
lean_inc(v_head_343_);
lean_dec(v_a_340_);
v___x_346_ = lean_box(0);
v_isShared_347_ = v_isSharedCheck_362_;
goto v_resetjp_345_;
}
v_resetjp_345_:
{
uint8_t v___x_348_; 
v___x_348_ = lean_nat_dec_eq(v_head_343_, v_f_338_);
if (v___x_348_ == 0)
{
lean_object* v___f_349_; uint8_t v___x_350_; 
v___f_349_ = ((lean_object*)(lp_semantics_List_filterTR_loop___at___00PS_possible_spec__0___closed__0));
lean_inc(v_head_343_);
v___x_350_ = lp_semantics_PS_at_x3f(v_p_339_, v_head_343_, v___f_349_);
if (v___x_350_ == 0)
{
lean_del_object(v___x_346_);
lean_dec(v_head_343_);
v_a_340_ = v_tail_344_;
goto _start;
}
else
{
uint8_t v___x_352_; 
lean_inc(v_head_343_);
lean_inc(v_f_338_);
v___x_352_ = lp_semantics_PS_before(v_p_339_, v_f_338_, v_head_343_);
if (v___x_352_ == 0)
{
lean_object* v___x_353_; uint8_t v___x_354_; 
v___x_353_ = ((lean_object*)(lp_semantics_List_filterTR_loop___at___00PS_possible_spec__0___closed__1));
lean_inc(v_f_338_);
lean_inc(v_head_343_);
v___x_354_ = lp_semantics_PS_both_x3f(v_p_339_, v_head_343_, v_f_338_, v___x_353_);
if (v___x_354_ == 0)
{
lean_object* v___x_356_; 
if (v_isShared_347_ == 0)
{
lean_ctor_set(v___x_346_, 1, v_a_341_);
v___x_356_ = v___x_346_;
goto v_reusejp_355_;
}
else
{
lean_object* v_reuseFailAlloc_358_; 
v_reuseFailAlloc_358_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v_reuseFailAlloc_358_, 0, v_head_343_);
lean_ctor_set(v_reuseFailAlloc_358_, 1, v_a_341_);
v___x_356_ = v_reuseFailAlloc_358_;
goto v_reusejp_355_;
}
v_reusejp_355_:
{
v_a_340_ = v_tail_344_;
v_a_341_ = v___x_356_;
goto _start;
}
}
else
{
lean_del_object(v___x_346_);
lean_dec(v_head_343_);
v_a_340_ = v_tail_344_;
goto _start;
}
}
else
{
lean_del_object(v___x_346_);
lean_dec(v_head_343_);
v_a_340_ = v_tail_344_;
goto _start;
}
}
}
else
{
lean_del_object(v___x_346_);
lean_dec(v_head_343_);
v_a_340_ = v_tail_344_;
goto _start;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_semantics_List_filterTR_loop___at___00PS_possible_spec__0___boxed(lean_object* v_f_363_, lean_object* v_p_364_, lean_object* v_a_365_, lean_object* v_a_366_){
_start:
{
lean_object* v_res_367_; 
v_res_367_ = lp_semantics_List_filterTR_loop___at___00PS_possible_spec__0(v_f_363_, v_p_364_, v_a_365_, v_a_366_);
lean_dec(v_p_364_);
return v_res_367_;
}
}
LEAN_EXPORT lean_object* lp_semantics_PS_possible(lean_object* v_p_368_, lean_object* v_f_369_){
_start:
{
lean_object* v___x_370_; lean_object* v___x_371_; lean_object* v___x_372_; lean_object* v___x_373_; 
v___x_370_ = l_List_lengthTR___redArg(v_p_368_);
v___x_371_ = l_List_range(v___x_370_);
v___x_372_ = lean_box(0);
v___x_373_ = lp_semantics_List_filterTR_loop___at___00PS_possible_spec__0(v_f_369_, v_p_368_, v___x_371_, v___x_372_);
return v___x_373_;
}
}
LEAN_EXPORT lean_object* lp_semantics_PS_possible___boxed(lean_object* v_p_374_, lean_object* v_f_375_){
_start:
{
lean_object* v_res_376_; 
v_res_376_ = lp_semantics_PS_possible(v_p_374_, v_f_375_);
lean_dec(v_p_374_);
return v_res_376_;
}
}
LEAN_EXPORT lean_object* lp_semantics_List_filterTR_loop___at___00PS_removals_go_spec__1(lean_object* v_p_378_, lean_object* v_a_379_, lean_object* v_a_380_, lean_object* v_a_381_){
_start:
{
if (lean_obj_tag(v_a_380_) == 0)
{
lean_object* v___x_382_; 
lean_dec(v_a_379_);
v___x_382_ = l_List_reverse___redArg(v_a_381_);
return v___x_382_;
}
else
{
lean_object* v_head_383_; lean_object* v_tail_384_; lean_object* v___x_386_; uint8_t v_isShared_387_; uint8_t v_isSharedCheck_397_; 
v_head_383_ = lean_ctor_get(v_a_380_, 0);
v_tail_384_ = lean_ctor_get(v_a_380_, 1);
v_isSharedCheck_397_ = !lean_is_exclusive(v_a_380_);
if (v_isSharedCheck_397_ == 0)
{
v___x_386_ = v_a_380_;
v_isShared_387_ = v_isSharedCheck_397_;
goto v_resetjp_385_;
}
else
{
lean_inc(v_tail_384_);
lean_inc(v_head_383_);
lean_dec(v_a_380_);
v___x_386_ = lean_box(0);
v_isShared_387_ = v_isSharedCheck_397_;
goto v_resetjp_385_;
}
v_resetjp_385_:
{
uint8_t v___x_388_; 
lean_inc(v_a_379_);
lean_inc(v_head_383_);
v___x_388_ = lp_semantics_PS_usesUp(v_p_378_, v_head_383_, v_a_379_);
if (v___x_388_ == 0)
{
lean_del_object(v___x_386_);
lean_dec(v_head_383_);
v_a_380_ = v_tail_384_;
goto _start;
}
else
{
lean_object* v___f_390_; uint8_t v___x_391_; 
v___f_390_ = ((lean_object*)(lp_semantics_List_filterTR_loop___at___00PS_removals_go_spec__1___closed__0));
lean_inc(v_head_383_);
v___x_391_ = lp_semantics_PS_at_x3f(v_p_378_, v_head_383_, v___f_390_);
if (v___x_391_ == 0)
{
lean_object* v___x_393_; 
if (v_isShared_387_ == 0)
{
lean_ctor_set(v___x_386_, 1, v_a_381_);
v___x_393_ = v___x_386_;
goto v_reusejp_392_;
}
else
{
lean_object* v_reuseFailAlloc_395_; 
v_reuseFailAlloc_395_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v_reuseFailAlloc_395_, 0, v_head_383_);
lean_ctor_set(v_reuseFailAlloc_395_, 1, v_a_381_);
v___x_393_ = v_reuseFailAlloc_395_;
goto v_reusejp_392_;
}
v_reusejp_392_:
{
v_a_380_ = v_tail_384_;
v_a_381_ = v___x_393_;
goto _start;
}
}
else
{
lean_del_object(v___x_386_);
lean_dec(v_head_383_);
v_a_380_ = v_tail_384_;
goto _start;
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_semantics_List_filterTR_loop___at___00PS_removals_go_spec__1___boxed(lean_object* v_p_398_, lean_object* v_a_399_, lean_object* v_a_400_, lean_object* v_a_401_){
_start:
{
lean_object* v_res_402_; 
v_res_402_ = lp_semantics_List_filterTR_loop___at___00PS_removals_go_spec__1(v_p_398_, v_a_399_, v_a_400_, v_a_401_);
lean_dec(v_p_398_);
return v_res_402_;
}
}
LEAN_EXPORT lean_object* lp_semantics_List_mapTR_loop___at___00PS_removals_go_spec__0(lean_object* v_k_403_, lean_object* v_a_404_, lean_object* v_a_405_){
_start:
{
if (lean_obj_tag(v_a_404_) == 0)
{
lean_object* v___x_406_; 
lean_dec(v_k_403_);
v___x_406_ = l_List_reverse___redArg(v_a_405_);
return v___x_406_;
}
else
{
lean_object* v_head_407_; lean_object* v_tail_408_; lean_object* v___x_410_; uint8_t v_isShared_411_; uint8_t v_isSharedCheck_417_; 
v_head_407_ = lean_ctor_get(v_a_404_, 0);
v_tail_408_ = lean_ctor_get(v_a_404_, 1);
v_isSharedCheck_417_ = !lean_is_exclusive(v_a_404_);
if (v_isSharedCheck_417_ == 0)
{
v___x_410_ = v_a_404_;
v_isShared_411_ = v_isSharedCheck_417_;
goto v_resetjp_409_;
}
else
{
lean_inc(v_tail_408_);
lean_inc(v_head_407_);
lean_dec(v_a_404_);
v___x_410_ = lean_box(0);
v_isShared_411_ = v_isSharedCheck_417_;
goto v_resetjp_409_;
}
v_resetjp_409_:
{
lean_object* v___x_413_; 
lean_inc(v_k_403_);
if (v_isShared_411_ == 0)
{
lean_ctor_set(v___x_410_, 1, v_head_407_);
lean_ctor_set(v___x_410_, 0, v_k_403_);
v___x_413_ = v___x_410_;
goto v_reusejp_412_;
}
else
{
lean_object* v_reuseFailAlloc_416_; 
v_reuseFailAlloc_416_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v_reuseFailAlloc_416_, 0, v_k_403_);
lean_ctor_set(v_reuseFailAlloc_416_, 1, v_head_407_);
v___x_413_ = v_reuseFailAlloc_416_;
goto v_reusejp_412_;
}
v_reusejp_412_:
{
lean_object* v___x_414_; 
v___x_414_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_414_, 0, v___x_413_);
lean_ctor_set(v___x_414_, 1, v_a_405_);
v_a_404_ = v_tail_408_;
v_a_405_ = v___x_414_;
goto _start;
}
}
}
}
}
LEAN_EXPORT uint8_t lp_semantics___private_Init_Data_List_Impl_0__List_flatMapTR_go___at___00PS_removals_go_spec__2___lam__0(lean_object* v_s_418_, lean_object* v_t_419_){
_start:
{
lean_object* v_gives_420_; lean_object* v___x_421_; uint8_t v___x_422_; 
v_gives_420_ = lean_ctor_get(v_t_419_, 2);
v___x_421_ = lp_semantics_PS_Step_restores(v_s_418_);
v___x_422_ = lp_semantics_List_any___at___00PS_meet_spec__1(v_gives_420_, v___x_421_);
lean_dec(v___x_421_);
return v___x_422_;
}
}
LEAN_EXPORT lean_object* lp_semantics___private_Init_Data_List_Impl_0__List_flatMapTR_go___at___00PS_removals_go_spec__2___lam__0___boxed(lean_object* v_s_423_, lean_object* v_t_424_){
_start:
{
uint8_t v_res_425_; lean_object* v_r_426_; 
v_res_425_ = lp_semantics___private_Init_Data_List_Impl_0__List_flatMapTR_go___at___00PS_removals_go_spec__2___lam__0(v_s_423_, v_t_424_);
lean_dec_ref(v_t_424_);
lean_dec_ref(v_s_423_);
v_r_426_ = lean_box(v_res_425_);
return v_r_426_;
}
}
LEAN_EXPORT lean_object* lp_semantics___private_Init_Data_List_Impl_0__List_flatMapTR_go___at___00PS_removals_go_spec__2(lean_object* v_p_430_, lean_object* v_a_431_, lean_object* v_among_432_, lean_object* v_n_433_, lean_object* v_a_434_, lean_object* v_a_435_){
_start:
{
if (lean_obj_tag(v_a_434_) == 0)
{
lean_object* v___x_436_; 
lean_dec(v_among_432_);
lean_dec(v_a_431_);
v___x_436_ = lean_array_to_list(v_a_435_);
return v___x_436_;
}
else
{
lean_object* v_head_437_; lean_object* v_tail_438_; lean_object* v___x_440_; uint8_t v_isShared_441_; uint8_t v_isSharedCheck_456_; 
v_head_437_ = lean_ctor_get(v_a_434_, 0);
v_tail_438_ = lean_ctor_get(v_a_434_, 1);
v_isSharedCheck_456_ = !lean_is_exclusive(v_a_434_);
if (v_isSharedCheck_456_ == 0)
{
v___x_440_ = v_a_434_;
v_isShared_441_ = v_isSharedCheck_456_;
goto v_resetjp_439_;
}
else
{
lean_inc(v_tail_438_);
lean_inc(v_head_437_);
lean_dec(v_a_434_);
v___x_440_ = lean_box(0);
v_isShared_441_ = v_isSharedCheck_456_;
goto v_resetjp_439_;
}
v_resetjp_439_:
{
lean_object* v___y_443_; lean_object* v___f_446_; uint8_t v___x_447_; 
v___f_446_ = ((lean_object*)(lp_semantics___private_Init_Data_List_Impl_0__List_flatMapTR_go___at___00PS_removals_go_spec__2___closed__0));
lean_inc(v_a_431_);
lean_inc(v_head_437_);
v___x_447_ = lp_semantics_PS_both_x3f(v_p_430_, v_head_437_, v_a_431_, v___f_446_);
if (v___x_447_ == 0)
{
lean_object* v___x_448_; lean_object* v___x_450_; 
v___x_448_ = lean_box(0);
if (v_isShared_441_ == 0)
{
lean_ctor_set(v___x_440_, 1, v___x_448_);
v___x_450_ = v___x_440_;
goto v_reusejp_449_;
}
else
{
lean_object* v_reuseFailAlloc_452_; 
v_reuseFailAlloc_452_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v_reuseFailAlloc_452_, 0, v_head_437_);
lean_ctor_set(v_reuseFailAlloc_452_, 1, v___x_448_);
v___x_450_ = v_reuseFailAlloc_452_;
goto v_reusejp_449_;
}
v_reusejp_449_:
{
lean_object* v___x_451_; 
v___x_451_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_451_, 0, v___x_450_);
lean_ctor_set(v___x_451_, 1, v___x_448_);
v___y_443_ = v___x_451_;
goto v___jp_442_;
}
}
else
{
lean_object* v___x_453_; lean_object* v___x_454_; lean_object* v___x_455_; 
lean_del_object(v___x_440_);
lean_inc(v_head_437_);
lean_inc(v_among_432_);
v___x_453_ = lp_semantics_PS_removals_go(v_p_430_, v_among_432_, v_n_433_, v_head_437_);
v___x_454_ = lean_box(0);
v___x_455_ = lp_semantics_List_mapTR_loop___at___00PS_removals_go_spec__0(v_head_437_, v___x_453_, v___x_454_);
v___y_443_ = v___x_455_;
goto v___jp_442_;
}
v___jp_442_:
{
lean_object* v___x_444_; 
v___x_444_ = l_List_foldl___at___00Array_appendList_spec__0___redArg(v_a_435_, v___y_443_);
v_a_434_ = v_tail_438_;
v_a_435_ = v___x_444_;
goto _start;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_semantics_PS_removals_go(lean_object* v_p_457_, lean_object* v_among_458_, lean_object* v_a_459_, lean_object* v_a_460_){
_start:
{
lean_object* v_zero_461_; uint8_t v_isZero_462_; 
v_zero_461_ = lean_unsigned_to_nat(0u);
v_isZero_462_ = lean_nat_dec_eq(v_a_459_, v_zero_461_);
if (v_isZero_462_ == 1)
{
lean_object* v___x_463_; 
lean_dec(v_a_460_);
lean_dec(v_among_458_);
v___x_463_ = lean_box(0);
return v___x_463_;
}
else
{
lean_object* v_one_464_; lean_object* v_n_465_; lean_object* v___x_466_; lean_object* v___x_467_; lean_object* v___x_468_; lean_object* v___x_469_; 
v_one_464_ = lean_unsigned_to_nat(1u);
v_n_465_ = lean_nat_sub(v_a_459_, v_one_464_);
v___x_466_ = lean_box(0);
lean_inc(v_among_458_);
lean_inc(v_a_460_);
v___x_467_ = lp_semantics_List_filterTR_loop___at___00PS_removals_go_spec__1(v_p_457_, v_a_460_, v_among_458_, v___x_466_);
v___x_468_ = ((lean_object*)(lp_semantics_PS_removals_go___closed__0));
v___x_469_ = lp_semantics___private_Init_Data_List_Impl_0__List_flatMapTR_go___at___00PS_removals_go_spec__2(v_p_457_, v_a_460_, v_among_458_, v_n_465_, v___x_467_, v___x_468_);
lean_dec(v_n_465_);
return v___x_469_;
}
}
}
LEAN_EXPORT lean_object* lp_semantics_PS_removals_go___boxed(lean_object* v_p_470_, lean_object* v_among_471_, lean_object* v_a_472_, lean_object* v_a_473_){
_start:
{
lean_object* v_res_474_; 
v_res_474_ = lp_semantics_PS_removals_go(v_p_470_, v_among_471_, v_a_472_, v_a_473_);
lean_dec(v_a_472_);
lean_dec(v_p_470_);
return v_res_474_;
}
}
LEAN_EXPORT lean_object* lp_semantics___private_Init_Data_List_Impl_0__List_flatMapTR_go___at___00PS_removals_go_spec__2___boxed(lean_object* v_p_475_, lean_object* v_a_476_, lean_object* v_among_477_, lean_object* v_n_478_, lean_object* v_a_479_, lean_object* v_a_480_){
_start:
{
lean_object* v_res_481_; 
v_res_481_ = lp_semantics___private_Init_Data_List_Impl_0__List_flatMapTR_go___at___00PS_removals_go_spec__2(v_p_475_, v_a_476_, v_among_477_, v_n_478_, v_a_479_, v_a_480_);
lean_dec(v_n_478_);
lean_dec(v_p_475_);
return v_res_481_;
}
}
LEAN_EXPORT lean_object* lp_semantics_PS_removals(lean_object* v_p_482_, lean_object* v_among_483_, lean_object* v_i_484_){
_start:
{
lean_object* v___x_485_; lean_object* v___x_486_; 
v___x_485_ = l_List_lengthTR___redArg(v_p_482_);
v___x_486_ = lp_semantics_PS_removals_go(v_p_482_, v_among_483_, v___x_485_, v_i_484_);
lean_dec(v___x_485_);
return v___x_486_;
}
}
LEAN_EXPORT lean_object* lp_semantics_PS_removals___boxed(lean_object* v_p_487_, lean_object* v_among_488_, lean_object* v_i_489_){
_start:
{
lean_object* v_res_490_; 
v_res_490_ = lp_semantics_PS_removals(v_p_487_, v_among_488_, v_i_489_);
lean_dec(v_p_487_);
return v_res_490_;
}
}
LEAN_EXPORT lean_object* lp_semantics_List_filterTR_loop___at___00PS_returns_go_spec__0(lean_object* v_p_491_, lean_object* v_a_492_, lean_object* v_a_493_, lean_object* v_a_494_){
_start:
{
if (lean_obj_tag(v_a_493_) == 0)
{
lean_object* v___x_495_; 
lean_dec(v_a_492_);
v___x_495_ = l_List_reverse___redArg(v_a_494_);
return v___x_495_;
}
else
{
lean_object* v_head_496_; lean_object* v_tail_497_; lean_object* v___x_499_; uint8_t v_isShared_500_; uint8_t v_isSharedCheck_513_; 
v_head_496_ = lean_ctor_get(v_a_493_, 0);
v_tail_497_ = lean_ctor_get(v_a_493_, 1);
v_isSharedCheck_513_ = !lean_is_exclusive(v_a_493_);
if (v_isSharedCheck_513_ == 0)
{
v___x_499_ = v_a_493_;
v_isShared_500_ = v_isSharedCheck_513_;
goto v_resetjp_498_;
}
else
{
lean_inc(v_tail_497_);
lean_inc(v_head_496_);
lean_dec(v_a_493_);
v___x_499_ = lean_box(0);
v_isShared_500_ = v_isSharedCheck_513_;
goto v_resetjp_498_;
}
v_resetjp_498_:
{
uint8_t v___x_501_; 
lean_inc(v_a_492_);
lean_inc(v_head_496_);
v___x_501_ = lp_semantics_PS_usesUp(v_p_491_, v_head_496_, v_a_492_);
if (v___x_501_ == 0)
{
lean_del_object(v___x_499_);
lean_dec(v_head_496_);
v_a_493_ = v_tail_497_;
goto _start;
}
else
{
lean_object* v___f_503_; uint8_t v___x_504_; 
v___f_503_ = ((lean_object*)(lp_semantics_List_filterTR_loop___at___00PS_removals_go_spec__1___closed__0));
lean_inc(v_head_496_);
v___x_504_ = lp_semantics_PS_at_x3f(v_p_491_, v_head_496_, v___f_503_);
if (v___x_504_ == 0)
{
lean_object* v___f_505_; uint8_t v___x_506_; 
v___f_505_ = ((lean_object*)(lp_semantics___private_Init_Data_List_Impl_0__List_flatMapTR_go___at___00PS_removals_go_spec__2___closed__0));
lean_inc(v_a_492_);
lean_inc(v_head_496_);
v___x_506_ = lp_semantics_PS_both_x3f(v_p_491_, v_head_496_, v_a_492_, v___f_505_);
if (v___x_506_ == 0)
{
lean_del_object(v___x_499_);
lean_dec(v_head_496_);
v_a_493_ = v_tail_497_;
goto _start;
}
else
{
lean_object* v___x_509_; 
if (v_isShared_500_ == 0)
{
lean_ctor_set(v___x_499_, 1, v_a_494_);
v___x_509_ = v___x_499_;
goto v_reusejp_508_;
}
else
{
lean_object* v_reuseFailAlloc_511_; 
v_reuseFailAlloc_511_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v_reuseFailAlloc_511_, 0, v_head_496_);
lean_ctor_set(v_reuseFailAlloc_511_, 1, v_a_494_);
v___x_509_ = v_reuseFailAlloc_511_;
goto v_reusejp_508_;
}
v_reusejp_508_:
{
v_a_493_ = v_tail_497_;
v_a_494_ = v___x_509_;
goto _start;
}
}
}
else
{
lean_del_object(v___x_499_);
lean_dec(v_head_496_);
v_a_493_ = v_tail_497_;
goto _start;
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_semantics_List_filterTR_loop___at___00PS_returns_go_spec__0___boxed(lean_object* v_p_514_, lean_object* v_a_515_, lean_object* v_a_516_, lean_object* v_a_517_){
_start:
{
lean_object* v_res_518_; 
v_res_518_ = lp_semantics_List_filterTR_loop___at___00PS_returns_go_spec__0(v_p_514_, v_a_515_, v_a_516_, v_a_517_);
lean_dec(v_p_514_);
return v_res_518_;
}
}
LEAN_EXPORT lean_object* lp_semantics_PS_returns_go(lean_object* v_p_519_, lean_object* v_among_520_, lean_object* v_a_521_, lean_object* v_a_522_){
_start:
{
lean_object* v_zero_523_; uint8_t v_isZero_524_; 
v_zero_523_ = lean_unsigned_to_nat(0u);
v_isZero_524_ = lean_nat_dec_eq(v_a_521_, v_zero_523_);
if (v_isZero_524_ == 1)
{
lean_object* v___x_525_; 
lean_dec(v_a_522_);
lean_dec(v_among_520_);
v___x_525_ = lean_box(0);
return v___x_525_;
}
else
{
lean_object* v_one_526_; lean_object* v_n_527_; lean_object* v___x_528_; lean_object* v___x_529_; lean_object* v___x_530_; lean_object* v___x_531_; 
v_one_526_ = lean_unsigned_to_nat(1u);
v_n_527_ = lean_nat_sub(v_a_521_, v_one_526_);
v___x_528_ = lean_box(0);
lean_inc(v_among_520_);
v___x_529_ = lp_semantics_List_filterTR_loop___at___00PS_returns_go_spec__0(v_p_519_, v_a_522_, v_among_520_, v___x_528_);
v___x_530_ = ((lean_object*)(lp_semantics_PS_removals_go___closed__0));
v___x_531_ = lp_semantics___private_Init_Data_List_Impl_0__List_flatMapTR_go___at___00PS_returns_go_spec__1(v_p_519_, v_among_520_, v_n_527_, v___x_529_, v___x_530_);
lean_dec(v_n_527_);
return v___x_531_;
}
}
}
LEAN_EXPORT lean_object* lp_semantics___private_Init_Data_List_Impl_0__List_flatMapTR_go___at___00PS_returns_go_spec__1(lean_object* v_p_532_, lean_object* v_among_533_, lean_object* v_n_534_, lean_object* v_a_535_, lean_object* v_a_536_){
_start:
{
if (lean_obj_tag(v_a_535_) == 0)
{
lean_object* v___x_537_; 
lean_dec(v_among_533_);
v___x_537_ = lean_array_to_list(v_a_536_);
return v___x_537_;
}
else
{
lean_object* v_head_538_; lean_object* v_tail_539_; lean_object* v___x_541_; uint8_t v_isShared_542_; uint8_t v_isSharedCheck_552_; 
v_head_538_ = lean_ctor_get(v_a_535_, 0);
v_tail_539_ = lean_ctor_get(v_a_535_, 1);
v_isSharedCheck_552_ = !lean_is_exclusive(v_a_535_);
if (v_isSharedCheck_552_ == 0)
{
v___x_541_ = v_a_535_;
v_isShared_542_ = v_isSharedCheck_552_;
goto v_resetjp_540_;
}
else
{
lean_inc(v_tail_539_);
lean_inc(v_head_538_);
lean_dec(v_a_535_);
v___x_541_ = lean_box(0);
v_isShared_542_ = v_isSharedCheck_552_;
goto v_resetjp_540_;
}
v_resetjp_540_:
{
lean_object* v___x_543_; lean_object* v___x_545_; 
v___x_543_ = lean_box(0);
lean_inc(v_head_538_);
if (v_isShared_542_ == 0)
{
lean_ctor_set(v___x_541_, 1, v___x_543_);
v___x_545_ = v___x_541_;
goto v_reusejp_544_;
}
else
{
lean_object* v_reuseFailAlloc_551_; 
v_reuseFailAlloc_551_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v_reuseFailAlloc_551_, 0, v_head_538_);
lean_ctor_set(v_reuseFailAlloc_551_, 1, v___x_543_);
v___x_545_ = v_reuseFailAlloc_551_;
goto v_reusejp_544_;
}
v_reusejp_544_:
{
lean_object* v___x_546_; lean_object* v___x_547_; lean_object* v___x_548_; lean_object* v___x_549_; 
lean_inc(v_head_538_);
lean_inc(v_among_533_);
v___x_546_ = lp_semantics_PS_returns_go(v_p_532_, v_among_533_, v_n_534_, v_head_538_);
v___x_547_ = lp_semantics_List_mapTR_loop___at___00PS_removals_go_spec__0(v_head_538_, v___x_546_, v___x_543_);
v___x_548_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_548_, 0, v___x_545_);
lean_ctor_set(v___x_548_, 1, v___x_547_);
v___x_549_ = l_List_foldl___at___00Array_appendList_spec__0___redArg(v_a_536_, v___x_548_);
v_a_535_ = v_tail_539_;
v_a_536_ = v___x_549_;
goto _start;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_semantics___private_Init_Data_List_Impl_0__List_flatMapTR_go___at___00PS_returns_go_spec__1___boxed(lean_object* v_p_553_, lean_object* v_among_554_, lean_object* v_n_555_, lean_object* v_a_556_, lean_object* v_a_557_){
_start:
{
lean_object* v_res_558_; 
v_res_558_ = lp_semantics___private_Init_Data_List_Impl_0__List_flatMapTR_go___at___00PS_returns_go_spec__1(v_p_553_, v_among_554_, v_n_555_, v_a_556_, v_a_557_);
lean_dec(v_n_555_);
lean_dec(v_p_553_);
return v_res_558_;
}
}
LEAN_EXPORT lean_object* lp_semantics_PS_returns_go___boxed(lean_object* v_p_559_, lean_object* v_among_560_, lean_object* v_a_561_, lean_object* v_a_562_){
_start:
{
lean_object* v_res_563_; 
v_res_563_ = lp_semantics_PS_returns_go(v_p_559_, v_among_560_, v_a_561_, v_a_562_);
lean_dec(v_a_561_);
lean_dec(v_p_559_);
return v_res_563_;
}
}
LEAN_EXPORT lean_object* lp_semantics_PS_returns(lean_object* v_p_564_, lean_object* v_among_565_, lean_object* v_i_566_){
_start:
{
lean_object* v___x_567_; lean_object* v___x_568_; 
v___x_567_ = l_List_lengthTR___redArg(v_p_564_);
v___x_568_ = lp_semantics_PS_returns_go(v_p_564_, v_among_565_, v___x_567_, v_i_566_);
lean_dec(v___x_567_);
return v___x_568_;
}
}
LEAN_EXPORT lean_object* lp_semantics_PS_returns___boxed(lean_object* v_p_569_, lean_object* v_among_570_, lean_object* v_i_571_){
_start:
{
lean_object* v_res_572_; 
v_res_572_ = lp_semantics_PS_returns(v_p_569_, v_among_570_, v_i_571_);
lean_dec(v_p_569_);
return v_res_572_;
}
}
LEAN_EXPORT lean_object* lp_semantics_List_filterTR_loop___at___00PS_derive_spec__0(lean_object* v_p_573_, lean_object* v_a_574_, lean_object* v_a_575_){
_start:
{
if (lean_obj_tag(v_a_574_) == 0)
{
lean_object* v___x_576_; 
v___x_576_ = l_List_reverse___redArg(v_a_575_);
return v___x_576_;
}
else
{
lean_object* v_head_577_; lean_object* v_tail_578_; lean_object* v___x_580_; uint8_t v_isShared_581_; uint8_t v_isSharedCheck_589_; 
v_head_577_ = lean_ctor_get(v_a_574_, 0);
v_tail_578_ = lean_ctor_get(v_a_574_, 1);
v_isSharedCheck_589_ = !lean_is_exclusive(v_a_574_);
if (v_isSharedCheck_589_ == 0)
{
v___x_580_ = v_a_574_;
v_isShared_581_ = v_isSharedCheck_589_;
goto v_resetjp_579_;
}
else
{
lean_inc(v_tail_578_);
lean_inc(v_head_577_);
lean_dec(v_a_574_);
v___x_580_ = lean_box(0);
v_isShared_581_ = v_isSharedCheck_589_;
goto v_resetjp_579_;
}
v_resetjp_579_:
{
lean_object* v___f_582_; uint8_t v___x_583_; 
v___f_582_ = ((lean_object*)(lp_semantics_List_filterTR_loop___at___00PS_removals_go_spec__1___closed__0));
lean_inc(v_head_577_);
v___x_583_ = lp_semantics_PS_at_x3f(v_p_573_, v_head_577_, v___f_582_);
if (v___x_583_ == 0)
{
lean_del_object(v___x_580_);
lean_dec(v_head_577_);
v_a_574_ = v_tail_578_;
goto _start;
}
else
{
lean_object* v___x_586_; 
if (v_isShared_581_ == 0)
{
lean_ctor_set(v___x_580_, 1, v_a_575_);
v___x_586_ = v___x_580_;
goto v_reusejp_585_;
}
else
{
lean_object* v_reuseFailAlloc_588_; 
v_reuseFailAlloc_588_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v_reuseFailAlloc_588_, 0, v_head_577_);
lean_ctor_set(v_reuseFailAlloc_588_, 1, v_a_575_);
v___x_586_ = v_reuseFailAlloc_588_;
goto v_reusejp_585_;
}
v_reusejp_585_:
{
v_a_574_ = v_tail_578_;
v_a_575_ = v___x_586_;
goto _start;
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_semantics_List_filterTR_loop___at___00PS_derive_spec__0___boxed(lean_object* v_p_590_, lean_object* v_a_591_, lean_object* v_a_592_){
_start:
{
lean_object* v_res_593_; 
v_res_593_ = lp_semantics_List_filterTR_loop___at___00PS_derive_spec__0(v_p_590_, v_a_591_, v_a_592_);
lean_dec(v_p_590_);
return v_res_593_;
}
}
LEAN_EXPORT uint8_t lp_semantics_List_beq___at___00List_elem___at___00PS_derive_spec__4_spec__4(lean_object* v_x_594_, lean_object* v_x_595_){
_start:
{
if (lean_obj_tag(v_x_594_) == 0)
{
if (lean_obj_tag(v_x_595_) == 0)
{
uint8_t v___x_596_; 
v___x_596_ = 1;
return v___x_596_;
}
else
{
uint8_t v___x_597_; 
v___x_597_ = 0;
return v___x_597_;
}
}
else
{
if (lean_obj_tag(v_x_595_) == 0)
{
uint8_t v___x_598_; 
v___x_598_ = 0;
return v___x_598_;
}
else
{
lean_object* v_head_599_; lean_object* v_tail_600_; lean_object* v_head_601_; lean_object* v_tail_602_; uint8_t v___x_603_; 
v_head_599_ = lean_ctor_get(v_x_594_, 0);
v_tail_600_ = lean_ctor_get(v_x_594_, 1);
v_head_601_ = lean_ctor_get(v_x_595_, 0);
v_tail_602_ = lean_ctor_get(v_x_595_, 1);
v___x_603_ = lean_nat_dec_eq(v_head_599_, v_head_601_);
if (v___x_603_ == 0)
{
return v___x_603_;
}
else
{
v_x_594_ = v_tail_600_;
v_x_595_ = v_tail_602_;
goto _start;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_semantics_List_beq___at___00List_elem___at___00PS_derive_spec__4_spec__4___boxed(lean_object* v_x_605_, lean_object* v_x_606_){
_start:
{
uint8_t v_res_607_; lean_object* v_r_608_; 
v_res_607_ = lp_semantics_List_beq___at___00List_elem___at___00PS_derive_spec__4_spec__4(v_x_605_, v_x_606_);
lean_dec(v_x_606_);
lean_dec(v_x_605_);
v_r_608_ = lean_box(v_res_607_);
return v_r_608_;
}
}
LEAN_EXPORT uint8_t lp_semantics_List_elem___at___00PS_derive_spec__4(lean_object* v_a_609_, lean_object* v_x_610_){
_start:
{
if (lean_obj_tag(v_x_610_) == 0)
{
uint8_t v___x_611_; 
v___x_611_ = 0;
return v___x_611_;
}
else
{
lean_object* v_head_612_; lean_object* v_tail_613_; uint8_t v___x_614_; 
v_head_612_ = lean_ctor_get(v_x_610_, 0);
v_tail_613_ = lean_ctor_get(v_x_610_, 1);
v___x_614_ = lp_semantics_List_beq___at___00List_elem___at___00PS_derive_spec__4_spec__4(v_a_609_, v_head_612_);
if (v___x_614_ == 0)
{
v_x_610_ = v_tail_613_;
goto _start;
}
else
{
return v___x_614_;
}
}
}
}
LEAN_EXPORT lean_object* lp_semantics_List_elem___at___00PS_derive_spec__4___boxed(lean_object* v_a_616_, lean_object* v_x_617_){
_start:
{
uint8_t v_res_618_; lean_object* v_r_619_; 
v_res_618_ = lp_semantics_List_elem___at___00PS_derive_spec__4(v_a_616_, v_x_617_);
lean_dec(v_x_617_);
lean_dec(v_a_616_);
v_r_619_ = lean_box(v_res_618_);
return v_r_619_;
}
}
LEAN_EXPORT lean_object* lp_semantics_List_filterTR_loop___at___00PS_derive_spec__2(lean_object* v_p_620_, lean_object* v_f_621_, uint8_t v___x_622_, lean_object* v_a_623_, lean_object* v_a_624_){
_start:
{
if (lean_obj_tag(v_a_623_) == 0)
{
lean_object* v___x_625_; 
lean_dec(v_f_621_);
v___x_625_ = l_List_reverse___redArg(v_a_624_);
return v___x_625_;
}
else
{
lean_object* v_head_626_; lean_object* v_tail_627_; lean_object* v___x_629_; uint8_t v_isShared_630_; uint8_t v_isSharedCheck_638_; 
v_head_626_ = lean_ctor_get(v_a_623_, 0);
v_tail_627_ = lean_ctor_get(v_a_623_, 1);
v_isSharedCheck_638_ = !lean_is_exclusive(v_a_623_);
if (v_isSharedCheck_638_ == 0)
{
v___x_629_ = v_a_623_;
v_isShared_630_ = v_isSharedCheck_638_;
goto v_resetjp_628_;
}
else
{
lean_inc(v_tail_627_);
lean_inc(v_head_626_);
lean_dec(v_a_623_);
v___x_629_ = lean_box(0);
v_isShared_630_ = v_isSharedCheck_638_;
goto v_resetjp_628_;
}
v_resetjp_628_:
{
uint8_t v___x_636_; 
lean_inc(v_f_621_);
lean_inc(v_head_626_);
v___x_636_ = lp_semantics_PS_isDoneBy(v_p_620_, v_head_626_, v_f_621_);
if (v___x_636_ == 0)
{
goto v___jp_631_;
}
else
{
if (v___x_622_ == 0)
{
lean_del_object(v___x_629_);
lean_dec(v_head_626_);
v_a_623_ = v_tail_627_;
goto _start;
}
else
{
goto v___jp_631_;
}
}
v___jp_631_:
{
lean_object* v___x_633_; 
if (v_isShared_630_ == 0)
{
lean_ctor_set(v___x_629_, 1, v_a_624_);
v___x_633_ = v___x_629_;
goto v_reusejp_632_;
}
else
{
lean_object* v_reuseFailAlloc_635_; 
v_reuseFailAlloc_635_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v_reuseFailAlloc_635_, 0, v_head_626_);
lean_ctor_set(v_reuseFailAlloc_635_, 1, v_a_624_);
v___x_633_ = v_reuseFailAlloc_635_;
goto v_reusejp_632_;
}
v_reusejp_632_:
{
v_a_623_ = v_tail_627_;
v_a_624_ = v___x_633_;
goto _start;
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_semantics_List_filterTR_loop___at___00PS_derive_spec__2___boxed(lean_object* v_p_639_, lean_object* v_f_640_, lean_object* v___x_641_, lean_object* v_a_642_, lean_object* v_a_643_){
_start:
{
uint8_t v___x_402__boxed_644_; lean_object* v_res_645_; 
v___x_402__boxed_644_ = lean_unbox(v___x_641_);
v_res_645_ = lp_semantics_List_filterTR_loop___at___00PS_derive_spec__2(v_p_639_, v_f_640_, v___x_402__boxed_644_, v_a_642_, v_a_643_);
lean_dec(v_p_639_);
return v_res_645_;
}
}
LEAN_EXPORT lean_object* lp_semantics_List_mapTR_loop___at___00PS_derive_spec__3(lean_object* v_p_646_, lean_object* v_f_647_, uint8_t v___x_648_, lean_object* v_a_649_, lean_object* v_a_650_){
_start:
{
if (lean_obj_tag(v_a_649_) == 0)
{
lean_object* v___x_651_; 
lean_dec(v_f_647_);
v___x_651_ = l_List_reverse___redArg(v_a_650_);
return v___x_651_;
}
else
{
lean_object* v_head_652_; lean_object* v_tail_653_; lean_object* v___x_655_; uint8_t v_isShared_656_; uint8_t v_isSharedCheck_663_; 
v_head_652_ = lean_ctor_get(v_a_649_, 0);
v_tail_653_ = lean_ctor_get(v_a_649_, 1);
v_isSharedCheck_663_ = !lean_is_exclusive(v_a_649_);
if (v_isSharedCheck_663_ == 0)
{
v___x_655_ = v_a_649_;
v_isShared_656_ = v_isSharedCheck_663_;
goto v_resetjp_654_;
}
else
{
lean_inc(v_tail_653_);
lean_inc(v_head_652_);
lean_dec(v_a_649_);
v___x_655_ = lean_box(0);
v_isShared_656_ = v_isSharedCheck_663_;
goto v_resetjp_654_;
}
v_resetjp_654_:
{
lean_object* v___x_657_; lean_object* v___x_658_; lean_object* v___x_660_; 
v___x_657_ = lean_box(0);
lean_inc(v_f_647_);
v___x_658_ = lp_semantics_List_filterTR_loop___at___00PS_derive_spec__2(v_p_646_, v_f_647_, v___x_648_, v_head_652_, v___x_657_);
if (v_isShared_656_ == 0)
{
lean_ctor_set(v___x_655_, 1, v_a_650_);
lean_ctor_set(v___x_655_, 0, v___x_658_);
v___x_660_ = v___x_655_;
goto v_reusejp_659_;
}
else
{
lean_object* v_reuseFailAlloc_662_; 
v_reuseFailAlloc_662_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v_reuseFailAlloc_662_, 0, v___x_658_);
lean_ctor_set(v_reuseFailAlloc_662_, 1, v_a_650_);
v___x_660_ = v_reuseFailAlloc_662_;
goto v_reusejp_659_;
}
v_reusejp_659_:
{
v_a_649_ = v_tail_653_;
v_a_650_ = v___x_660_;
goto _start;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_semantics_List_mapTR_loop___at___00PS_derive_spec__3___boxed(lean_object* v_p_664_, lean_object* v_f_665_, lean_object* v___x_666_, lean_object* v_a_667_, lean_object* v_a_668_){
_start:
{
uint8_t v___x_439__boxed_669_; lean_object* v_res_670_; 
v___x_439__boxed_669_ = lean_unbox(v___x_666_);
v_res_670_ = lp_semantics_List_mapTR_loop___at___00PS_derive_spec__3(v_p_664_, v_f_665_, v___x_439__boxed_669_, v_a_667_, v_a_668_);
lean_dec(v_p_664_);
return v_res_670_;
}
}
LEAN_EXPORT lean_object* lp_semantics_List_filterMapTR_go___at___00PS_derive_spec__5(lean_object* v_p_671_, lean_object* v_among_672_, lean_object* v_stops_673_, lean_object* v_f_674_, uint8_t v___x_675_, lean_object* v_a_676_, lean_object* v_a_677_){
_start:
{
if (lean_obj_tag(v_a_676_) == 0)
{
lean_object* v___x_678_; 
lean_dec(v_f_674_);
lean_dec(v_among_672_);
v___x_678_ = lean_array_to_list(v_a_677_);
return v___x_678_;
}
else
{
lean_object* v_head_679_; lean_object* v_tail_680_; uint8_t v___x_681_; 
v_head_679_ = lean_ctor_get(v_a_676_, 0);
lean_inc(v_head_679_);
v_tail_680_ = lean_ctor_get(v_a_676_, 1);
lean_inc(v_tail_680_);
lean_dec_ref_known(v_a_676_, 2);
v___x_681_ = l_List_elem___at___00Lean_Meta_Occurrences_contains_spec__0(v_head_679_, v_stops_673_);
if (v___x_681_ == 0)
{
lean_object* v___x_682_; lean_object* v___x_683_; lean_object* v_ways_684_; uint8_t v___x_685_; 
lean_inc(v_head_679_);
lean_inc(v_among_672_);
v___x_682_ = lp_semantics_PS_removals(v_p_671_, v_among_672_, v_head_679_);
v___x_683_ = lean_box(0);
lean_inc(v_f_674_);
v_ways_684_ = lp_semantics_List_mapTR_loop___at___00PS_derive_spec__3(v_p_671_, v_f_674_, v___x_675_, v___x_682_, v___x_683_);
v___x_685_ = lp_semantics_List_elem___at___00PS_derive_spec__4(v___x_683_, v_ways_684_);
if (v___x_685_ == 0)
{
uint8_t v___x_686_; lean_object* v___x_687_; lean_object* v___x_688_; lean_object* v___x_689_; 
lean_inc(v_f_674_);
lean_inc_n(v_head_679_, 2);
v___x_686_ = lp_semantics_PS_isDoneBy(v_p_671_, v_head_679_, v_f_674_);
lean_inc(v_among_672_);
v___x_687_ = lp_semantics_PS_returns(v_p_671_, v_among_672_, v_head_679_);
v___x_688_ = lean_alloc_ctor(0, 3, 1);
lean_ctor_set(v___x_688_, 0, v_head_679_);
lean_ctor_set(v___x_688_, 1, v_ways_684_);
lean_ctor_set(v___x_688_, 2, v___x_687_);
lean_ctor_set_uint8(v___x_688_, sizeof(void*)*3, v___x_686_);
v___x_689_ = lean_array_push(v_a_677_, v___x_688_);
v_a_676_ = v_tail_680_;
v_a_677_ = v___x_689_;
goto _start;
}
else
{
lean_dec(v_ways_684_);
lean_dec(v_head_679_);
v_a_676_ = v_tail_680_;
goto _start;
}
}
else
{
lean_dec(v_head_679_);
v_a_676_ = v_tail_680_;
goto _start;
}
}
}
}
LEAN_EXPORT lean_object* lp_semantics_List_filterMapTR_go___at___00PS_derive_spec__5___boxed(lean_object* v_p_693_, lean_object* v_among_694_, lean_object* v_stops_695_, lean_object* v_f_696_, lean_object* v___x_697_, lean_object* v_a_698_, lean_object* v_a_699_){
_start:
{
uint8_t v___x_474__boxed_700_; lean_object* v_res_701_; 
v___x_474__boxed_700_ = lean_unbox(v___x_697_);
v_res_701_ = lp_semantics_List_filterMapTR_go___at___00PS_derive_spec__5(v_p_693_, v_among_694_, v_stops_695_, v_f_696_, v___x_474__boxed_700_, v_a_698_, v_a_699_);
lean_dec(v_stops_695_);
lean_dec(v_p_693_);
return v_res_701_;
}
}
LEAN_EXPORT uint8_t lp_semantics_List_any___at___00PS_derive_spec__1(lean_object* v_p_702_, lean_object* v_f_703_, lean_object* v_x_704_){
_start:
{
if (lean_obj_tag(v_x_704_) == 0)
{
uint8_t v___x_705_; 
lean_dec(v_f_703_);
v___x_705_ = 0;
return v___x_705_;
}
else
{
lean_object* v_head_706_; lean_object* v_tail_707_; uint8_t v___x_708_; 
v_head_706_ = lean_ctor_get(v_x_704_, 0);
lean_inc(v_head_706_);
v_tail_707_ = lean_ctor_get(v_x_704_, 1);
lean_inc(v_tail_707_);
lean_dec_ref_known(v_x_704_, 2);
lean_inc(v_f_703_);
v___x_708_ = lp_semantics_PS_isDoneBy(v_p_702_, v_head_706_, v_f_703_);
if (v___x_708_ == 0)
{
v_x_704_ = v_tail_707_;
goto _start;
}
else
{
lean_dec(v_tail_707_);
lean_dec(v_f_703_);
return v___x_708_;
}
}
}
}
LEAN_EXPORT lean_object* lp_semantics_List_any___at___00PS_derive_spec__1___boxed(lean_object* v_p_710_, lean_object* v_f_711_, lean_object* v_x_712_){
_start:
{
uint8_t v_res_713_; lean_object* v_r_714_; 
v_res_713_ = lp_semantics_List_any___at___00PS_derive_spec__1(v_p_710_, v_f_711_, v_x_712_);
lean_dec(v_p_710_);
v_r_714_ = lean_box(v_res_713_);
return v_r_714_;
}
}
LEAN_EXPORT lean_object* lp_semantics_PS_derive(lean_object* v_p_717_, lean_object* v_f_718_){
_start:
{
lean_object* v_among_719_; lean_object* v___x_720_; lean_object* v_stops_721_; uint8_t v___x_722_; 
lean_inc_n(v_f_718_, 2);
v_among_719_ = lp_semantics_PS_possible(v_p_717_, v_f_718_);
v___x_720_ = lean_box(0);
lean_inc(v_among_719_);
v_stops_721_ = lp_semantics_List_filterTR_loop___at___00PS_derive_spec__0(v_p_717_, v_among_719_, v___x_720_);
lean_inc(v_stops_721_);
v___x_722_ = lp_semantics_List_any___at___00PS_derive_spec__1(v_p_717_, v_f_718_, v_stops_721_);
if (v___x_722_ == 0)
{
lean_object* v___x_723_; lean_object* v___x_724_; lean_object* v_parts_725_; lean_object* v___x_726_; 
lean_inc(v_among_719_);
v___x_723_ = l_List_reverse___redArg(v_among_719_);
v___x_724_ = ((lean_object*)(lp_semantics_PS_derive___closed__0));
v_parts_725_ = lp_semantics_List_filterMapTR_go___at___00PS_derive_spec__5(v_p_717_, v_among_719_, v_stops_721_, v_f_718_, v___x_722_, v___x_723_, v___x_724_);
v___x_726_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_726_, 0, v_parts_725_);
lean_ctor_set(v___x_726_, 1, v_stops_721_);
return v___x_726_;
}
else
{
lean_object* v___x_727_; 
lean_dec(v_stops_721_);
lean_dec(v_among_719_);
lean_dec(v_f_718_);
v___x_727_ = lean_box(0);
return v___x_727_;
}
}
}
LEAN_EXPORT lean_object* lp_semantics_PS_derive___boxed(lean_object* v_p_728_, lean_object* v_f_729_){
_start:
{
lean_object* v_res_730_; 
v_res_730_ = lp_semantics_PS_derive(v_p_728_, v_f_729_);
lean_dec(v_p_728_);
return v_res_730_;
}
}
LEAN_EXPORT uint8_t lp_semantics_List_any___at___00PS_Told_read_spec__1(lean_object* v_done_731_, lean_object* v_x_732_){
_start:
{
if (lean_obj_tag(v_x_732_) == 0)
{
uint8_t v___x_733_; 
v___x_733_ = 0;
return v___x_733_;
}
else
{
lean_object* v_head_734_; lean_object* v_tail_735_; uint8_t v___x_736_; 
v_head_734_ = lean_ctor_get(v_x_732_, 0);
v_tail_735_ = lean_ctor_get(v_x_732_, 1);
v___x_736_ = l_List_elem___at___00Lean_Meta_Occurrences_contains_spec__0(v_head_734_, v_done_731_);
if (v___x_736_ == 0)
{
v_x_732_ = v_tail_735_;
goto _start;
}
else
{
return v___x_736_;
}
}
}
}
LEAN_EXPORT lean_object* lp_semantics_List_any___at___00PS_Told_read_spec__1___boxed(lean_object* v_done_738_, lean_object* v_x_739_){
_start:
{
uint8_t v_res_740_; lean_object* v_r_741_; 
v_res_740_ = lp_semantics_List_any___at___00PS_Told_read_spec__1(v_done_738_, v_x_739_);
lean_dec(v_x_739_);
lean_dec(v_done_738_);
v_r_741_ = lean_box(v_res_740_);
return v_r_741_;
}
}
LEAN_EXPORT lean_object* lp_semantics_List_filterTR_loop___at___00PS_Told_read_spec__7(lean_object* v_fails_742_, lean_object* v_a_743_, lean_object* v_a_744_){
_start:
{
if (lean_obj_tag(v_a_743_) == 0)
{
lean_object* v___x_745_; 
lean_dec_ref(v_fails_742_);
v___x_745_ = l_List_reverse___redArg(v_a_744_);
return v___x_745_;
}
else
{
lean_object* v_head_746_; lean_object* v_tail_747_; lean_object* v___x_749_; uint8_t v_isShared_750_; uint8_t v_isSharedCheck_758_; 
v_head_746_ = lean_ctor_get(v_a_743_, 0);
v_tail_747_ = lean_ctor_get(v_a_743_, 1);
v_isSharedCheck_758_ = !lean_is_exclusive(v_a_743_);
if (v_isSharedCheck_758_ == 0)
{
v___x_749_ = v_a_743_;
v_isShared_750_ = v_isSharedCheck_758_;
goto v_resetjp_748_;
}
else
{
lean_inc(v_tail_747_);
lean_inc(v_head_746_);
lean_dec(v_a_743_);
v___x_749_ = lean_box(0);
v_isShared_750_ = v_isSharedCheck_758_;
goto v_resetjp_748_;
}
v_resetjp_748_:
{
lean_object* v___x_751_; uint8_t v___x_752_; 
lean_inc_ref(v_fails_742_);
lean_inc(v_head_746_);
v___x_751_ = lean_apply_1(v_fails_742_, v_head_746_);
v___x_752_ = lean_unbox(v___x_751_);
if (v___x_752_ == 0)
{
lean_del_object(v___x_749_);
lean_dec(v_head_746_);
v_a_743_ = v_tail_747_;
goto _start;
}
else
{
lean_object* v___x_755_; 
if (v_isShared_750_ == 0)
{
lean_ctor_set(v___x_749_, 1, v_a_744_);
v___x_755_ = v___x_749_;
goto v_reusejp_754_;
}
else
{
lean_object* v_reuseFailAlloc_757_; 
v_reuseFailAlloc_757_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v_reuseFailAlloc_757_, 0, v_head_746_);
lean_ctor_set(v_reuseFailAlloc_757_, 1, v_a_744_);
v___x_755_ = v_reuseFailAlloc_757_;
goto v_reusejp_754_;
}
v_reusejp_754_:
{
v_a_743_ = v_tail_747_;
v_a_744_ = v___x_755_;
goto _start;
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_semantics_List_mapTR_loop___at___00PS_Told_read_spec__5(lean_object* v_a_759_, lean_object* v_a_760_){
_start:
{
if (lean_obj_tag(v_a_759_) == 0)
{
lean_object* v___x_761_; 
v___x_761_ = l_List_reverse___redArg(v_a_760_);
return v___x_761_;
}
else
{
lean_object* v_head_762_; lean_object* v_tail_763_; lean_object* v___x_765_; uint8_t v_isShared_766_; uint8_t v_isSharedCheck_772_; 
v_head_762_ = lean_ctor_get(v_a_759_, 0);
v_tail_763_ = lean_ctor_get(v_a_759_, 1);
v_isSharedCheck_772_ = !lean_is_exclusive(v_a_759_);
if (v_isSharedCheck_772_ == 0)
{
v___x_765_ = v_a_759_;
v_isShared_766_ = v_isSharedCheck_772_;
goto v_resetjp_764_;
}
else
{
lean_inc(v_tail_763_);
lean_inc(v_head_762_);
lean_dec(v_a_759_);
v___x_765_ = lean_box(0);
v_isShared_766_ = v_isSharedCheck_772_;
goto v_resetjp_764_;
}
v_resetjp_764_:
{
lean_object* v_step_767_; lean_object* v___x_769_; 
v_step_767_ = lean_ctor_get(v_head_762_, 0);
lean_inc(v_step_767_);
lean_dec(v_head_762_);
if (v_isShared_766_ == 0)
{
lean_ctor_set(v___x_765_, 1, v_a_760_);
lean_ctor_set(v___x_765_, 0, v_step_767_);
v___x_769_ = v___x_765_;
goto v_reusejp_768_;
}
else
{
lean_object* v_reuseFailAlloc_771_; 
v_reuseFailAlloc_771_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v_reuseFailAlloc_771_, 0, v_step_767_);
lean_ctor_set(v_reuseFailAlloc_771_, 1, v_a_760_);
v___x_769_ = v_reuseFailAlloc_771_;
goto v_reusejp_768_;
}
v_reusejp_768_:
{
v_a_759_ = v_tail_763_;
v_a_760_ = v___x_769_;
goto _start;
}
}
}
}
}
LEAN_EXPORT uint8_t lp_semantics_List_all___at___00PS_Told_read_spec__0(lean_object* v_done_773_, lean_object* v_x_774_){
_start:
{
if (lean_obj_tag(v_x_774_) == 0)
{
uint8_t v___x_775_; 
v___x_775_ = 1;
return v___x_775_;
}
else
{
lean_object* v_head_776_; lean_object* v_tail_777_; uint8_t v___x_778_; 
v_head_776_ = lean_ctor_get(v_x_774_, 0);
v_tail_777_ = lean_ctor_get(v_x_774_, 1);
v___x_778_ = l_List_elem___at___00Lean_Meta_Occurrences_contains_spec__0(v_head_776_, v_done_773_);
if (v___x_778_ == 0)
{
return v___x_778_;
}
else
{
v_x_774_ = v_tail_777_;
goto _start;
}
}
}
}
LEAN_EXPORT lean_object* lp_semantics_List_all___at___00PS_Told_read_spec__0___boxed(lean_object* v_done_780_, lean_object* v_x_781_){
_start:
{
uint8_t v_res_782_; lean_object* v_r_783_; 
v_res_782_ = lp_semantics_List_all___at___00PS_Told_read_spec__0(v_done_780_, v_x_781_);
lean_dec(v_x_781_);
lean_dec(v_done_780_);
v_r_783_ = lean_box(v_res_782_);
return v_r_783_;
}
}
LEAN_EXPORT uint8_t lp_semantics_List_any___at___00PS_Told_read_spec__2(lean_object* v_done_784_, lean_object* v_x_785_){
_start:
{
if (lean_obj_tag(v_x_785_) == 0)
{
uint8_t v___x_786_; 
v___x_786_ = 0;
return v___x_786_;
}
else
{
lean_object* v_head_787_; lean_object* v_tail_788_; uint8_t v___x_789_; 
v_head_787_ = lean_ctor_get(v_x_785_, 0);
v_tail_788_ = lean_ctor_get(v_x_785_, 1);
v___x_789_ = lp_semantics_List_all___at___00PS_Told_read_spec__0(v_done_784_, v_head_787_);
if (v___x_789_ == 0)
{
v_x_785_ = v_tail_788_;
goto _start;
}
else
{
return v___x_789_;
}
}
}
}
LEAN_EXPORT lean_object* lp_semantics_List_any___at___00PS_Told_read_spec__2___boxed(lean_object* v_done_791_, lean_object* v_x_792_){
_start:
{
uint8_t v_res_793_; lean_object* v_r_794_; 
v_res_793_ = lp_semantics_List_any___at___00PS_Told_read_spec__2(v_done_791_, v_x_792_);
lean_dec(v_x_792_);
lean_dec(v_done_791_);
v_r_794_ = lean_box(v_res_793_);
return v_r_794_;
}
}
LEAN_EXPORT uint8_t lp_semantics_List_any___at___00PS_Told_read_spec__3(lean_object* v_done_795_, uint8_t v___x_796_, lean_object* v_fails_797_, lean_object* v_x_798_){
_start:
{
if (lean_obj_tag(v_x_798_) == 0)
{
uint8_t v___x_799_; 
lean_dec_ref(v_fails_797_);
v___x_799_ = 0;
return v___x_799_;
}
else
{
lean_object* v_head_800_; lean_object* v_tail_801_; uint8_t v___y_803_; uint8_t v___x_805_; 
v_head_800_ = lean_ctor_get(v_x_798_, 0);
v_tail_801_ = lean_ctor_get(v_x_798_, 1);
v___x_805_ = lp_semantics_List_all___at___00PS_Told_read_spec__0(v_done_795_, v_head_800_);
if (v___x_805_ == 0)
{
v___y_803_ = v___x_796_;
goto v___jp_802_;
}
else
{
lean_object* v___x_806_; 
v___x_806_ = l_List_getLast_x3f___redArg(v_head_800_);
if (lean_obj_tag(v___x_806_) == 0)
{
v___y_803_ = v___x_796_;
goto v___jp_802_;
}
else
{
lean_object* v_val_807_; lean_object* v___x_808_; uint8_t v___x_809_; 
v_val_807_ = lean_ctor_get(v___x_806_, 0);
lean_inc(v_val_807_);
lean_dec_ref_known(v___x_806_, 1);
lean_inc_ref(v_fails_797_);
v___x_808_ = lean_apply_1(v_fails_797_, v_val_807_);
v___x_809_ = lean_unbox(v___x_808_);
v___y_803_ = v___x_809_;
goto v___jp_802_;
}
}
v___jp_802_:
{
if (v___y_803_ == 0)
{
v_x_798_ = v_tail_801_;
goto _start;
}
else
{
lean_dec_ref(v_fails_797_);
return v___y_803_;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_semantics_List_any___at___00PS_Told_read_spec__3___boxed(lean_object* v_done_810_, lean_object* v___x_811_, lean_object* v_fails_812_, lean_object* v_x_813_){
_start:
{
uint8_t v___x_548__boxed_814_; uint8_t v_res_815_; lean_object* v_r_816_; 
v___x_548__boxed_814_ = lean_unbox(v___x_811_);
v_res_815_ = lp_semantics_List_any___at___00PS_Told_read_spec__3(v_done_810_, v___x_548__boxed_814_, v_fails_812_, v_x_813_);
lean_dec(v_x_813_);
lean_dec(v_done_810_);
v_r_816_ = lean_box(v_res_815_);
return v_r_816_;
}
}
LEAN_EXPORT lean_object* lp_semantics_List_filterTR_loop___at___00PS_Told_read_spec__4(lean_object* v_done_817_, uint8_t v___x_818_, lean_object* v_fails_819_, lean_object* v_a_820_, lean_object* v_a_821_){
_start:
{
if (lean_obj_tag(v_a_820_) == 0)
{
lean_object* v___x_822_; 
lean_dec_ref(v_fails_819_);
v___x_822_ = l_List_reverse___redArg(v_a_821_);
return v___x_822_;
}
else
{
lean_object* v_head_823_; lean_object* v_tail_824_; lean_object* v___x_826_; uint8_t v_isShared_827_; uint8_t v_isSharedCheck_844_; 
v_head_823_ = lean_ctor_get(v_a_820_, 0);
v_tail_824_ = lean_ctor_get(v_a_820_, 1);
v_isSharedCheck_844_ = !lean_is_exclusive(v_a_820_);
if (v_isSharedCheck_844_ == 0)
{
v___x_826_ = v_a_820_;
v_isShared_827_ = v_isSharedCheck_844_;
goto v_resetjp_825_;
}
else
{
lean_inc(v_tail_824_);
lean_inc(v_head_823_);
lean_dec(v_a_820_);
v___x_826_ = lean_box(0);
v_isShared_827_ = v_isSharedCheck_844_;
goto v_resetjp_825_;
}
v_resetjp_825_:
{
uint8_t v___y_834_; lean_object* v_step_836_; uint8_t v_certain_837_; lean_object* v_goneWith_838_; lean_object* v_backWith_839_; 
v_step_836_ = lean_ctor_get(v_head_823_, 0);
v_certain_837_ = lean_ctor_get_uint8(v_head_823_, sizeof(void*)*3);
v_goneWith_838_ = lean_ctor_get(v_head_823_, 1);
v_backWith_839_ = lean_ctor_get(v_head_823_, 2);
if (v_certain_837_ == 0)
{
uint8_t v___x_843_; 
v___x_843_ = l_List_elem___at___00Lean_Meta_Occurrences_contains_spec__0(v_step_836_, v_done_817_);
if (v___x_843_ == 0)
{
v___y_834_ = v___x_818_;
goto v___jp_833_;
}
else
{
goto v___jp_840_;
}
}
else
{
goto v___jp_840_;
}
v___jp_828_:
{
lean_object* v___x_830_; 
if (v_isShared_827_ == 0)
{
lean_ctor_set(v___x_826_, 1, v_a_821_);
v___x_830_ = v___x_826_;
goto v_reusejp_829_;
}
else
{
lean_object* v_reuseFailAlloc_832_; 
v_reuseFailAlloc_832_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v_reuseFailAlloc_832_, 0, v_head_823_);
lean_ctor_set(v_reuseFailAlloc_832_, 1, v_a_821_);
v___x_830_ = v_reuseFailAlloc_832_;
goto v_reusejp_829_;
}
v_reusejp_829_:
{
v_a_820_ = v_tail_824_;
v_a_821_ = v___x_830_;
goto _start;
}
}
v___jp_833_:
{
if (v___y_834_ == 0)
{
lean_del_object(v___x_826_);
lean_dec(v_head_823_);
v_a_820_ = v_tail_824_;
goto _start;
}
else
{
goto v___jp_828_;
}
}
v___jp_840_:
{
uint8_t v___x_841_; 
v___x_841_ = lp_semantics_List_any___at___00PS_Told_read_spec__2(v_done_817_, v_goneWith_838_);
if (v___x_841_ == 0)
{
uint8_t v___x_842_; 
lean_inc_ref(v_fails_819_);
v___x_842_ = lp_semantics_List_any___at___00PS_Told_read_spec__3(v_done_817_, v___x_818_, v_fails_819_, v_backWith_839_);
if (v___x_842_ == 0)
{
goto v___jp_828_;
}
else
{
v___y_834_ = v___x_818_;
goto v___jp_833_;
}
}
else
{
v___y_834_ = v___x_818_;
goto v___jp_833_;
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_semantics_List_filterTR_loop___at___00PS_Told_read_spec__4___boxed(lean_object* v_done_845_, lean_object* v___x_846_, lean_object* v_fails_847_, lean_object* v_a_848_, lean_object* v_a_849_){
_start:
{
uint8_t v___x_576__boxed_850_; lean_object* v_res_851_; 
v___x_576__boxed_850_ = lean_unbox(v___x_846_);
v_res_851_ = lp_semantics_List_filterTR_loop___at___00PS_Told_read_spec__4(v_done_845_, v___x_576__boxed_850_, v_fails_847_, v_a_848_, v_a_849_);
lean_dec(v_done_845_);
return v_res_851_;
}
}
LEAN_EXPORT lean_object* lp_semantics_List_filterTR_loop___at___00PS_Told_read_spec__6(lean_object* v_fails_852_, uint8_t v___x_853_, lean_object* v_a_854_, lean_object* v_a_855_){
_start:
{
if (lean_obj_tag(v_a_854_) == 0)
{
lean_object* v___x_856_; 
lean_dec_ref(v_fails_852_);
v___x_856_ = l_List_reverse___redArg(v_a_855_);
return v___x_856_;
}
else
{
lean_object* v_head_857_; lean_object* v_tail_858_; lean_object* v___x_860_; uint8_t v_isShared_861_; uint8_t v_isSharedCheck_870_; 
v_head_857_ = lean_ctor_get(v_a_854_, 0);
v_tail_858_ = lean_ctor_get(v_a_854_, 1);
v_isSharedCheck_870_ = !lean_is_exclusive(v_a_854_);
if (v_isSharedCheck_870_ == 0)
{
v___x_860_ = v_a_854_;
v_isShared_861_ = v_isSharedCheck_870_;
goto v_resetjp_859_;
}
else
{
lean_inc(v_tail_858_);
lean_inc(v_head_857_);
lean_dec(v_a_854_);
v___x_860_ = lean_box(0);
v_isShared_861_ = v_isSharedCheck_870_;
goto v_resetjp_859_;
}
v_resetjp_859_:
{
lean_object* v___x_867_; uint8_t v___x_868_; 
lean_inc_ref(v_fails_852_);
lean_inc(v_head_857_);
v___x_867_ = lean_apply_1(v_fails_852_, v_head_857_);
v___x_868_ = lean_unbox(v___x_867_);
if (v___x_868_ == 0)
{
goto v___jp_862_;
}
else
{
if (v___x_853_ == 0)
{
lean_del_object(v___x_860_);
lean_dec(v_head_857_);
v_a_854_ = v_tail_858_;
goto _start;
}
else
{
goto v___jp_862_;
}
}
v___jp_862_:
{
lean_object* v___x_864_; 
if (v_isShared_861_ == 0)
{
lean_ctor_set(v___x_860_, 1, v_a_855_);
v___x_864_ = v___x_860_;
goto v_reusejp_863_;
}
else
{
lean_object* v_reuseFailAlloc_866_; 
v_reuseFailAlloc_866_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v_reuseFailAlloc_866_, 0, v_head_857_);
lean_ctor_set(v_reuseFailAlloc_866_, 1, v_a_855_);
v___x_864_ = v_reuseFailAlloc_866_;
goto v_reusejp_863_;
}
v_reusejp_863_:
{
v_a_854_ = v_tail_858_;
v_a_855_ = v___x_864_;
goto _start;
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_semantics_List_filterTR_loop___at___00PS_Told_read_spec__6___boxed(lean_object* v_fails_871_, lean_object* v___x_872_, lean_object* v_a_873_, lean_object* v_a_874_){
_start:
{
uint8_t v___x_623__boxed_875_; lean_object* v_res_876_; 
v___x_623__boxed_875_ = lean_unbox(v___x_872_);
v_res_876_ = lp_semantics_List_filterTR_loop___at___00PS_Told_read_spec__6(v_fails_871_, v___x_623__boxed_875_, v_a_873_, v_a_874_);
return v_res_876_;
}
}
LEAN_EXPORT lean_object* lp_semantics_PS_Told_read(lean_object* v_done_877_, lean_object* v_fails_878_, lean_object* v_x_879_){
_start:
{
if (lean_obj_tag(v_x_879_) == 0)
{
lean_object* v___x_880_; 
lean_dec_ref(v_fails_878_);
v___x_880_ = lean_box(0);
return v___x_880_;
}
else
{
lean_object* v_parts_881_; lean_object* v_stops_882_; lean_object* v___x_884_; uint8_t v_isShared_885_; uint8_t v_isSharedCheck_897_; 
v_parts_881_ = lean_ctor_get(v_x_879_, 0);
v_stops_882_ = lean_ctor_get(v_x_879_, 1);
v_isSharedCheck_897_ = !lean_is_exclusive(v_x_879_);
if (v_isSharedCheck_897_ == 0)
{
v___x_884_ = v_x_879_;
v_isShared_885_ = v_isSharedCheck_897_;
goto v_resetjp_883_;
}
else
{
lean_inc(v_stops_882_);
lean_inc(v_parts_881_);
lean_dec(v_x_879_);
v___x_884_ = lean_box(0);
v_isShared_885_ = v_isSharedCheck_897_;
goto v_resetjp_883_;
}
v_resetjp_883_:
{
uint8_t v___x_886_; 
v___x_886_ = lp_semantics_List_any___at___00PS_Told_read_spec__1(v_done_877_, v_stops_882_);
lean_dec(v_stops_882_);
if (v___x_886_ == 0)
{
lean_object* v___x_887_; lean_object* v___x_888_; lean_object* v_tried_889_; lean_object* v___x_890_; lean_object* v___x_891_; lean_object* v___x_893_; 
v___x_887_ = lean_box(0);
lean_inc_ref_n(v_fails_878_, 2);
v___x_888_ = lp_semantics_List_filterTR_loop___at___00PS_Told_read_spec__4(v_done_877_, v___x_886_, v_fails_878_, v_parts_881_, v___x_887_);
v_tried_889_ = lp_semantics_List_mapTR_loop___at___00PS_Told_read_spec__5(v___x_888_, v___x_887_);
lean_inc(v_tried_889_);
v___x_890_ = lp_semantics_List_filterTR_loop___at___00PS_Told_read_spec__6(v_fails_878_, v___x_886_, v_tried_889_, v___x_887_);
v___x_891_ = lp_semantics_List_filterTR_loop___at___00PS_Told_read_spec__7(v_fails_878_, v_tried_889_, v___x_887_);
if (v_isShared_885_ == 0)
{
lean_ctor_set_tag(v___x_884_, 0);
lean_ctor_set(v___x_884_, 1, v___x_891_);
lean_ctor_set(v___x_884_, 0, v___x_890_);
v___x_893_ = v___x_884_;
goto v_reusejp_892_;
}
else
{
lean_object* v_reuseFailAlloc_895_; 
v_reuseFailAlloc_895_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_895_, 0, v___x_890_);
lean_ctor_set(v_reuseFailAlloc_895_, 1, v___x_891_);
v___x_893_ = v_reuseFailAlloc_895_;
goto v_reusejp_892_;
}
v_reusejp_892_:
{
lean_object* v___x_894_; 
v___x_894_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_894_, 0, v___x_893_);
return v___x_894_;
}
}
else
{
lean_object* v___x_896_; 
lean_del_object(v___x_884_);
lean_dec(v_parts_881_);
lean_dec_ref(v_fails_878_);
v___x_896_ = lean_box(0);
return v___x_896_;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_semantics_PS_Told_read___boxed(lean_object* v_done_898_, lean_object* v_fails_899_, lean_object* v_x_900_){
_start:
{
lean_object* v_res_901_; 
v_res_901_ = lp_semantics_PS_Told_read(v_done_898_, v_fails_899_, v_x_900_);
lean_dec(v_done_898_);
return v_res_901_;
}
}
LEAN_EXPORT lean_object* lp_semantics_PS_Ending_read(lean_object* v_x_902_){
_start:
{
if (lean_obj_tag(v_x_902_) == 0)
{
lean_object* v_all_903_; lean_object* v___x_905_; uint8_t v_isShared_906_; uint8_t v_isSharedCheck_913_; 
v_all_903_ = lean_ctor_get(v_x_902_, 0);
v_isSharedCheck_913_ = !lean_is_exclusive(v_x_902_);
if (v_isSharedCheck_913_ == 0)
{
v___x_905_ = v_x_902_;
v_isShared_906_ = v_isSharedCheck_913_;
goto v_resetjp_904_;
}
else
{
lean_inc(v_all_903_);
lean_dec(v_x_902_);
v___x_905_ = lean_box(0);
v_isShared_906_ = v_isSharedCheck_913_;
goto v_resetjp_904_;
}
v_resetjp_904_:
{
lean_object* v_order_907_; lean_object* v_failed_908_; lean_object* v___x_909_; lean_object* v___x_911_; 
v_order_907_ = lean_ctor_get(v_all_903_, 0);
lean_inc(v_order_907_);
v_failed_908_ = lean_ctor_get(v_all_903_, 1);
lean_inc(v_failed_908_);
lean_dec_ref(v_all_903_);
v___x_909_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_909_, 0, v_order_907_);
lean_ctor_set(v___x_909_, 1, v_failed_908_);
if (v_isShared_906_ == 0)
{
lean_ctor_set_tag(v___x_905_, 1);
lean_ctor_set(v___x_905_, 0, v___x_909_);
v___x_911_ = v___x_905_;
goto v_reusejp_910_;
}
else
{
lean_object* v_reuseFailAlloc_912_; 
v_reuseFailAlloc_912_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_912_, 0, v___x_909_);
v___x_911_ = v_reuseFailAlloc_912_;
goto v_reusejp_910_;
}
v_reusejp_910_:
{
return v___x_911_;
}
}
}
else
{
lean_object* v___x_914_; 
lean_dec_ref_known(v_x_902_, 1);
v___x_914_ = lean_box(0);
return v___x_914_;
}
}
}
LEAN_EXPORT uint8_t lp_semantics_List_all___at___00PS_wellFormed_spec__2___lam__0(lean_object* v_i_915_, lean_object* v_head_916_, uint8_t v___x_917_, lean_object* v_s_918_, lean_object* v_t_919_){
_start:
{
lean_object* v_gives_920_; lean_object* v_replaces_921_; lean_object* v_uses_922_; lean_object* v_gives_923_; lean_object* v_replaces_924_; uint8_t v___x_931_; 
v_gives_920_ = lean_ctor_get(v_s_918_, 2);
v_replaces_921_ = lean_ctor_get(v_s_918_, 3);
v_uses_922_ = lean_ctor_get(v_t_919_, 1);
v_gives_923_ = lean_ctor_get(v_t_919_, 2);
v_replaces_924_ = lean_ctor_get(v_t_919_, 3);
v___x_931_ = lp_semantics_List_any___at___00PS_meet_spec__1(v_uses_922_, v_gives_920_);
if (v___x_931_ == 0)
{
goto v___jp_925_;
}
else
{
uint8_t v___x_932_; 
v___x_932_ = lean_nat_dec_lt(v_i_915_, v_head_916_);
if (v___x_932_ == 0)
{
return v___x_932_;
}
else
{
goto v___jp_925_;
}
}
v___jp_925_:
{
uint8_t v___x_926_; 
v___x_926_ = lean_nat_dec_eq(v_i_915_, v_head_916_);
if (v___x_926_ == 0)
{
uint8_t v___x_927_; 
v___x_927_ = lp_semantics_List_any___at___00PS_meet_spec__1(v_gives_923_, v_gives_920_);
if (v___x_927_ == 0)
{
uint8_t v___x_928_; 
v___x_928_ = lp_semantics_List_any___at___00PS_meet_spec__1(v_replaces_924_, v_replaces_921_);
if (v___x_928_ == 0)
{
return v___x_917_;
}
else
{
uint8_t v___x_929_; 
v___x_929_ = lp_semantics_PS_Step_excludes(v_s_918_, v_t_919_);
return v___x_929_;
}
}
else
{
uint8_t v___x_930_; 
v___x_930_ = lp_semantics_PS_Step_excludes(v_s_918_, v_t_919_);
return v___x_930_;
}
}
else
{
return v___x_926_;
}
}
}
}
LEAN_EXPORT lean_object* lp_semantics_List_all___at___00PS_wellFormed_spec__2___lam__0___boxed(lean_object* v_i_933_, lean_object* v_head_934_, lean_object* v___x_935_, lean_object* v_s_936_, lean_object* v_t_937_){
_start:
{
uint8_t v___x_600__boxed_938_; uint8_t v_res_939_; lean_object* v_r_940_; 
v___x_600__boxed_938_ = lean_unbox(v___x_935_);
v_res_939_ = lp_semantics_List_all___at___00PS_wellFormed_spec__2___lam__0(v_i_933_, v_head_934_, v___x_600__boxed_938_, v_s_936_, v_t_937_);
lean_dec_ref(v_t_937_);
lean_dec_ref(v_s_936_);
lean_dec(v_head_934_);
lean_dec(v_i_933_);
v_r_940_ = lean_box(v_res_939_);
return v_r_940_;
}
}
LEAN_EXPORT uint8_t lp_semantics_List_all___at___00PS_wellFormed_spec__2(lean_object* v_i_941_, uint8_t v___x_942_, lean_object* v_p_943_, lean_object* v_x_944_){
_start:
{
if (lean_obj_tag(v_x_944_) == 0)
{
uint8_t v___x_945_; 
lean_dec(v_i_941_);
v___x_945_ = 1;
return v___x_945_;
}
else
{
lean_object* v_head_946_; lean_object* v_tail_947_; lean_object* v___x_948_; lean_object* v___f_949_; uint8_t v___x_950_; 
v_head_946_ = lean_ctor_get(v_x_944_, 0);
lean_inc_n(v_head_946_, 2);
v_tail_947_ = lean_ctor_get(v_x_944_, 1);
lean_inc(v_tail_947_);
lean_dec_ref_known(v_x_944_, 2);
v___x_948_ = lean_box(v___x_942_);
lean_inc_n(v_i_941_, 2);
v___f_949_ = lean_alloc_closure((void*)(lp_semantics_List_all___at___00PS_wellFormed_spec__2___lam__0___boxed), 5, 3);
lean_closure_set(v___f_949_, 0, v_i_941_);
lean_closure_set(v___f_949_, 1, v_head_946_);
lean_closure_set(v___f_949_, 2, v___x_948_);
v___x_950_ = lp_semantics_PS_both_x3f(v_p_943_, v_i_941_, v_head_946_, v___f_949_);
if (v___x_950_ == 0)
{
lean_dec(v_tail_947_);
lean_dec(v_i_941_);
return v___x_950_;
}
else
{
v_x_944_ = v_tail_947_;
goto _start;
}
}
}
}
LEAN_EXPORT lean_object* lp_semantics_List_all___at___00PS_wellFormed_spec__2___boxed(lean_object* v_i_952_, lean_object* v___x_953_, lean_object* v_p_954_, lean_object* v_x_955_){
_start:
{
uint8_t v___x_621__boxed_956_; uint8_t v_res_957_; lean_object* v_r_958_; 
v___x_621__boxed_956_ = lean_unbox(v___x_953_);
v_res_957_ = lp_semantics_List_all___at___00PS_wellFormed_spec__2(v_i_952_, v___x_621__boxed_956_, v_p_954_, v_x_955_);
lean_dec(v_p_954_);
v_r_958_ = lean_box(v_res_957_);
return v_r_958_;
}
}
LEAN_EXPORT uint8_t lp_semantics_List_all___at___00PS_wellFormed_spec__3(uint8_t v___x_959_, lean_object* v_p_960_, lean_object* v___x_961_, lean_object* v_x_962_){
_start:
{
if (lean_obj_tag(v_x_962_) == 0)
{
uint8_t v___x_963_; 
lean_dec(v___x_961_);
v___x_963_ = 1;
return v___x_963_;
}
else
{
lean_object* v_head_964_; lean_object* v_tail_965_; uint8_t v___x_966_; 
v_head_964_ = lean_ctor_get(v_x_962_, 0);
lean_inc(v_head_964_);
v_tail_965_ = lean_ctor_get(v_x_962_, 1);
lean_inc(v_tail_965_);
lean_dec_ref_known(v_x_962_, 2);
lean_inc(v___x_961_);
v___x_966_ = lp_semantics_List_all___at___00PS_wellFormed_spec__2(v_head_964_, v___x_959_, v_p_960_, v___x_961_);
if (v___x_966_ == 0)
{
lean_dec(v_tail_965_);
lean_dec(v___x_961_);
return v___x_966_;
}
else
{
v_x_962_ = v_tail_965_;
goto _start;
}
}
}
}
LEAN_EXPORT lean_object* lp_semantics_List_all___at___00PS_wellFormed_spec__3___boxed(lean_object* v___x_968_, lean_object* v_p_969_, lean_object* v___x_970_, lean_object* v_x_971_){
_start:
{
uint8_t v___x_641__boxed_972_; uint8_t v_res_973_; lean_object* v_r_974_; 
v___x_641__boxed_972_ = lean_unbox(v___x_968_);
v_res_973_ = lp_semantics_List_all___at___00PS_wellFormed_spec__3(v___x_641__boxed_972_, v_p_969_, v___x_970_, v_x_971_);
lean_dec(v_p_969_);
v_r_974_ = lean_box(v_res_973_);
return v_r_974_;
}
}
LEAN_EXPORT uint8_t lp_semantics_List_all___at___00PS_wellFormed_spec__0(lean_object* v___x_975_, lean_object* v_x_976_){
_start:
{
if (lean_obj_tag(v_x_976_) == 0)
{
uint8_t v___x_977_; 
v___x_977_ = 1;
return v___x_977_;
}
else
{
lean_object* v_head_978_; lean_object* v_tail_979_; uint8_t v___x_980_; 
v_head_978_ = lean_ctor_get(v_x_976_, 0);
v_tail_979_ = lean_ctor_get(v_x_976_, 1);
v___x_980_ = lp_semantics_List_elem___at___00PS_meet_spec__0(v_head_978_, v___x_975_);
if (v___x_980_ == 0)
{
return v___x_980_;
}
else
{
v_x_976_ = v_tail_979_;
goto _start;
}
}
}
}
LEAN_EXPORT lean_object* lp_semantics_List_all___at___00PS_wellFormed_spec__0___boxed(lean_object* v___x_982_, lean_object* v_x_983_){
_start:
{
uint8_t v_res_984_; lean_object* v_r_985_; 
v_res_984_ = lp_semantics_List_all___at___00PS_wellFormed_spec__0(v___x_982_, v_x_983_);
lean_dec(v_x_983_);
lean_dec(v___x_982_);
v_r_985_ = lean_box(v_res_984_);
return v_r_985_;
}
}
LEAN_EXPORT uint8_t lp_semantics_List_all___at___00PS_wellFormed_spec__1(lean_object* v_x_986_){
_start:
{
if (lean_obj_tag(v_x_986_) == 0)
{
uint8_t v___x_987_; 
v___x_987_ = 1;
return v___x_987_;
}
else
{
lean_object* v_head_988_; lean_object* v_tail_989_; lean_object* v_uses_990_; lean_object* v_gives_991_; lean_object* v_replaces_992_; uint8_t v___x_993_; 
v_head_988_ = lean_ctor_get(v_x_986_, 0);
lean_inc(v_head_988_);
v_tail_989_ = lean_ctor_get(v_x_986_, 1);
lean_inc(v_tail_989_);
lean_dec_ref_known(v_x_986_, 2);
v_uses_990_ = lean_ctor_get(v_head_988_, 1);
v_gives_991_ = lean_ctor_get(v_head_988_, 2);
v_replaces_992_ = lean_ctor_get(v_head_988_, 3);
lean_inc(v_replaces_992_);
v___x_993_ = lp_semantics_List_all___at___00PS_wellFormed_spec__0(v_uses_990_, v_replaces_992_);
if (v___x_993_ == 0)
{
lean_dec(v_replaces_992_);
lean_dec(v_tail_989_);
lean_dec(v_head_988_);
return v___x_993_;
}
else
{
lean_object* v___x_994_; uint8_t v___x_995_; 
v___x_994_ = lp_semantics_PS_Step_restores(v_head_988_);
v___x_995_ = lp_semantics_List_all___at___00PS_wellFormed_spec__0(v_replaces_992_, v___x_994_);
lean_dec(v___x_994_);
if (v___x_995_ == 0)
{
lean_dec(v_replaces_992_);
lean_dec(v_tail_989_);
lean_dec(v_head_988_);
return v___x_995_;
}
else
{
lean_object* v___x_996_; lean_object* v___x_997_; uint8_t v___x_998_; 
v___x_996_ = l_List_lengthTR___redArg(v_gives_991_);
v___x_997_ = lean_unsigned_to_nat(1u);
v___x_998_ = lean_nat_dec_le(v___x_996_, v___x_997_);
lean_dec(v___x_996_);
if (v___x_998_ == 0)
{
lean_dec(v_replaces_992_);
lean_dec(v_tail_989_);
lean_dec(v_head_988_);
return v___x_998_;
}
else
{
uint8_t v___x_999_; 
v___x_999_ = lp_semantics_PS_Step_changes(v_head_988_);
if (v___x_999_ == 0)
{
uint8_t v___x_1000_; 
v___x_1000_ = l_List_isEmpty___redArg(v_replaces_992_);
lean_dec(v_replaces_992_);
if (v___x_1000_ == 0)
{
lean_dec(v_tail_989_);
return v___x_1000_;
}
else
{
v_x_986_ = v_tail_989_;
goto _start;
}
}
else
{
lean_dec(v_replaces_992_);
v_x_986_ = v_tail_989_;
goto _start;
}
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_semantics_List_all___at___00PS_wellFormed_spec__1___boxed(lean_object* v_x_1003_){
_start:
{
uint8_t v_res_1004_; lean_object* v_r_1005_; 
v_res_1004_ = lp_semantics_List_all___at___00PS_wellFormed_spec__1(v_x_1003_);
v_r_1005_ = lean_box(v_res_1004_);
return v_r_1005_;
}
}
LEAN_EXPORT uint8_t lp_semantics_PS_wellFormed(lean_object* v_p_1006_){
_start:
{
uint8_t v___x_1007_; 
lean_inc(v_p_1006_);
v___x_1007_ = lp_semantics_List_all___at___00PS_wellFormed_spec__1(v_p_1006_);
if (v___x_1007_ == 0)
{
lean_dec(v_p_1006_);
return v___x_1007_;
}
else
{
lean_object* v___x_1008_; lean_object* v___x_1009_; uint8_t v___x_1010_; 
v___x_1008_ = l_List_lengthTR___redArg(v_p_1006_);
v___x_1009_ = l_List_range(v___x_1008_);
lean_inc(v___x_1009_);
v___x_1010_ = lp_semantics_List_all___at___00PS_wellFormed_spec__3(v___x_1007_, v_p_1006_, v___x_1009_, v___x_1009_);
lean_dec(v_p_1006_);
return v___x_1010_;
}
}
}
LEAN_EXPORT lean_object* lp_semantics_PS_wellFormed___boxed(lean_object* v_p_1011_){
_start:
{
uint8_t v_res_1012_; lean_object* v_r_1013_; 
v_res_1012_ = lp_semantics_PS_wellFormed(v_p_1011_);
v_r_1013_ = lean_box(v_res_1012_);
return v_r_1013_;
}
}
lean_object* initialize_Init(uint8_t builtin);
lean_object* initialize_Init(uint8_t builtin);
lean_object* initialize_semantics_Process(uint8_t builtin);
void lean_initialize_runtime_module();
static bool _G_initialized = false;
LEAN_EXPORT lean_object* initialize_semantics_Derive(uint8_t builtin) {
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
res = initialize_semantics_Process(builtin);
if (lean_io_result_is_error(res)) return res;
lean_dec_ref(res);
return lean_io_result_mk_ok(lean_box(0));
}
#ifdef __cplusplus
}
#endif

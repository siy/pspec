// Lean compiler output
// Module: Process
// Imports: public import Init public meta import Init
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
lean_object* l_instDecidableEqString___boxed(lean_object*, lean_object*);
uint8_t l_instDecidableEqList___redArg(lean_object*, lean_object*, lean_object*);
uint8_t lean_string_dec_eq(lean_object*, lean_object*);
uint8_t lean_nat_dec_eq(lean_object*, lean_object*);
lean_object* lean_nat_sub(lean_object*, lean_object*);
uint8_t l_List_elem___at___00Lean_Meta_Occurrences_contains_spec__0(lean_object*, lean_object*);
lean_object* l_List_reverse___redArg(lean_object*);
lean_object* l_List_get_x3fInternal___redArg(lean_object*, lean_object*);
lean_object* l_List_appendTR___redArg(lean_object*, lean_object*);
lean_object* lean_obj_tag_nat(lean_object*);
lean_object* lean_nat_to_int(lean_object*);
lean_object* l_String_quote(lean_object*);
lean_object* lean_string_length(lean_object*);
lean_object* l_Repr_addAppParen(lean_object*, lean_object*);
lean_object* l_Nat_reprFast(lean_object*);
lean_object* l_Std_Format_fill(lean_object*);
lean_object* l_List_lengthTR___redArg(lean_object*);
lean_object* l_List_range(lean_object*);
lean_object* l_List_repr_x27___at___00Lean_Syntax_instReprPreresolved_repr_spec__0___redArg(lean_object*);
uint8_t lean_nat_dec_le(lean_object*, lean_object*);
lean_object* l_instDecidableEqNat___boxed(lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_semantics_PS_instDecidableEqCondition_decEq(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_PS_instDecidableEqCondition_decEq___boxed(lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_semantics_PS_instDecidableEqCondition(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_PS_instDecidableEqCondition___boxed(lean_object*, lean_object*);
static const lean_string_object lp_semantics_PS_instReprCondition_repr___redArg___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 3, .m_capacity = 3, .m_length = 2, .m_data = "{ "};
static const lean_object* lp_semantics_PS_instReprCondition_repr___redArg___closed__0 = (const lean_object*)&lp_semantics_PS_instReprCondition_repr___redArg___closed__0_value;
static const lean_string_object lp_semantics_PS_instReprCondition_repr___redArg___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 5, .m_capacity = 5, .m_length = 4, .m_data = "fact"};
static const lean_object* lp_semantics_PS_instReprCondition_repr___redArg___closed__1 = (const lean_object*)&lp_semantics_PS_instReprCondition_repr___redArg___closed__1_value;
static const lean_ctor_object lp_semantics_PS_instReprCondition_repr___redArg___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 3}, .m_objs = {((lean_object*)&lp_semantics_PS_instReprCondition_repr___redArg___closed__1_value)}};
static const lean_object* lp_semantics_PS_instReprCondition_repr___redArg___closed__2 = (const lean_object*)&lp_semantics_PS_instReprCondition_repr___redArg___closed__2_value;
static const lean_ctor_object lp_semantics_PS_instReprCondition_repr___redArg___closed__3_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 5}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)&lp_semantics_PS_instReprCondition_repr___redArg___closed__2_value)}};
static const lean_object* lp_semantics_PS_instReprCondition_repr___redArg___closed__3 = (const lean_object*)&lp_semantics_PS_instReprCondition_repr___redArg___closed__3_value;
static const lean_string_object lp_semantics_PS_instReprCondition_repr___redArg___closed__4_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 5, .m_capacity = 5, .m_length = 4, .m_data = " := "};
static const lean_object* lp_semantics_PS_instReprCondition_repr___redArg___closed__4 = (const lean_object*)&lp_semantics_PS_instReprCondition_repr___redArg___closed__4_value;
static const lean_ctor_object lp_semantics_PS_instReprCondition_repr___redArg___closed__5_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 3}, .m_objs = {((lean_object*)&lp_semantics_PS_instReprCondition_repr___redArg___closed__4_value)}};
static const lean_object* lp_semantics_PS_instReprCondition_repr___redArg___closed__5 = (const lean_object*)&lp_semantics_PS_instReprCondition_repr___redArg___closed__5_value;
static const lean_ctor_object lp_semantics_PS_instReprCondition_repr___redArg___closed__6_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 5}, .m_objs = {((lean_object*)&lp_semantics_PS_instReprCondition_repr___redArg___closed__3_value),((lean_object*)&lp_semantics_PS_instReprCondition_repr___redArg___closed__5_value)}};
static const lean_object* lp_semantics_PS_instReprCondition_repr___redArg___closed__6 = (const lean_object*)&lp_semantics_PS_instReprCondition_repr___redArg___closed__6_value;
static lean_once_cell_t lp_semantics_PS_instReprCondition_repr___redArg___closed__7_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_semantics_PS_instReprCondition_repr___redArg___closed__7;
static const lean_string_object lp_semantics_PS_instReprCondition_repr___redArg___closed__8_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 2, .m_capacity = 2, .m_length = 1, .m_data = ","};
static const lean_object* lp_semantics_PS_instReprCondition_repr___redArg___closed__8 = (const lean_object*)&lp_semantics_PS_instReprCondition_repr___redArg___closed__8_value;
static const lean_ctor_object lp_semantics_PS_instReprCondition_repr___redArg___closed__9_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 3}, .m_objs = {((lean_object*)&lp_semantics_PS_instReprCondition_repr___redArg___closed__8_value)}};
static const lean_object* lp_semantics_PS_instReprCondition_repr___redArg___closed__9 = (const lean_object*)&lp_semantics_PS_instReprCondition_repr___redArg___closed__9_value;
static const lean_string_object lp_semantics_PS_instReprCondition_repr___redArg___closed__10_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 5, .m_capacity = 5, .m_length = 4, .m_data = "case"};
static const lean_object* lp_semantics_PS_instReprCondition_repr___redArg___closed__10 = (const lean_object*)&lp_semantics_PS_instReprCondition_repr___redArg___closed__10_value;
static const lean_ctor_object lp_semantics_PS_instReprCondition_repr___redArg___closed__11_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 3}, .m_objs = {((lean_object*)&lp_semantics_PS_instReprCondition_repr___redArg___closed__10_value)}};
static const lean_object* lp_semantics_PS_instReprCondition_repr___redArg___closed__11 = (const lean_object*)&lp_semantics_PS_instReprCondition_repr___redArg___closed__11_value;
static const lean_string_object lp_semantics_PS_instReprCondition_repr___redArg___closed__12_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 3, .m_capacity = 3, .m_length = 2, .m_data = " }"};
static const lean_object* lp_semantics_PS_instReprCondition_repr___redArg___closed__12 = (const lean_object*)&lp_semantics_PS_instReprCondition_repr___redArg___closed__12_value;
static lean_once_cell_t lp_semantics_PS_instReprCondition_repr___redArg___closed__13_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_semantics_PS_instReprCondition_repr___redArg___closed__13;
static lean_once_cell_t lp_semantics_PS_instReprCondition_repr___redArg___closed__14_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_semantics_PS_instReprCondition_repr___redArg___closed__14;
static const lean_ctor_object lp_semantics_PS_instReprCondition_repr___redArg___closed__15_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 3}, .m_objs = {((lean_object*)&lp_semantics_PS_instReprCondition_repr___redArg___closed__0_value)}};
static const lean_object* lp_semantics_PS_instReprCondition_repr___redArg___closed__15 = (const lean_object*)&lp_semantics_PS_instReprCondition_repr___redArg___closed__15_value;
static const lean_ctor_object lp_semantics_PS_instReprCondition_repr___redArg___closed__16_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 3}, .m_objs = {((lean_object*)&lp_semantics_PS_instReprCondition_repr___redArg___closed__12_value)}};
static const lean_object* lp_semantics_PS_instReprCondition_repr___redArg___closed__16 = (const lean_object*)&lp_semantics_PS_instReprCondition_repr___redArg___closed__16_value;
LEAN_EXPORT lean_object* lp_semantics_PS_instReprCondition_repr___redArg(lean_object*);
LEAN_EXPORT lean_object* lp_semantics_PS_instReprCondition_repr(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_PS_instReprCondition_repr___boxed(lean_object*, lean_object*);
static const lean_closure_object lp_semantics_PS_instReprCondition___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_closure_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 245}, .m_fun = (void*)lp_semantics_PS_instReprCondition_repr___boxed, .m_arity = 2, .m_num_fixed = 0, .m_objs = {} };
static const lean_object* lp_semantics_PS_instReprCondition___closed__0 = (const lean_object*)&lp_semantics_PS_instReprCondition___closed__0_value;
LEAN_EXPORT const lean_object* lp_semantics_PS_instReprCondition = (const lean_object*)&lp_semantics_PS_instReprCondition___closed__0_value;
LEAN_EXPORT lean_object* lp_semantics_PS_Effect_ctorIdx___impl(lean_object*);
LEAN_EXPORT lean_object* lp_semantics_PS_Effect_ctorIdx___impl___boxed(lean_object*);
LEAN_EXPORT lean_object* lp_semantics_PS_Effect_ctorElim___redArg(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_PS_Effect_ctorElim(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_PS_Effect_ctorElim___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_PS_Effect_nothing_elim___redArg(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_PS_Effect_nothing_elim(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_PS_Effect_change_elim___redArg(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_PS_Effect_change_elim(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_PS_Effect_forGood_elim___redArg(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_PS_Effect_forGood_elim(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_semantics_PS_instDecidableEqEffect_decEq(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_PS_instDecidableEqEffect_decEq___boxed(lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_semantics_PS_instDecidableEqEffect(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_PS_instDecidableEqEffect___boxed(lean_object*, lean_object*);
static const lean_string_object lp_semantics_PS_instReprEffect_repr___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 18, .m_capacity = 18, .m_length = 17, .m_data = "PS.Effect.nothing"};
static const lean_object* lp_semantics_PS_instReprEffect_repr___closed__0 = (const lean_object*)&lp_semantics_PS_instReprEffect_repr___closed__0_value;
static const lean_ctor_object lp_semantics_PS_instReprEffect_repr___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 3}, .m_objs = {((lean_object*)&lp_semantics_PS_instReprEffect_repr___closed__0_value)}};
static const lean_object* lp_semantics_PS_instReprEffect_repr___closed__1 = (const lean_object*)&lp_semantics_PS_instReprEffect_repr___closed__1_value;
static const lean_string_object lp_semantics_PS_instReprEffect_repr___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 18, .m_capacity = 18, .m_length = 17, .m_data = "PS.Effect.forGood"};
static const lean_object* lp_semantics_PS_instReprEffect_repr___closed__2 = (const lean_object*)&lp_semantics_PS_instReprEffect_repr___closed__2_value;
static const lean_ctor_object lp_semantics_PS_instReprEffect_repr___closed__3_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 3}, .m_objs = {((lean_object*)&lp_semantics_PS_instReprEffect_repr___closed__2_value)}};
static const lean_object* lp_semantics_PS_instReprEffect_repr___closed__3 = (const lean_object*)&lp_semantics_PS_instReprEffect_repr___closed__3_value;
static lean_once_cell_t lp_semantics_PS_instReprEffect_repr___closed__4_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_semantics_PS_instReprEffect_repr___closed__4;
static lean_once_cell_t lp_semantics_PS_instReprEffect_repr___closed__5_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_semantics_PS_instReprEffect_repr___closed__5;
static const lean_string_object lp_semantics_PS_instReprEffect_repr___closed__6_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 17, .m_capacity = 17, .m_length = 16, .m_data = "PS.Effect.change"};
static const lean_object* lp_semantics_PS_instReprEffect_repr___closed__6 = (const lean_object*)&lp_semantics_PS_instReprEffect_repr___closed__6_value;
static const lean_ctor_object lp_semantics_PS_instReprEffect_repr___closed__7_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 3}, .m_objs = {((lean_object*)&lp_semantics_PS_instReprEffect_repr___closed__6_value)}};
static const lean_object* lp_semantics_PS_instReprEffect_repr___closed__7 = (const lean_object*)&lp_semantics_PS_instReprEffect_repr___closed__7_value;
static const lean_ctor_object lp_semantics_PS_instReprEffect_repr___closed__8_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 5}, .m_objs = {((lean_object*)&lp_semantics_PS_instReprEffect_repr___closed__7_value),((lean_object*)(((size_t)(1) << 1) | 1))}};
static const lean_object* lp_semantics_PS_instReprEffect_repr___closed__8 = (const lean_object*)&lp_semantics_PS_instReprEffect_repr___closed__8_value;
LEAN_EXPORT lean_object* lp_semantics_PS_instReprEffect_repr(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_PS_instReprEffect_repr___boxed(lean_object*, lean_object*);
static const lean_closure_object lp_semantics_PS_instReprEffect___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_closure_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 245}, .m_fun = (void*)lp_semantics_PS_instReprEffect_repr___boxed, .m_arity = 2, .m_num_fixed = 0, .m_objs = {} };
static const lean_object* lp_semantics_PS_instReprEffect___closed__0 = (const lean_object*)&lp_semantics_PS_instReprEffect___closed__0_value;
LEAN_EXPORT const lean_object* lp_semantics_PS_instReprEffect = (const lean_object*)&lp_semantics_PS_instReprEffect___closed__0_value;
static const lean_string_object lp_semantics_Option_repr___at___00PS_instReprStep_repr_spec__0___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 5, .m_capacity = 5, .m_length = 4, .m_data = "none"};
static const lean_object* lp_semantics_Option_repr___at___00PS_instReprStep_repr_spec__0___closed__0 = (const lean_object*)&lp_semantics_Option_repr___at___00PS_instReprStep_repr_spec__0___closed__0_value;
static const lean_ctor_object lp_semantics_Option_repr___at___00PS_instReprStep_repr_spec__0___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 3}, .m_objs = {((lean_object*)&lp_semantics_Option_repr___at___00PS_instReprStep_repr_spec__0___closed__0_value)}};
static const lean_object* lp_semantics_Option_repr___at___00PS_instReprStep_repr_spec__0___closed__1 = (const lean_object*)&lp_semantics_Option_repr___at___00PS_instReprStep_repr_spec__0___closed__1_value;
static const lean_string_object lp_semantics_Option_repr___at___00PS_instReprStep_repr_spec__0___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 6, .m_capacity = 6, .m_length = 5, .m_data = "some "};
static const lean_object* lp_semantics_Option_repr___at___00PS_instReprStep_repr_spec__0___closed__2 = (const lean_object*)&lp_semantics_Option_repr___at___00PS_instReprStep_repr_spec__0___closed__2_value;
static const lean_ctor_object lp_semantics_Option_repr___at___00PS_instReprStep_repr_spec__0___closed__3_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 3}, .m_objs = {((lean_object*)&lp_semantics_Option_repr___at___00PS_instReprStep_repr_spec__0___closed__2_value)}};
static const lean_object* lp_semantics_Option_repr___at___00PS_instReprStep_repr_spec__0___closed__3 = (const lean_object*)&lp_semantics_Option_repr___at___00PS_instReprStep_repr_spec__0___closed__3_value;
LEAN_EXPORT lean_object* lp_semantics_Option_repr___at___00PS_instReprStep_repr_spec__0(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_Option_repr___at___00PS_instReprStep_repr_spec__0___boxed(lean_object*, lean_object*);
static const lean_string_object lp_semantics_PS_instReprStep_repr___redArg___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 5, .m_capacity = 5, .m_length = 4, .m_data = "name"};
static const lean_object* lp_semantics_PS_instReprStep_repr___redArg___closed__0 = (const lean_object*)&lp_semantics_PS_instReprStep_repr___redArg___closed__0_value;
static const lean_ctor_object lp_semantics_PS_instReprStep_repr___redArg___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 3}, .m_objs = {((lean_object*)&lp_semantics_PS_instReprStep_repr___redArg___closed__0_value)}};
static const lean_object* lp_semantics_PS_instReprStep_repr___redArg___closed__1 = (const lean_object*)&lp_semantics_PS_instReprStep_repr___redArg___closed__1_value;
static const lean_ctor_object lp_semantics_PS_instReprStep_repr___redArg___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 5}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)&lp_semantics_PS_instReprStep_repr___redArg___closed__1_value)}};
static const lean_object* lp_semantics_PS_instReprStep_repr___redArg___closed__2 = (const lean_object*)&lp_semantics_PS_instReprStep_repr___redArg___closed__2_value;
static const lean_ctor_object lp_semantics_PS_instReprStep_repr___redArg___closed__3_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 5}, .m_objs = {((lean_object*)&lp_semantics_PS_instReprStep_repr___redArg___closed__2_value),((lean_object*)&lp_semantics_PS_instReprCondition_repr___redArg___closed__5_value)}};
static const lean_object* lp_semantics_PS_instReprStep_repr___redArg___closed__3 = (const lean_object*)&lp_semantics_PS_instReprStep_repr___redArg___closed__3_value;
static const lean_string_object lp_semantics_PS_instReprStep_repr___redArg___closed__4_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 5, .m_capacity = 5, .m_length = 4, .m_data = "uses"};
static const lean_object* lp_semantics_PS_instReprStep_repr___redArg___closed__4 = (const lean_object*)&lp_semantics_PS_instReprStep_repr___redArg___closed__4_value;
static const lean_ctor_object lp_semantics_PS_instReprStep_repr___redArg___closed__5_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 3}, .m_objs = {((lean_object*)&lp_semantics_PS_instReprStep_repr___redArg___closed__4_value)}};
static const lean_object* lp_semantics_PS_instReprStep_repr___redArg___closed__5 = (const lean_object*)&lp_semantics_PS_instReprStep_repr___redArg___closed__5_value;
static const lean_string_object lp_semantics_PS_instReprStep_repr___redArg___closed__6_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 6, .m_capacity = 6, .m_length = 5, .m_data = "gives"};
static const lean_object* lp_semantics_PS_instReprStep_repr___redArg___closed__6 = (const lean_object*)&lp_semantics_PS_instReprStep_repr___redArg___closed__6_value;
static const lean_ctor_object lp_semantics_PS_instReprStep_repr___redArg___closed__7_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 3}, .m_objs = {((lean_object*)&lp_semantics_PS_instReprStep_repr___redArg___closed__6_value)}};
static const lean_object* lp_semantics_PS_instReprStep_repr___redArg___closed__7 = (const lean_object*)&lp_semantics_PS_instReprStep_repr___redArg___closed__7_value;
static lean_once_cell_t lp_semantics_PS_instReprStep_repr___redArg___closed__8_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_semantics_PS_instReprStep_repr___redArg___closed__8;
static const lean_string_object lp_semantics_PS_instReprStep_repr___redArg___closed__9_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 9, .m_capacity = 9, .m_length = 8, .m_data = "replaces"};
static const lean_object* lp_semantics_PS_instReprStep_repr___redArg___closed__9 = (const lean_object*)&lp_semantics_PS_instReprStep_repr___redArg___closed__9_value;
static const lean_ctor_object lp_semantics_PS_instReprStep_repr___redArg___closed__10_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 3}, .m_objs = {((lean_object*)&lp_semantics_PS_instReprStep_repr___redArg___closed__9_value)}};
static const lean_object* lp_semantics_PS_instReprStep_repr___redArg___closed__10 = (const lean_object*)&lp_semantics_PS_instReprStep_repr___redArg___closed__10_value;
static lean_once_cell_t lp_semantics_PS_instReprStep_repr___redArg___closed__11_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_semantics_PS_instReprStep_repr___redArg___closed__11;
static const lean_string_object lp_semantics_PS_instReprStep_repr___redArg___closed__12_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 7, .m_capacity = 7, .m_length = 6, .m_data = "effect"};
static const lean_object* lp_semantics_PS_instReprStep_repr___redArg___closed__12 = (const lean_object*)&lp_semantics_PS_instReprStep_repr___redArg___closed__12_value;
static const lean_ctor_object lp_semantics_PS_instReprStep_repr___redArg___closed__13_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 3}, .m_objs = {((lean_object*)&lp_semantics_PS_instReprStep_repr___redArg___closed__12_value)}};
static const lean_object* lp_semantics_PS_instReprStep_repr___redArg___closed__13 = (const lean_object*)&lp_semantics_PS_instReprStep_repr___redArg___closed__13_value;
static lean_once_cell_t lp_semantics_PS_instReprStep_repr___redArg___closed__14_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_semantics_PS_instReprStep_repr___redArg___closed__14;
static const lean_string_object lp_semantics_PS_instReprStep_repr___redArg___closed__15_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 10, .m_capacity = 10, .m_length = 9, .m_data = "condition"};
static const lean_object* lp_semantics_PS_instReprStep_repr___redArg___closed__15 = (const lean_object*)&lp_semantics_PS_instReprStep_repr___redArg___closed__15_value;
static const lean_ctor_object lp_semantics_PS_instReprStep_repr___redArg___closed__16_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 3}, .m_objs = {((lean_object*)&lp_semantics_PS_instReprStep_repr___redArg___closed__15_value)}};
static const lean_object* lp_semantics_PS_instReprStep_repr___redArg___closed__16 = (const lean_object*)&lp_semantics_PS_instReprStep_repr___redArg___closed__16_value;
static lean_once_cell_t lp_semantics_PS_instReprStep_repr___redArg___closed__17_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_semantics_PS_instReprStep_repr___redArg___closed__17;
LEAN_EXPORT lean_object* lp_semantics_PS_instReprStep_repr___redArg(lean_object*);
LEAN_EXPORT lean_object* lp_semantics_PS_instReprStep_repr(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_PS_instReprStep_repr___boxed(lean_object*, lean_object*);
static const lean_closure_object lp_semantics_PS_instReprStep___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_closure_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 245}, .m_fun = (void*)lp_semantics_PS_instReprStep_repr___boxed, .m_arity = 2, .m_num_fixed = 0, .m_objs = {} };
static const lean_object* lp_semantics_PS_instReprStep___closed__0 = (const lean_object*)&lp_semantics_PS_instReprStep___closed__0_value;
LEAN_EXPORT const lean_object* lp_semantics_PS_instReprStep = (const lean_object*)&lp_semantics_PS_instReprStep___closed__0_value;
LEAN_EXPORT uint8_t lp_semantics_List_elem___at___00PS_meet_spec__0(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_List_elem___at___00PS_meet_spec__0___boxed(lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_semantics_List_any___at___00PS_meet_spec__1(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_List_any___at___00PS_meet_spec__1___boxed(lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_semantics_PS_meet(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_PS_meet___boxed(lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_semantics_PS_Step_changes(lean_object*);
LEAN_EXPORT lean_object* lp_semantics_PS_Step_changes___boxed(lean_object*);
LEAN_EXPORT uint8_t lp_semantics_PS_Step_isForGood(lean_object*);
LEAN_EXPORT lean_object* lp_semantics_PS_Step_isForGood___boxed(lean_object*);
LEAN_EXPORT lean_object* lp_semantics_PS_Step_restores(lean_object*);
LEAN_EXPORT lean_object* lp_semantics_PS_Step_restores___boxed(lean_object*);
LEAN_EXPORT uint8_t lp_semantics_PS_Step_runsIn(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_PS_Step_runsIn___boxed(lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_semantics_PS_Step_excludes(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_PS_Step_excludes___boxed(lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_semantics_instBEqOption_beq___at___00PS_Step_runsWith_spec__0(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_instBEqOption_beq___at___00PS_Step_runsWith_spec__0___boxed(lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_semantics_PS_Step_runsWith(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_PS_Step_runsWith___boxed(lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_semantics_PS_at_x3f(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_PS_at_x3f___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_semantics_PS_both_x3f(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_PS_both_x3f___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_semantics_PS_feeds___lam__0(uint8_t, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_PS_feeds___lam__0___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_semantics_PS_feeds(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_PS_feeds___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_semantics_PS_before_go(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_semantics_List_any___at___00PS_before_go_spec__0(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_List_any___at___00PS_before_go_spec__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_PS_before_go___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_semantics_PS_before(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_PS_before___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_semantics_List_any___at___00PS_isThere_spec__1___lam__0(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_List_any___at___00PS_isThere_spec__1___lam__0___boxed(lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_semantics_List_any___at___00PS_isThere_spec__1(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_List_any___at___00PS_isThere_spec__1___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_semantics_List_any___at___00PS_isThere_spec__0(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_List_any___at___00PS_isThere_spec__0___boxed(lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_semantics_List_all___at___00PS_isThere_spec__2(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_List_all___at___00PS_isThere_spec__2___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_semantics_PS_isThere___lam__0(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_PS_isThere___lam__0___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_semantics_PS_isThere(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_PS_isThere___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_semantics_PS_mayStart___lam__0(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_PS_mayStart___lam__0___boxed(lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_semantics_List_all___at___00PS_mayStart_spec__0(lean_object*, lean_object*, uint8_t, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_List_all___at___00PS_mayStart_spec__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_semantics_PS_mayStart(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_PS_mayStart___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_semantics_PS_usesUp___lam__0(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_PS_usesUp___lam__0___boxed(lean_object*, lean_object*);
static const lean_closure_object lp_semantics_PS_usesUp___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_closure_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 245}, .m_fun = (void*)lp_semantics_PS_usesUp___lam__0___boxed, .m_arity = 2, .m_num_fixed = 0, .m_objs = {} };
static const lean_object* lp_semantics_PS_usesUp___closed__0 = (const lean_object*)&lp_semantics_PS_usesUp___closed__0_value;
LEAN_EXPORT uint8_t lp_semantics_PS_usesUp(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_PS_usesUp___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_List_filterTR_loop___at___00PS_inPlace_spec__0(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_List_filterTR_loop___at___00PS_inPlace_spec__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_closure_object lp_semantics_PS_inPlace___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_closure_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 245}, .m_fun = (void*)lp_semantics_PS_Step_changes___boxed, .m_arity = 1, .m_num_fixed = 0, .m_objs = {} };
static const lean_object* lp_semantics_PS_inPlace___closed__0 = (const lean_object*)&lp_semantics_PS_inPlace___closed__0_value;
LEAN_EXPORT lean_object* lp_semantics_PS_inPlace(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_PS_inPlace___boxed(lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_semantics_List_filterTR_loop___at___00PS_broughtBack_spec__0___lam__0(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_List_filterTR_loop___at___00PS_broughtBack_spec__0___lam__0___boxed(lean_object*, lean_object*);
static const lean_closure_object lp_semantics_List_filterTR_loop___at___00PS_broughtBack_spec__0___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_closure_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 245}, .m_fun = (void*)lp_semantics_List_filterTR_loop___at___00PS_broughtBack_spec__0___lam__0___boxed, .m_arity = 2, .m_num_fixed = 0, .m_objs = {} };
static const lean_object* lp_semantics_List_filterTR_loop___at___00PS_broughtBack_spec__0___closed__0 = (const lean_object*)&lp_semantics_List_filterTR_loop___at___00PS_broughtBack_spec__0___closed__0_value;
LEAN_EXPORT lean_object* lp_semantics_List_filterTR_loop___at___00PS_broughtBack_spec__0(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_List_filterTR_loop___at___00PS_broughtBack_spec__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_PS_broughtBack(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_PS_broughtBack___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_semantics_PS_instDecidableEqUndone_decEq(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_PS_instDecidableEqUndone_decEq___boxed(lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_semantics_PS_instDecidableEqUndone(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_PS_instDecidableEqUndone___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_Std_Format_joinSep___at___00List_repr_x27___at___00PS_instReprUndone_repr_spec__0_spec__0___lam__0(lean_object*);
LEAN_EXPORT lean_object* lp_semantics_List_foldl___at___00List_foldl___at___00Std_Format_joinSep___at___00List_repr_x27___at___00PS_instReprUndone_repr_spec__0_spec__0_spec__1_spec__2(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_List_foldl___at___00Std_Format_joinSep___at___00List_repr_x27___at___00PS_instReprUndone_repr_spec__0_spec__0_spec__1(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_Std_Format_joinSep___at___00List_repr_x27___at___00PS_instReprUndone_repr_spec__0_spec__0(lean_object*, lean_object*);
static const lean_string_object lp_semantics_List_repr_x27___at___00PS_instReprUndone_repr_spec__0___redArg___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 3, .m_capacity = 3, .m_length = 2, .m_data = "[]"};
static const lean_object* lp_semantics_List_repr_x27___at___00PS_instReprUndone_repr_spec__0___redArg___closed__0 = (const lean_object*)&lp_semantics_List_repr_x27___at___00PS_instReprUndone_repr_spec__0___redArg___closed__0_value;
static const lean_ctor_object lp_semantics_List_repr_x27___at___00PS_instReprUndone_repr_spec__0___redArg___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 3}, .m_objs = {((lean_object*)&lp_semantics_List_repr_x27___at___00PS_instReprUndone_repr_spec__0___redArg___closed__0_value)}};
static const lean_object* lp_semantics_List_repr_x27___at___00PS_instReprUndone_repr_spec__0___redArg___closed__1 = (const lean_object*)&lp_semantics_List_repr_x27___at___00PS_instReprUndone_repr_spec__0___redArg___closed__1_value;
static const lean_string_object lp_semantics_List_repr_x27___at___00PS_instReprUndone_repr_spec__0___redArg___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 2, .m_capacity = 2, .m_length = 1, .m_data = "["};
static const lean_object* lp_semantics_List_repr_x27___at___00PS_instReprUndone_repr_spec__0___redArg___closed__2 = (const lean_object*)&lp_semantics_List_repr_x27___at___00PS_instReprUndone_repr_spec__0___redArg___closed__2_value;
static const lean_ctor_object lp_semantics_List_repr_x27___at___00PS_instReprUndone_repr_spec__0___redArg___closed__3_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 5}, .m_objs = {((lean_object*)&lp_semantics_PS_instReprCondition_repr___redArg___closed__9_value),((lean_object*)(((size_t)(1) << 1) | 1))}};
static const lean_object* lp_semantics_List_repr_x27___at___00PS_instReprUndone_repr_spec__0___redArg___closed__3 = (const lean_object*)&lp_semantics_List_repr_x27___at___00PS_instReprUndone_repr_spec__0___redArg___closed__3_value;
static const lean_string_object lp_semantics_List_repr_x27___at___00PS_instReprUndone_repr_spec__0___redArg___closed__4_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 2, .m_capacity = 2, .m_length = 1, .m_data = "]"};
static const lean_object* lp_semantics_List_repr_x27___at___00PS_instReprUndone_repr_spec__0___redArg___closed__4 = (const lean_object*)&lp_semantics_List_repr_x27___at___00PS_instReprUndone_repr_spec__0___redArg___closed__4_value;
static lean_once_cell_t lp_semantics_List_repr_x27___at___00PS_instReprUndone_repr_spec__0___redArg___closed__5_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_semantics_List_repr_x27___at___00PS_instReprUndone_repr_spec__0___redArg___closed__5;
static lean_once_cell_t lp_semantics_List_repr_x27___at___00PS_instReprUndone_repr_spec__0___redArg___closed__6_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_semantics_List_repr_x27___at___00PS_instReprUndone_repr_spec__0___redArg___closed__6;
static const lean_ctor_object lp_semantics_List_repr_x27___at___00PS_instReprUndone_repr_spec__0___redArg___closed__7_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 3}, .m_objs = {((lean_object*)&lp_semantics_List_repr_x27___at___00PS_instReprUndone_repr_spec__0___redArg___closed__2_value)}};
static const lean_object* lp_semantics_List_repr_x27___at___00PS_instReprUndone_repr_spec__0___redArg___closed__7 = (const lean_object*)&lp_semantics_List_repr_x27___at___00PS_instReprUndone_repr_spec__0___redArg___closed__7_value;
static const lean_ctor_object lp_semantics_List_repr_x27___at___00PS_instReprUndone_repr_spec__0___redArg___closed__8_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 3}, .m_objs = {((lean_object*)&lp_semantics_List_repr_x27___at___00PS_instReprUndone_repr_spec__0___redArg___closed__4_value)}};
static const lean_object* lp_semantics_List_repr_x27___at___00PS_instReprUndone_repr_spec__0___redArg___closed__8 = (const lean_object*)&lp_semantics_List_repr_x27___at___00PS_instReprUndone_repr_spec__0___redArg___closed__8_value;
LEAN_EXPORT lean_object* lp_semantics_List_repr_x27___at___00PS_instReprUndone_repr_spec__0___redArg(lean_object*);
static const lean_string_object lp_semantics_PS_instReprUndone_repr___redArg___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 6, .m_capacity = 6, .m_length = 5, .m_data = "order"};
static const lean_object* lp_semantics_PS_instReprUndone_repr___redArg___closed__0 = (const lean_object*)&lp_semantics_PS_instReprUndone_repr___redArg___closed__0_value;
static const lean_ctor_object lp_semantics_PS_instReprUndone_repr___redArg___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 3}, .m_objs = {((lean_object*)&lp_semantics_PS_instReprUndone_repr___redArg___closed__0_value)}};
static const lean_object* lp_semantics_PS_instReprUndone_repr___redArg___closed__1 = (const lean_object*)&lp_semantics_PS_instReprUndone_repr___redArg___closed__1_value;
static const lean_ctor_object lp_semantics_PS_instReprUndone_repr___redArg___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 5}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)&lp_semantics_PS_instReprUndone_repr___redArg___closed__1_value)}};
static const lean_object* lp_semantics_PS_instReprUndone_repr___redArg___closed__2 = (const lean_object*)&lp_semantics_PS_instReprUndone_repr___redArg___closed__2_value;
static const lean_ctor_object lp_semantics_PS_instReprUndone_repr___redArg___closed__3_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 5}, .m_objs = {((lean_object*)&lp_semantics_PS_instReprUndone_repr___redArg___closed__2_value),((lean_object*)&lp_semantics_PS_instReprCondition_repr___redArg___closed__5_value)}};
static const lean_object* lp_semantics_PS_instReprUndone_repr___redArg___closed__3 = (const lean_object*)&lp_semantics_PS_instReprUndone_repr___redArg___closed__3_value;
static const lean_string_object lp_semantics_PS_instReprUndone_repr___redArg___closed__4_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 7, .m_capacity = 7, .m_length = 6, .m_data = "failed"};
static const lean_object* lp_semantics_PS_instReprUndone_repr___redArg___closed__4 = (const lean_object*)&lp_semantics_PS_instReprUndone_repr___redArg___closed__4_value;
static const lean_ctor_object lp_semantics_PS_instReprUndone_repr___redArg___closed__5_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 3}, .m_objs = {((lean_object*)&lp_semantics_PS_instReprUndone_repr___redArg___closed__4_value)}};
static const lean_object* lp_semantics_PS_instReprUndone_repr___redArg___closed__5 = (const lean_object*)&lp_semantics_PS_instReprUndone_repr___redArg___closed__5_value;
static const lean_string_object lp_semantics_PS_instReprUndone_repr___redArg___closed__6_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 5, .m_capacity = 5, .m_length = 4, .m_data = "left"};
static const lean_object* lp_semantics_PS_instReprUndone_repr___redArg___closed__6 = (const lean_object*)&lp_semantics_PS_instReprUndone_repr___redArg___closed__6_value;
static const lean_ctor_object lp_semantics_PS_instReprUndone_repr___redArg___closed__7_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 3}, .m_objs = {((lean_object*)&lp_semantics_PS_instReprUndone_repr___redArg___closed__6_value)}};
static const lean_object* lp_semantics_PS_instReprUndone_repr___redArg___closed__7 = (const lean_object*)&lp_semantics_PS_instReprUndone_repr___redArg___closed__7_value;
LEAN_EXPORT lean_object* lp_semantics_PS_instReprUndone_repr___redArg(lean_object*);
LEAN_EXPORT lean_object* lp_semantics_PS_instReprUndone_repr(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_PS_instReprUndone_repr___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_List_repr_x27___at___00PS_instReprUndone_repr_spec__0(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_List_repr_x27___at___00PS_instReprUndone_repr_spec__0___boxed(lean_object*, lean_object*);
static const lean_closure_object lp_semantics_PS_instReprUndone___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_closure_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 245}, .m_fun = (void*)lp_semantics_PS_instReprUndone_repr___boxed, .m_arity = 2, .m_num_fixed = 0, .m_objs = {} };
static const lean_object* lp_semantics_PS_instReprUndone___closed__0 = (const lean_object*)&lp_semantics_PS_instReprUndone___closed__0_value;
LEAN_EXPORT const lean_object* lp_semantics_PS_instReprUndone = (const lean_object*)&lp_semantics_PS_instReprUndone___closed__0_value;
LEAN_EXPORT lean_object* lp_semantics_List_filterTR_loop___at___00PS_undo_spec__0(lean_object*, uint8_t, uint8_t, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_List_filterTR_loop___at___00PS_undo_spec__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_List_filterTR_loop___at___00PS_undo_spec__1(lean_object*, uint8_t, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_List_filterTR_loop___at___00PS_undo_spec__1___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_PS_undo(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_PS_undo___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_PS_Ending_ctorIdx___impl(lean_object*);
LEAN_EXPORT lean_object* lp_semantics_PS_Ending_ctorIdx___impl___boxed(lean_object*);
LEAN_EXPORT lean_object* lp_semantics_PS_Ending_ctorElim___redArg(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_PS_Ending_ctorElim(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_PS_Ending_ctorElim___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_PS_Ending_undone_elim___redArg(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_PS_Ending_undone_elim(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_PS_Ending_recorded_elim___redArg(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_PS_Ending_recorded_elim(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_semantics_PS_instDecidableEqEnding_decEq(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_PS_instDecidableEqEnding_decEq___boxed(lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_semantics_PS_instDecidableEqEnding(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_PS_instDecidableEqEnding___boxed(lean_object*, lean_object*);
static const lean_string_object lp_semantics_PS_instReprEnding_repr___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 17, .m_capacity = 17, .m_length = 16, .m_data = "PS.Ending.undone"};
static const lean_object* lp_semantics_PS_instReprEnding_repr___closed__0 = (const lean_object*)&lp_semantics_PS_instReprEnding_repr___closed__0_value;
static const lean_ctor_object lp_semantics_PS_instReprEnding_repr___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 3}, .m_objs = {((lean_object*)&lp_semantics_PS_instReprEnding_repr___closed__0_value)}};
static const lean_object* lp_semantics_PS_instReprEnding_repr___closed__1 = (const lean_object*)&lp_semantics_PS_instReprEnding_repr___closed__1_value;
static const lean_ctor_object lp_semantics_PS_instReprEnding_repr___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 5}, .m_objs = {((lean_object*)&lp_semantics_PS_instReprEnding_repr___closed__1_value),((lean_object*)(((size_t)(1) << 1) | 1))}};
static const lean_object* lp_semantics_PS_instReprEnding_repr___closed__2 = (const lean_object*)&lp_semantics_PS_instReprEnding_repr___closed__2_value;
static const lean_string_object lp_semantics_PS_instReprEnding_repr___closed__3_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 19, .m_capacity = 19, .m_length = 18, .m_data = "PS.Ending.recorded"};
static const lean_object* lp_semantics_PS_instReprEnding_repr___closed__3 = (const lean_object*)&lp_semantics_PS_instReprEnding_repr___closed__3_value;
static const lean_ctor_object lp_semantics_PS_instReprEnding_repr___closed__4_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 3}, .m_objs = {((lean_object*)&lp_semantics_PS_instReprEnding_repr___closed__3_value)}};
static const lean_object* lp_semantics_PS_instReprEnding_repr___closed__4 = (const lean_object*)&lp_semantics_PS_instReprEnding_repr___closed__4_value;
static const lean_ctor_object lp_semantics_PS_instReprEnding_repr___closed__5_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 5}, .m_objs = {((lean_object*)&lp_semantics_PS_instReprEnding_repr___closed__4_value),((lean_object*)(((size_t)(1) << 1) | 1))}};
static const lean_object* lp_semantics_PS_instReprEnding_repr___closed__5 = (const lean_object*)&lp_semantics_PS_instReprEnding_repr___closed__5_value;
LEAN_EXPORT lean_object* lp_semantics_PS_instReprEnding_repr(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_PS_instReprEnding_repr___boxed(lean_object*, lean_object*);
static const lean_closure_object lp_semantics_PS_instReprEnding___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_closure_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 245}, .m_fun = (void*)lp_semantics_PS_instReprEnding_repr___boxed, .m_arity = 2, .m_num_fixed = 0, .m_objs = {} };
static const lean_object* lp_semantics_PS_instReprEnding___closed__0 = (const lean_object*)&lp_semantics_PS_instReprEnding___closed__0_value;
LEAN_EXPORT const lean_object* lp_semantics_PS_instReprEnding = (const lean_object*)&lp_semantics_PS_instReprEnding___closed__0_value;
static const lean_closure_object lp_semantics_List_any___at___00PS_ending_spec__0___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_closure_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 245}, .m_fun = (void*)lp_semantics_PS_Step_isForGood___boxed, .m_arity = 1, .m_num_fixed = 0, .m_objs = {} };
static const lean_object* lp_semantics_List_any___at___00PS_ending_spec__0___closed__0 = (const lean_object*)&lp_semantics_List_any___at___00PS_ending_spec__0___closed__0_value;
LEAN_EXPORT uint8_t lp_semantics_List_any___at___00PS_ending_spec__0(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_List_any___at___00PS_ending_spec__0___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_PS_ending(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_PS_ending___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics___private_Process_0__PS_inPlace_match__1_splitter___redArg(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics___private_Process_0__PS_inPlace_match__1_splitter(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics___private_Process_0__PS_undo_match__1_splitter___redArg(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics___private_Process_0__PS_undo_match__1_splitter___redArg___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics___private_Process_0__PS_undo_match__1_splitter(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics___private_Process_0__PS_undo_match__1_splitter___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_semantics_PS_instDecidableEqCondition_decEq(lean_object* v_x_1_, lean_object* v_x_2_){
_start:
{
lean_object* v_fact_3_; lean_object* v_case_4_; lean_object* v_fact_5_; lean_object* v_case_6_; uint8_t v___x_7_; 
v_fact_3_ = lean_ctor_get(v_x_1_, 0);
v_case_4_ = lean_ctor_get(v_x_1_, 1);
v_fact_5_ = lean_ctor_get(v_x_2_, 0);
v_case_6_ = lean_ctor_get(v_x_2_, 1);
v___x_7_ = lean_string_dec_eq(v_fact_3_, v_fact_5_);
if (v___x_7_ == 0)
{
return v___x_7_;
}
else
{
uint8_t v___x_8_; 
v___x_8_ = lean_string_dec_eq(v_case_4_, v_case_6_);
return v___x_8_;
}
}
}
LEAN_EXPORT lean_object* lp_semantics_PS_instDecidableEqCondition_decEq___boxed(lean_object* v_x_9_, lean_object* v_x_10_){
_start:
{
uint8_t v_res_11_; lean_object* v_r_12_; 
v_res_11_ = lp_semantics_PS_instDecidableEqCondition_decEq(v_x_9_, v_x_10_);
lean_dec_ref(v_x_10_);
lean_dec_ref(v_x_9_);
v_r_12_ = lean_box(v_res_11_);
return v_r_12_;
}
}
LEAN_EXPORT uint8_t lp_semantics_PS_instDecidableEqCondition(lean_object* v_x_13_, lean_object* v_x_14_){
_start:
{
uint8_t v___x_15_; 
v___x_15_ = lp_semantics_PS_instDecidableEqCondition_decEq(v_x_13_, v_x_14_);
return v___x_15_;
}
}
LEAN_EXPORT lean_object* lp_semantics_PS_instDecidableEqCondition___boxed(lean_object* v_x_16_, lean_object* v_x_17_){
_start:
{
uint8_t v_res_18_; lean_object* v_r_19_; 
v_res_18_ = lp_semantics_PS_instDecidableEqCondition(v_x_16_, v_x_17_);
lean_dec_ref(v_x_17_);
lean_dec_ref(v_x_16_);
v_r_19_ = lean_box(v_res_18_);
return v_r_19_;
}
}
static lean_object* _init_lp_semantics_PS_instReprCondition_repr___redArg___closed__7(void){
_start:
{
lean_object* v___x_33_; lean_object* v___x_34_; 
v___x_33_ = lean_unsigned_to_nat(8u);
v___x_34_ = lean_nat_to_int(v___x_33_);
return v___x_34_;
}
}
static lean_object* _init_lp_semantics_PS_instReprCondition_repr___redArg___closed__13(void){
_start:
{
lean_object* v___x_42_; lean_object* v___x_43_; 
v___x_42_ = ((lean_object*)(lp_semantics_PS_instReprCondition_repr___redArg___closed__0));
v___x_43_ = lean_string_length(v___x_42_);
return v___x_43_;
}
}
static lean_object* _init_lp_semantics_PS_instReprCondition_repr___redArg___closed__14(void){
_start:
{
lean_object* v___x_44_; lean_object* v___x_45_; 
v___x_44_ = lean_obj_once(&lp_semantics_PS_instReprCondition_repr___redArg___closed__13, &lp_semantics_PS_instReprCondition_repr___redArg___closed__13_once, _init_lp_semantics_PS_instReprCondition_repr___redArg___closed__13);
v___x_45_ = lean_nat_to_int(v___x_44_);
return v___x_45_;
}
}
LEAN_EXPORT lean_object* lp_semantics_PS_instReprCondition_repr___redArg(lean_object* v_x_50_){
_start:
{
lean_object* v_fact_51_; lean_object* v_case_52_; lean_object* v___x_54_; uint8_t v_isShared_55_; uint8_t v_isSharedCheck_86_; 
v_fact_51_ = lean_ctor_get(v_x_50_, 0);
v_case_52_ = lean_ctor_get(v_x_50_, 1);
v_isSharedCheck_86_ = !lean_is_exclusive(v_x_50_);
if (v_isSharedCheck_86_ == 0)
{
v___x_54_ = v_x_50_;
v_isShared_55_ = v_isSharedCheck_86_;
goto v_resetjp_53_;
}
else
{
lean_inc(v_case_52_);
lean_inc(v_fact_51_);
lean_dec(v_x_50_);
v___x_54_ = lean_box(0);
v_isShared_55_ = v_isSharedCheck_86_;
goto v_resetjp_53_;
}
v_resetjp_53_:
{
lean_object* v___x_56_; lean_object* v___x_57_; lean_object* v___x_58_; lean_object* v___x_59_; lean_object* v___x_60_; lean_object* v___x_62_; 
v___x_56_ = ((lean_object*)(lp_semantics_PS_instReprCondition_repr___redArg___closed__5));
v___x_57_ = ((lean_object*)(lp_semantics_PS_instReprCondition_repr___redArg___closed__6));
v___x_58_ = lean_obj_once(&lp_semantics_PS_instReprCondition_repr___redArg___closed__7, &lp_semantics_PS_instReprCondition_repr___redArg___closed__7_once, _init_lp_semantics_PS_instReprCondition_repr___redArg___closed__7);
v___x_59_ = l_String_quote(v_fact_51_);
v___x_60_ = lean_alloc_ctor(3, 1, 0);
lean_ctor_set(v___x_60_, 0, v___x_59_);
if (v_isShared_55_ == 0)
{
lean_ctor_set_tag(v___x_54_, 4);
lean_ctor_set(v___x_54_, 1, v___x_60_);
lean_ctor_set(v___x_54_, 0, v___x_58_);
v___x_62_ = v___x_54_;
goto v_reusejp_61_;
}
else
{
lean_object* v_reuseFailAlloc_85_; 
v_reuseFailAlloc_85_ = lean_alloc_ctor(4, 2, 0);
lean_ctor_set(v_reuseFailAlloc_85_, 0, v___x_58_);
lean_ctor_set(v_reuseFailAlloc_85_, 1, v___x_60_);
v___x_62_ = v_reuseFailAlloc_85_;
goto v_reusejp_61_;
}
v_reusejp_61_:
{
uint8_t v___x_63_; lean_object* v___x_64_; lean_object* v___x_65_; lean_object* v___x_66_; lean_object* v___x_67_; lean_object* v___x_68_; lean_object* v___x_69_; lean_object* v___x_70_; lean_object* v___x_71_; lean_object* v___x_72_; lean_object* v___x_73_; lean_object* v___x_74_; lean_object* v___x_75_; lean_object* v___x_76_; lean_object* v___x_77_; lean_object* v___x_78_; lean_object* v___x_79_; lean_object* v___x_80_; lean_object* v___x_81_; lean_object* v___x_82_; lean_object* v___x_83_; lean_object* v___x_84_; 
v___x_63_ = 0;
v___x_64_ = lean_alloc_ctor(6, 1, 1);
lean_ctor_set(v___x_64_, 0, v___x_62_);
lean_ctor_set_uint8(v___x_64_, sizeof(void*)*1, v___x_63_);
v___x_65_ = lean_alloc_ctor(5, 2, 0);
lean_ctor_set(v___x_65_, 0, v___x_57_);
lean_ctor_set(v___x_65_, 1, v___x_64_);
v___x_66_ = ((lean_object*)(lp_semantics_PS_instReprCondition_repr___redArg___closed__9));
v___x_67_ = lean_alloc_ctor(5, 2, 0);
lean_ctor_set(v___x_67_, 0, v___x_65_);
lean_ctor_set(v___x_67_, 1, v___x_66_);
v___x_68_ = lean_box(1);
v___x_69_ = lean_alloc_ctor(5, 2, 0);
lean_ctor_set(v___x_69_, 0, v___x_67_);
lean_ctor_set(v___x_69_, 1, v___x_68_);
v___x_70_ = ((lean_object*)(lp_semantics_PS_instReprCondition_repr___redArg___closed__11));
v___x_71_ = lean_alloc_ctor(5, 2, 0);
lean_ctor_set(v___x_71_, 0, v___x_69_);
lean_ctor_set(v___x_71_, 1, v___x_70_);
v___x_72_ = lean_alloc_ctor(5, 2, 0);
lean_ctor_set(v___x_72_, 0, v___x_71_);
lean_ctor_set(v___x_72_, 1, v___x_56_);
v___x_73_ = l_String_quote(v_case_52_);
v___x_74_ = lean_alloc_ctor(3, 1, 0);
lean_ctor_set(v___x_74_, 0, v___x_73_);
v___x_75_ = lean_alloc_ctor(4, 2, 0);
lean_ctor_set(v___x_75_, 0, v___x_58_);
lean_ctor_set(v___x_75_, 1, v___x_74_);
v___x_76_ = lean_alloc_ctor(6, 1, 1);
lean_ctor_set(v___x_76_, 0, v___x_75_);
lean_ctor_set_uint8(v___x_76_, sizeof(void*)*1, v___x_63_);
v___x_77_ = lean_alloc_ctor(5, 2, 0);
lean_ctor_set(v___x_77_, 0, v___x_72_);
lean_ctor_set(v___x_77_, 1, v___x_76_);
v___x_78_ = lean_obj_once(&lp_semantics_PS_instReprCondition_repr___redArg___closed__14, &lp_semantics_PS_instReprCondition_repr___redArg___closed__14_once, _init_lp_semantics_PS_instReprCondition_repr___redArg___closed__14);
v___x_79_ = ((lean_object*)(lp_semantics_PS_instReprCondition_repr___redArg___closed__15));
v___x_80_ = lean_alloc_ctor(5, 2, 0);
lean_ctor_set(v___x_80_, 0, v___x_79_);
lean_ctor_set(v___x_80_, 1, v___x_77_);
v___x_81_ = ((lean_object*)(lp_semantics_PS_instReprCondition_repr___redArg___closed__16));
v___x_82_ = lean_alloc_ctor(5, 2, 0);
lean_ctor_set(v___x_82_, 0, v___x_80_);
lean_ctor_set(v___x_82_, 1, v___x_81_);
v___x_83_ = lean_alloc_ctor(4, 2, 0);
lean_ctor_set(v___x_83_, 0, v___x_78_);
lean_ctor_set(v___x_83_, 1, v___x_82_);
v___x_84_ = lean_alloc_ctor(6, 1, 1);
lean_ctor_set(v___x_84_, 0, v___x_83_);
lean_ctor_set_uint8(v___x_84_, sizeof(void*)*1, v___x_63_);
return v___x_84_;
}
}
}
}
LEAN_EXPORT lean_object* lp_semantics_PS_instReprCondition_repr(lean_object* v_x_87_, lean_object* v_prec_88_){
_start:
{
lean_object* v___x_89_; 
v___x_89_ = lp_semantics_PS_instReprCondition_repr___redArg(v_x_87_);
return v___x_89_;
}
}
LEAN_EXPORT lean_object* lp_semantics_PS_instReprCondition_repr___boxed(lean_object* v_x_90_, lean_object* v_prec_91_){
_start:
{
lean_object* v_res_92_; 
v_res_92_ = lp_semantics_PS_instReprCondition_repr(v_x_90_, v_prec_91_);
lean_dec(v_prec_91_);
return v_res_92_;
}
}
LEAN_EXPORT lean_object* lp_semantics_PS_Effect_ctorIdx___impl(lean_object* v_x_95_){
_start:
{
lean_object* v___x_96_; 
v___x_96_ = lean_obj_tag_nat(v_x_95_);
return v___x_96_;
}
}
LEAN_EXPORT lean_object* lp_semantics_PS_Effect_ctorIdx___impl___boxed(lean_object* v_x_97_){
_start:
{
lean_object* v_res_98_; 
v_res_98_ = lp_semantics_PS_Effect_ctorIdx___impl(v_x_97_);
lean_dec(v_x_97_);
return v_res_98_;
}
}
LEAN_EXPORT lean_object* lp_semantics_PS_Effect_ctorElim___redArg(lean_object* v_t_99_, lean_object* v_k_100_){
_start:
{
if (lean_obj_tag(v_t_99_) == 1)
{
lean_object* v_restores_101_; lean_object* v___x_102_; 
v_restores_101_ = lean_ctor_get(v_t_99_, 0);
lean_inc(v_restores_101_);
lean_dec_ref_known(v_t_99_, 1);
v___x_102_ = lean_apply_1(v_k_100_, v_restores_101_);
return v___x_102_;
}
else
{
lean_dec(v_t_99_);
return v_k_100_;
}
}
}
LEAN_EXPORT lean_object* lp_semantics_PS_Effect_ctorElim(lean_object* v_motive_103_, lean_object* v_ctorIdx_104_, lean_object* v_t_105_, lean_object* v_h_106_, lean_object* v_k_107_){
_start:
{
lean_object* v___x_108_; 
v___x_108_ = lp_semantics_PS_Effect_ctorElim___redArg(v_t_105_, v_k_107_);
return v___x_108_;
}
}
LEAN_EXPORT lean_object* lp_semantics_PS_Effect_ctorElim___boxed(lean_object* v_motive_109_, lean_object* v_ctorIdx_110_, lean_object* v_t_111_, lean_object* v_h_112_, lean_object* v_k_113_){
_start:
{
lean_object* v_res_114_; 
v_res_114_ = lp_semantics_PS_Effect_ctorElim(v_motive_109_, v_ctorIdx_110_, v_t_111_, v_h_112_, v_k_113_);
lean_dec(v_ctorIdx_110_);
return v_res_114_;
}
}
LEAN_EXPORT lean_object* lp_semantics_PS_Effect_nothing_elim___redArg(lean_object* v_t_115_, lean_object* v_nothing_116_){
_start:
{
lean_object* v___x_117_; 
v___x_117_ = lp_semantics_PS_Effect_ctorElim___redArg(v_t_115_, v_nothing_116_);
return v___x_117_;
}
}
LEAN_EXPORT lean_object* lp_semantics_PS_Effect_nothing_elim(lean_object* v_motive_118_, lean_object* v_t_119_, lean_object* v_h_120_, lean_object* v_nothing_121_){
_start:
{
lean_object* v___x_122_; 
v___x_122_ = lp_semantics_PS_Effect_ctorElim___redArg(v_t_119_, v_nothing_121_);
return v___x_122_;
}
}
LEAN_EXPORT lean_object* lp_semantics_PS_Effect_change_elim___redArg(lean_object* v_t_123_, lean_object* v_change_124_){
_start:
{
lean_object* v___x_125_; 
v___x_125_ = lp_semantics_PS_Effect_ctorElim___redArg(v_t_123_, v_change_124_);
return v___x_125_;
}
}
LEAN_EXPORT lean_object* lp_semantics_PS_Effect_change_elim(lean_object* v_motive_126_, lean_object* v_t_127_, lean_object* v_h_128_, lean_object* v_change_129_){
_start:
{
lean_object* v___x_130_; 
v___x_130_ = lp_semantics_PS_Effect_ctorElim___redArg(v_t_127_, v_change_129_);
return v___x_130_;
}
}
LEAN_EXPORT lean_object* lp_semantics_PS_Effect_forGood_elim___redArg(lean_object* v_t_131_, lean_object* v_forGood_132_){
_start:
{
lean_object* v___x_133_; 
v___x_133_ = lp_semantics_PS_Effect_ctorElim___redArg(v_t_131_, v_forGood_132_);
return v___x_133_;
}
}
LEAN_EXPORT lean_object* lp_semantics_PS_Effect_forGood_elim(lean_object* v_motive_134_, lean_object* v_t_135_, lean_object* v_h_136_, lean_object* v_forGood_137_){
_start:
{
lean_object* v___x_138_; 
v___x_138_ = lp_semantics_PS_Effect_ctorElim___redArg(v_t_135_, v_forGood_137_);
return v___x_138_;
}
}
LEAN_EXPORT uint8_t lp_semantics_PS_instDecidableEqEffect_decEq(lean_object* v_x_139_, lean_object* v_x_140_){
_start:
{
switch(lean_obj_tag(v_x_139_))
{
case 0:
{
if (lean_obj_tag(v_x_140_) == 0)
{
uint8_t v___x_141_; 
v___x_141_ = 1;
return v___x_141_;
}
else
{
uint8_t v___x_142_; 
lean_dec(v_x_140_);
v___x_142_ = 0;
return v___x_142_;
}
}
case 1:
{
if (lean_obj_tag(v_x_140_) == 1)
{
lean_object* v_restores_143_; lean_object* v_restores_144_; lean_object* v___x_145_; uint8_t v___x_146_; 
v_restores_143_ = lean_ctor_get(v_x_139_, 0);
lean_inc(v_restores_143_);
lean_dec_ref_known(v_x_139_, 1);
v_restores_144_ = lean_ctor_get(v_x_140_, 0);
lean_inc(v_restores_144_);
lean_dec_ref_known(v_x_140_, 1);
v___x_145_ = lean_alloc_closure((void*)(l_instDecidableEqString___boxed), 2, 0);
v___x_146_ = l_instDecidableEqList___redArg(v___x_145_, v_restores_143_, v_restores_144_);
return v___x_146_;
}
else
{
uint8_t v___x_147_; 
lean_dec_ref_known(v_x_139_, 1);
lean_dec(v_x_140_);
v___x_147_ = 0;
return v___x_147_;
}
}
default: 
{
if (lean_obj_tag(v_x_140_) == 2)
{
uint8_t v___x_148_; 
v___x_148_ = 1;
return v___x_148_;
}
else
{
uint8_t v___x_149_; 
lean_dec(v_x_140_);
v___x_149_ = 0;
return v___x_149_;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_semantics_PS_instDecidableEqEffect_decEq___boxed(lean_object* v_x_150_, lean_object* v_x_151_){
_start:
{
uint8_t v_res_152_; lean_object* v_r_153_; 
v_res_152_ = lp_semantics_PS_instDecidableEqEffect_decEq(v_x_150_, v_x_151_);
v_r_153_ = lean_box(v_res_152_);
return v_r_153_;
}
}
LEAN_EXPORT uint8_t lp_semantics_PS_instDecidableEqEffect(lean_object* v_x_154_, lean_object* v_x_155_){
_start:
{
uint8_t v___x_156_; 
v___x_156_ = lp_semantics_PS_instDecidableEqEffect_decEq(v_x_154_, v_x_155_);
return v___x_156_;
}
}
LEAN_EXPORT lean_object* lp_semantics_PS_instDecidableEqEffect___boxed(lean_object* v_x_157_, lean_object* v_x_158_){
_start:
{
uint8_t v_res_159_; lean_object* v_r_160_; 
v_res_159_ = lp_semantics_PS_instDecidableEqEffect(v_x_157_, v_x_158_);
v_r_160_ = lean_box(v_res_159_);
return v_r_160_;
}
}
static lean_object* _init_lp_semantics_PS_instReprEffect_repr___closed__4(void){
_start:
{
lean_object* v___x_167_; lean_object* v___x_168_; 
v___x_167_ = lean_unsigned_to_nat(2u);
v___x_168_ = lean_nat_to_int(v___x_167_);
return v___x_168_;
}
}
static lean_object* _init_lp_semantics_PS_instReprEffect_repr___closed__5(void){
_start:
{
lean_object* v___x_169_; lean_object* v___x_170_; 
v___x_169_ = lean_unsigned_to_nat(1u);
v___x_170_ = lean_nat_to_int(v___x_169_);
return v___x_170_;
}
}
LEAN_EXPORT lean_object* lp_semantics_PS_instReprEffect_repr(lean_object* v_x_177_, lean_object* v_prec_178_){
_start:
{
lean_object* v___y_180_; lean_object* v___y_187_; 
switch(lean_obj_tag(v_x_177_))
{
case 0:
{
lean_object* v___x_193_; uint8_t v___x_194_; 
v___x_193_ = lean_unsigned_to_nat(1024u);
v___x_194_ = lean_nat_dec_le(v___x_193_, v_prec_178_);
if (v___x_194_ == 0)
{
lean_object* v___x_195_; 
v___x_195_ = lean_obj_once(&lp_semantics_PS_instReprEffect_repr___closed__4, &lp_semantics_PS_instReprEffect_repr___closed__4_once, _init_lp_semantics_PS_instReprEffect_repr___closed__4);
v___y_180_ = v___x_195_;
goto v___jp_179_;
}
else
{
lean_object* v___x_196_; 
v___x_196_ = lean_obj_once(&lp_semantics_PS_instReprEffect_repr___closed__5, &lp_semantics_PS_instReprEffect_repr___closed__5_once, _init_lp_semantics_PS_instReprEffect_repr___closed__5);
v___y_180_ = v___x_196_;
goto v___jp_179_;
}
}
case 1:
{
lean_object* v_restores_197_; lean_object* v___y_199_; lean_object* v___x_207_; uint8_t v___x_208_; 
v_restores_197_ = lean_ctor_get(v_x_177_, 0);
lean_inc(v_restores_197_);
lean_dec_ref_known(v_x_177_, 1);
v___x_207_ = lean_unsigned_to_nat(1024u);
v___x_208_ = lean_nat_dec_le(v___x_207_, v_prec_178_);
if (v___x_208_ == 0)
{
lean_object* v___x_209_; 
v___x_209_ = lean_obj_once(&lp_semantics_PS_instReprEffect_repr___closed__4, &lp_semantics_PS_instReprEffect_repr___closed__4_once, _init_lp_semantics_PS_instReprEffect_repr___closed__4);
v___y_199_ = v___x_209_;
goto v___jp_198_;
}
else
{
lean_object* v___x_210_; 
v___x_210_ = lean_obj_once(&lp_semantics_PS_instReprEffect_repr___closed__5, &lp_semantics_PS_instReprEffect_repr___closed__5_once, _init_lp_semantics_PS_instReprEffect_repr___closed__5);
v___y_199_ = v___x_210_;
goto v___jp_198_;
}
v___jp_198_:
{
lean_object* v___x_200_; lean_object* v___x_201_; lean_object* v___x_202_; lean_object* v___x_203_; uint8_t v___x_204_; lean_object* v___x_205_; lean_object* v___x_206_; 
v___x_200_ = ((lean_object*)(lp_semantics_PS_instReprEffect_repr___closed__8));
v___x_201_ = l_List_repr_x27___at___00Lean_Syntax_instReprPreresolved_repr_spec__0___redArg(v_restores_197_);
v___x_202_ = lean_alloc_ctor(5, 2, 0);
lean_ctor_set(v___x_202_, 0, v___x_200_);
lean_ctor_set(v___x_202_, 1, v___x_201_);
lean_inc(v___y_199_);
v___x_203_ = lean_alloc_ctor(4, 2, 0);
lean_ctor_set(v___x_203_, 0, v___y_199_);
lean_ctor_set(v___x_203_, 1, v___x_202_);
v___x_204_ = 0;
v___x_205_ = lean_alloc_ctor(6, 1, 1);
lean_ctor_set(v___x_205_, 0, v___x_203_);
lean_ctor_set_uint8(v___x_205_, sizeof(void*)*1, v___x_204_);
v___x_206_ = l_Repr_addAppParen(v___x_205_, v_prec_178_);
return v___x_206_;
}
}
default: 
{
lean_object* v___x_211_; uint8_t v___x_212_; 
v___x_211_ = lean_unsigned_to_nat(1024u);
v___x_212_ = lean_nat_dec_le(v___x_211_, v_prec_178_);
if (v___x_212_ == 0)
{
lean_object* v___x_213_; 
v___x_213_ = lean_obj_once(&lp_semantics_PS_instReprEffect_repr___closed__4, &lp_semantics_PS_instReprEffect_repr___closed__4_once, _init_lp_semantics_PS_instReprEffect_repr___closed__4);
v___y_187_ = v___x_213_;
goto v___jp_186_;
}
else
{
lean_object* v___x_214_; 
v___x_214_ = lean_obj_once(&lp_semantics_PS_instReprEffect_repr___closed__5, &lp_semantics_PS_instReprEffect_repr___closed__5_once, _init_lp_semantics_PS_instReprEffect_repr___closed__5);
v___y_187_ = v___x_214_;
goto v___jp_186_;
}
}
}
v___jp_179_:
{
lean_object* v___x_181_; lean_object* v___x_182_; uint8_t v___x_183_; lean_object* v___x_184_; lean_object* v___x_185_; 
v___x_181_ = ((lean_object*)(lp_semantics_PS_instReprEffect_repr___closed__1));
lean_inc(v___y_180_);
v___x_182_ = lean_alloc_ctor(4, 2, 0);
lean_ctor_set(v___x_182_, 0, v___y_180_);
lean_ctor_set(v___x_182_, 1, v___x_181_);
v___x_183_ = 0;
v___x_184_ = lean_alloc_ctor(6, 1, 1);
lean_ctor_set(v___x_184_, 0, v___x_182_);
lean_ctor_set_uint8(v___x_184_, sizeof(void*)*1, v___x_183_);
v___x_185_ = l_Repr_addAppParen(v___x_184_, v_prec_178_);
return v___x_185_;
}
v___jp_186_:
{
lean_object* v___x_188_; lean_object* v___x_189_; uint8_t v___x_190_; lean_object* v___x_191_; lean_object* v___x_192_; 
v___x_188_ = ((lean_object*)(lp_semantics_PS_instReprEffect_repr___closed__3));
lean_inc(v___y_187_);
v___x_189_ = lean_alloc_ctor(4, 2, 0);
lean_ctor_set(v___x_189_, 0, v___y_187_);
lean_ctor_set(v___x_189_, 1, v___x_188_);
v___x_190_ = 0;
v___x_191_ = lean_alloc_ctor(6, 1, 1);
lean_ctor_set(v___x_191_, 0, v___x_189_);
lean_ctor_set_uint8(v___x_191_, sizeof(void*)*1, v___x_190_);
v___x_192_ = l_Repr_addAppParen(v___x_191_, v_prec_178_);
return v___x_192_;
}
}
}
LEAN_EXPORT lean_object* lp_semantics_PS_instReprEffect_repr___boxed(lean_object* v_x_215_, lean_object* v_prec_216_){
_start:
{
lean_object* v_res_217_; 
v_res_217_ = lp_semantics_PS_instReprEffect_repr(v_x_215_, v_prec_216_);
lean_dec(v_prec_216_);
return v_res_217_;
}
}
LEAN_EXPORT lean_object* lp_semantics_Option_repr___at___00PS_instReprStep_repr_spec__0(lean_object* v_x_226_, lean_object* v_x_227_){
_start:
{
if (lean_obj_tag(v_x_226_) == 0)
{
lean_object* v___x_228_; 
v___x_228_ = ((lean_object*)(lp_semantics_Option_repr___at___00PS_instReprStep_repr_spec__0___closed__1));
return v___x_228_;
}
else
{
lean_object* v_val_229_; lean_object* v___x_230_; lean_object* v___x_231_; lean_object* v___x_232_; lean_object* v___x_233_; 
v_val_229_ = lean_ctor_get(v_x_226_, 0);
lean_inc(v_val_229_);
lean_dec_ref_known(v_x_226_, 1);
v___x_230_ = ((lean_object*)(lp_semantics_Option_repr___at___00PS_instReprStep_repr_spec__0___closed__3));
v___x_231_ = lp_semantics_PS_instReprCondition_repr___redArg(v_val_229_);
v___x_232_ = lean_alloc_ctor(5, 2, 0);
lean_ctor_set(v___x_232_, 0, v___x_230_);
lean_ctor_set(v___x_232_, 1, v___x_231_);
v___x_233_ = l_Repr_addAppParen(v___x_232_, v_x_227_);
return v___x_233_;
}
}
}
LEAN_EXPORT lean_object* lp_semantics_Option_repr___at___00PS_instReprStep_repr_spec__0___boxed(lean_object* v_x_234_, lean_object* v_x_235_){
_start:
{
lean_object* v_res_236_; 
v_res_236_ = lp_semantics_Option_repr___at___00PS_instReprStep_repr_spec__0(v_x_234_, v_x_235_);
lean_dec(v_x_235_);
return v_res_236_;
}
}
static lean_object* _init_lp_semantics_PS_instReprStep_repr___redArg___closed__8(void){
_start:
{
lean_object* v___x_252_; lean_object* v___x_253_; 
v___x_252_ = lean_unsigned_to_nat(9u);
v___x_253_ = lean_nat_to_int(v___x_252_);
return v___x_253_;
}
}
static lean_object* _init_lp_semantics_PS_instReprStep_repr___redArg___closed__11(void){
_start:
{
lean_object* v___x_257_; lean_object* v___x_258_; 
v___x_257_ = lean_unsigned_to_nat(12u);
v___x_258_ = lean_nat_to_int(v___x_257_);
return v___x_258_;
}
}
static lean_object* _init_lp_semantics_PS_instReprStep_repr___redArg___closed__14(void){
_start:
{
lean_object* v___x_262_; lean_object* v___x_263_; 
v___x_262_ = lean_unsigned_to_nat(10u);
v___x_263_ = lean_nat_to_int(v___x_262_);
return v___x_263_;
}
}
static lean_object* _init_lp_semantics_PS_instReprStep_repr___redArg___closed__17(void){
_start:
{
lean_object* v___x_267_; lean_object* v___x_268_; 
v___x_267_ = lean_unsigned_to_nat(13u);
v___x_268_ = lean_nat_to_int(v___x_267_);
return v___x_268_;
}
}
LEAN_EXPORT lean_object* lp_semantics_PS_instReprStep_repr___redArg(lean_object* v_x_269_){
_start:
{
lean_object* v_name_270_; lean_object* v_uses_271_; lean_object* v_gives_272_; lean_object* v_replaces_273_; lean_object* v_effect_274_; lean_object* v_condition_275_; lean_object* v___x_276_; lean_object* v___x_277_; lean_object* v___x_278_; lean_object* v___x_279_; lean_object* v___x_280_; lean_object* v___x_281_; uint8_t v___x_282_; lean_object* v___x_283_; lean_object* v___x_284_; lean_object* v___x_285_; lean_object* v___x_286_; lean_object* v___x_287_; lean_object* v___x_288_; lean_object* v___x_289_; lean_object* v___x_290_; lean_object* v___x_291_; lean_object* v___x_292_; lean_object* v___x_293_; lean_object* v___x_294_; lean_object* v___x_295_; lean_object* v___x_296_; lean_object* v___x_297_; lean_object* v___x_298_; lean_object* v___x_299_; lean_object* v___x_300_; lean_object* v___x_301_; lean_object* v___x_302_; lean_object* v___x_303_; lean_object* v___x_304_; lean_object* v___x_305_; lean_object* v___x_306_; lean_object* v___x_307_; lean_object* v___x_308_; lean_object* v___x_309_; lean_object* v___x_310_; lean_object* v___x_311_; lean_object* v___x_312_; lean_object* v___x_313_; lean_object* v___x_314_; lean_object* v___x_315_; lean_object* v___x_316_; lean_object* v___x_317_; lean_object* v___x_318_; lean_object* v___x_319_; lean_object* v___x_320_; lean_object* v___x_321_; lean_object* v___x_322_; lean_object* v___x_323_; lean_object* v___x_324_; lean_object* v___x_325_; lean_object* v___x_326_; lean_object* v___x_327_; lean_object* v___x_328_; lean_object* v___x_329_; lean_object* v___x_330_; lean_object* v___x_331_; lean_object* v___x_332_; lean_object* v___x_333_; lean_object* v___x_334_; lean_object* v___x_335_; lean_object* v___x_336_; lean_object* v___x_337_; lean_object* v___x_338_; lean_object* v___x_339_; lean_object* v___x_340_; lean_object* v___x_341_; lean_object* v___x_342_; lean_object* v___x_343_; 
v_name_270_ = lean_ctor_get(v_x_269_, 0);
lean_inc_ref(v_name_270_);
v_uses_271_ = lean_ctor_get(v_x_269_, 1);
lean_inc(v_uses_271_);
v_gives_272_ = lean_ctor_get(v_x_269_, 2);
lean_inc(v_gives_272_);
v_replaces_273_ = lean_ctor_get(v_x_269_, 3);
lean_inc(v_replaces_273_);
v_effect_274_ = lean_ctor_get(v_x_269_, 4);
lean_inc(v_effect_274_);
v_condition_275_ = lean_ctor_get(v_x_269_, 5);
lean_inc(v_condition_275_);
lean_dec_ref(v_x_269_);
v___x_276_ = ((lean_object*)(lp_semantics_PS_instReprCondition_repr___redArg___closed__5));
v___x_277_ = ((lean_object*)(lp_semantics_PS_instReprStep_repr___redArg___closed__3));
v___x_278_ = lean_obj_once(&lp_semantics_PS_instReprCondition_repr___redArg___closed__7, &lp_semantics_PS_instReprCondition_repr___redArg___closed__7_once, _init_lp_semantics_PS_instReprCondition_repr___redArg___closed__7);
v___x_279_ = l_String_quote(v_name_270_);
v___x_280_ = lean_alloc_ctor(3, 1, 0);
lean_ctor_set(v___x_280_, 0, v___x_279_);
v___x_281_ = lean_alloc_ctor(4, 2, 0);
lean_ctor_set(v___x_281_, 0, v___x_278_);
lean_ctor_set(v___x_281_, 1, v___x_280_);
v___x_282_ = 0;
v___x_283_ = lean_alloc_ctor(6, 1, 1);
lean_ctor_set(v___x_283_, 0, v___x_281_);
lean_ctor_set_uint8(v___x_283_, sizeof(void*)*1, v___x_282_);
v___x_284_ = lean_alloc_ctor(5, 2, 0);
lean_ctor_set(v___x_284_, 0, v___x_277_);
lean_ctor_set(v___x_284_, 1, v___x_283_);
v___x_285_ = ((lean_object*)(lp_semantics_PS_instReprCondition_repr___redArg___closed__9));
v___x_286_ = lean_alloc_ctor(5, 2, 0);
lean_ctor_set(v___x_286_, 0, v___x_284_);
lean_ctor_set(v___x_286_, 1, v___x_285_);
v___x_287_ = lean_box(1);
v___x_288_ = lean_alloc_ctor(5, 2, 0);
lean_ctor_set(v___x_288_, 0, v___x_286_);
lean_ctor_set(v___x_288_, 1, v___x_287_);
v___x_289_ = ((lean_object*)(lp_semantics_PS_instReprStep_repr___redArg___closed__5));
v___x_290_ = lean_alloc_ctor(5, 2, 0);
lean_ctor_set(v___x_290_, 0, v___x_288_);
lean_ctor_set(v___x_290_, 1, v___x_289_);
v___x_291_ = lean_alloc_ctor(5, 2, 0);
lean_ctor_set(v___x_291_, 0, v___x_290_);
lean_ctor_set(v___x_291_, 1, v___x_276_);
v___x_292_ = lean_unsigned_to_nat(0u);
v___x_293_ = l_List_repr_x27___at___00Lean_Syntax_instReprPreresolved_repr_spec__0___redArg(v_uses_271_);
v___x_294_ = lean_alloc_ctor(4, 2, 0);
lean_ctor_set(v___x_294_, 0, v___x_278_);
lean_ctor_set(v___x_294_, 1, v___x_293_);
v___x_295_ = lean_alloc_ctor(6, 1, 1);
lean_ctor_set(v___x_295_, 0, v___x_294_);
lean_ctor_set_uint8(v___x_295_, sizeof(void*)*1, v___x_282_);
v___x_296_ = lean_alloc_ctor(5, 2, 0);
lean_ctor_set(v___x_296_, 0, v___x_291_);
lean_ctor_set(v___x_296_, 1, v___x_295_);
v___x_297_ = lean_alloc_ctor(5, 2, 0);
lean_ctor_set(v___x_297_, 0, v___x_296_);
lean_ctor_set(v___x_297_, 1, v___x_285_);
v___x_298_ = lean_alloc_ctor(5, 2, 0);
lean_ctor_set(v___x_298_, 0, v___x_297_);
lean_ctor_set(v___x_298_, 1, v___x_287_);
v___x_299_ = ((lean_object*)(lp_semantics_PS_instReprStep_repr___redArg___closed__7));
v___x_300_ = lean_alloc_ctor(5, 2, 0);
lean_ctor_set(v___x_300_, 0, v___x_298_);
lean_ctor_set(v___x_300_, 1, v___x_299_);
v___x_301_ = lean_alloc_ctor(5, 2, 0);
lean_ctor_set(v___x_301_, 0, v___x_300_);
lean_ctor_set(v___x_301_, 1, v___x_276_);
v___x_302_ = lean_obj_once(&lp_semantics_PS_instReprStep_repr___redArg___closed__8, &lp_semantics_PS_instReprStep_repr___redArg___closed__8_once, _init_lp_semantics_PS_instReprStep_repr___redArg___closed__8);
v___x_303_ = l_List_repr_x27___at___00Lean_Syntax_instReprPreresolved_repr_spec__0___redArg(v_gives_272_);
v___x_304_ = lean_alloc_ctor(4, 2, 0);
lean_ctor_set(v___x_304_, 0, v___x_302_);
lean_ctor_set(v___x_304_, 1, v___x_303_);
v___x_305_ = lean_alloc_ctor(6, 1, 1);
lean_ctor_set(v___x_305_, 0, v___x_304_);
lean_ctor_set_uint8(v___x_305_, sizeof(void*)*1, v___x_282_);
v___x_306_ = lean_alloc_ctor(5, 2, 0);
lean_ctor_set(v___x_306_, 0, v___x_301_);
lean_ctor_set(v___x_306_, 1, v___x_305_);
v___x_307_ = lean_alloc_ctor(5, 2, 0);
lean_ctor_set(v___x_307_, 0, v___x_306_);
lean_ctor_set(v___x_307_, 1, v___x_285_);
v___x_308_ = lean_alloc_ctor(5, 2, 0);
lean_ctor_set(v___x_308_, 0, v___x_307_);
lean_ctor_set(v___x_308_, 1, v___x_287_);
v___x_309_ = ((lean_object*)(lp_semantics_PS_instReprStep_repr___redArg___closed__10));
v___x_310_ = lean_alloc_ctor(5, 2, 0);
lean_ctor_set(v___x_310_, 0, v___x_308_);
lean_ctor_set(v___x_310_, 1, v___x_309_);
v___x_311_ = lean_alloc_ctor(5, 2, 0);
lean_ctor_set(v___x_311_, 0, v___x_310_);
lean_ctor_set(v___x_311_, 1, v___x_276_);
v___x_312_ = lean_obj_once(&lp_semantics_PS_instReprStep_repr___redArg___closed__11, &lp_semantics_PS_instReprStep_repr___redArg___closed__11_once, _init_lp_semantics_PS_instReprStep_repr___redArg___closed__11);
v___x_313_ = l_List_repr_x27___at___00Lean_Syntax_instReprPreresolved_repr_spec__0___redArg(v_replaces_273_);
v___x_314_ = lean_alloc_ctor(4, 2, 0);
lean_ctor_set(v___x_314_, 0, v___x_312_);
lean_ctor_set(v___x_314_, 1, v___x_313_);
v___x_315_ = lean_alloc_ctor(6, 1, 1);
lean_ctor_set(v___x_315_, 0, v___x_314_);
lean_ctor_set_uint8(v___x_315_, sizeof(void*)*1, v___x_282_);
v___x_316_ = lean_alloc_ctor(5, 2, 0);
lean_ctor_set(v___x_316_, 0, v___x_311_);
lean_ctor_set(v___x_316_, 1, v___x_315_);
v___x_317_ = lean_alloc_ctor(5, 2, 0);
lean_ctor_set(v___x_317_, 0, v___x_316_);
lean_ctor_set(v___x_317_, 1, v___x_285_);
v___x_318_ = lean_alloc_ctor(5, 2, 0);
lean_ctor_set(v___x_318_, 0, v___x_317_);
lean_ctor_set(v___x_318_, 1, v___x_287_);
v___x_319_ = ((lean_object*)(lp_semantics_PS_instReprStep_repr___redArg___closed__13));
v___x_320_ = lean_alloc_ctor(5, 2, 0);
lean_ctor_set(v___x_320_, 0, v___x_318_);
lean_ctor_set(v___x_320_, 1, v___x_319_);
v___x_321_ = lean_alloc_ctor(5, 2, 0);
lean_ctor_set(v___x_321_, 0, v___x_320_);
lean_ctor_set(v___x_321_, 1, v___x_276_);
v___x_322_ = lean_obj_once(&lp_semantics_PS_instReprStep_repr___redArg___closed__14, &lp_semantics_PS_instReprStep_repr___redArg___closed__14_once, _init_lp_semantics_PS_instReprStep_repr___redArg___closed__14);
v___x_323_ = lp_semantics_PS_instReprEffect_repr(v_effect_274_, v___x_292_);
v___x_324_ = lean_alloc_ctor(4, 2, 0);
lean_ctor_set(v___x_324_, 0, v___x_322_);
lean_ctor_set(v___x_324_, 1, v___x_323_);
v___x_325_ = lean_alloc_ctor(6, 1, 1);
lean_ctor_set(v___x_325_, 0, v___x_324_);
lean_ctor_set_uint8(v___x_325_, sizeof(void*)*1, v___x_282_);
v___x_326_ = lean_alloc_ctor(5, 2, 0);
lean_ctor_set(v___x_326_, 0, v___x_321_);
lean_ctor_set(v___x_326_, 1, v___x_325_);
v___x_327_ = lean_alloc_ctor(5, 2, 0);
lean_ctor_set(v___x_327_, 0, v___x_326_);
lean_ctor_set(v___x_327_, 1, v___x_285_);
v___x_328_ = lean_alloc_ctor(5, 2, 0);
lean_ctor_set(v___x_328_, 0, v___x_327_);
lean_ctor_set(v___x_328_, 1, v___x_287_);
v___x_329_ = ((lean_object*)(lp_semantics_PS_instReprStep_repr___redArg___closed__16));
v___x_330_ = lean_alloc_ctor(5, 2, 0);
lean_ctor_set(v___x_330_, 0, v___x_328_);
lean_ctor_set(v___x_330_, 1, v___x_329_);
v___x_331_ = lean_alloc_ctor(5, 2, 0);
lean_ctor_set(v___x_331_, 0, v___x_330_);
lean_ctor_set(v___x_331_, 1, v___x_276_);
v___x_332_ = lean_obj_once(&lp_semantics_PS_instReprStep_repr___redArg___closed__17, &lp_semantics_PS_instReprStep_repr___redArg___closed__17_once, _init_lp_semantics_PS_instReprStep_repr___redArg___closed__17);
v___x_333_ = lp_semantics_Option_repr___at___00PS_instReprStep_repr_spec__0(v_condition_275_, v___x_292_);
v___x_334_ = lean_alloc_ctor(4, 2, 0);
lean_ctor_set(v___x_334_, 0, v___x_332_);
lean_ctor_set(v___x_334_, 1, v___x_333_);
v___x_335_ = lean_alloc_ctor(6, 1, 1);
lean_ctor_set(v___x_335_, 0, v___x_334_);
lean_ctor_set_uint8(v___x_335_, sizeof(void*)*1, v___x_282_);
v___x_336_ = lean_alloc_ctor(5, 2, 0);
lean_ctor_set(v___x_336_, 0, v___x_331_);
lean_ctor_set(v___x_336_, 1, v___x_335_);
v___x_337_ = lean_obj_once(&lp_semantics_PS_instReprCondition_repr___redArg___closed__14, &lp_semantics_PS_instReprCondition_repr___redArg___closed__14_once, _init_lp_semantics_PS_instReprCondition_repr___redArg___closed__14);
v___x_338_ = ((lean_object*)(lp_semantics_PS_instReprCondition_repr___redArg___closed__15));
v___x_339_ = lean_alloc_ctor(5, 2, 0);
lean_ctor_set(v___x_339_, 0, v___x_338_);
lean_ctor_set(v___x_339_, 1, v___x_336_);
v___x_340_ = ((lean_object*)(lp_semantics_PS_instReprCondition_repr___redArg___closed__16));
v___x_341_ = lean_alloc_ctor(5, 2, 0);
lean_ctor_set(v___x_341_, 0, v___x_339_);
lean_ctor_set(v___x_341_, 1, v___x_340_);
v___x_342_ = lean_alloc_ctor(4, 2, 0);
lean_ctor_set(v___x_342_, 0, v___x_337_);
lean_ctor_set(v___x_342_, 1, v___x_341_);
v___x_343_ = lean_alloc_ctor(6, 1, 1);
lean_ctor_set(v___x_343_, 0, v___x_342_);
lean_ctor_set_uint8(v___x_343_, sizeof(void*)*1, v___x_282_);
return v___x_343_;
}
}
LEAN_EXPORT lean_object* lp_semantics_PS_instReprStep_repr(lean_object* v_x_344_, lean_object* v_prec_345_){
_start:
{
lean_object* v___x_346_; 
v___x_346_ = lp_semantics_PS_instReprStep_repr___redArg(v_x_344_);
return v___x_346_;
}
}
LEAN_EXPORT lean_object* lp_semantics_PS_instReprStep_repr___boxed(lean_object* v_x_347_, lean_object* v_prec_348_){
_start:
{
lean_object* v_res_349_; 
v_res_349_ = lp_semantics_PS_instReprStep_repr(v_x_347_, v_prec_348_);
lean_dec(v_prec_348_);
return v_res_349_;
}
}
LEAN_EXPORT uint8_t lp_semantics_List_elem___at___00PS_meet_spec__0(lean_object* v_a_352_, lean_object* v_x_353_){
_start:
{
if (lean_obj_tag(v_x_353_) == 0)
{
uint8_t v___x_354_; 
v___x_354_ = 0;
return v___x_354_;
}
else
{
lean_object* v_head_355_; lean_object* v_tail_356_; uint8_t v___x_357_; 
v_head_355_ = lean_ctor_get(v_x_353_, 0);
v_tail_356_ = lean_ctor_get(v_x_353_, 1);
v___x_357_ = lean_string_dec_eq(v_a_352_, v_head_355_);
if (v___x_357_ == 0)
{
v_x_353_ = v_tail_356_;
goto _start;
}
else
{
return v___x_357_;
}
}
}
}
LEAN_EXPORT lean_object* lp_semantics_List_elem___at___00PS_meet_spec__0___boxed(lean_object* v_a_359_, lean_object* v_x_360_){
_start:
{
uint8_t v_res_361_; lean_object* v_r_362_; 
v_res_361_ = lp_semantics_List_elem___at___00PS_meet_spec__0(v_a_359_, v_x_360_);
lean_dec(v_x_360_);
lean_dec_ref(v_a_359_);
v_r_362_ = lean_box(v_res_361_);
return v_r_362_;
}
}
LEAN_EXPORT uint8_t lp_semantics_List_any___at___00PS_meet_spec__1(lean_object* v_other_363_, lean_object* v_x_364_){
_start:
{
if (lean_obj_tag(v_x_364_) == 0)
{
uint8_t v___x_365_; 
v___x_365_ = 0;
return v___x_365_;
}
else
{
lean_object* v_head_366_; lean_object* v_tail_367_; uint8_t v___x_368_; 
v_head_366_ = lean_ctor_get(v_x_364_, 0);
v_tail_367_ = lean_ctor_get(v_x_364_, 1);
v___x_368_ = lp_semantics_List_elem___at___00PS_meet_spec__0(v_head_366_, v_other_363_);
if (v___x_368_ == 0)
{
v_x_364_ = v_tail_367_;
goto _start;
}
else
{
return v___x_368_;
}
}
}
}
LEAN_EXPORT lean_object* lp_semantics_List_any___at___00PS_meet_spec__1___boxed(lean_object* v_other_370_, lean_object* v_x_371_){
_start:
{
uint8_t v_res_372_; lean_object* v_r_373_; 
v_res_372_ = lp_semantics_List_any___at___00PS_meet_spec__1(v_other_370_, v_x_371_);
lean_dec(v_x_371_);
lean_dec(v_other_370_);
v_r_373_ = lean_box(v_res_372_);
return v_r_373_;
}
}
LEAN_EXPORT uint8_t lp_semantics_PS_meet(lean_object* v_one_374_, lean_object* v_other_375_){
_start:
{
uint8_t v___x_376_; 
v___x_376_ = lp_semantics_List_any___at___00PS_meet_spec__1(v_other_375_, v_one_374_);
return v___x_376_;
}
}
LEAN_EXPORT lean_object* lp_semantics_PS_meet___boxed(lean_object* v_one_377_, lean_object* v_other_378_){
_start:
{
uint8_t v_res_379_; lean_object* v_r_380_; 
v_res_379_ = lp_semantics_PS_meet(v_one_377_, v_other_378_);
lean_dec(v_other_378_);
lean_dec(v_one_377_);
v_r_380_ = lean_box(v_res_379_);
return v_r_380_;
}
}
LEAN_EXPORT uint8_t lp_semantics_PS_Step_changes(lean_object* v_s_381_){
_start:
{
lean_object* v_effect_382_; lean_object* v___x_383_; uint8_t v___x_384_; 
v_effect_382_ = lean_ctor_get(v_s_381_, 4);
lean_inc(v_effect_382_);
lean_dec_ref(v_s_381_);
v___x_383_ = lean_box(0);
v___x_384_ = lp_semantics_PS_instDecidableEqEffect_decEq(v_effect_382_, v___x_383_);
if (v___x_384_ == 0)
{
uint8_t v___x_385_; 
v___x_385_ = 1;
return v___x_385_;
}
else
{
uint8_t v___x_386_; 
v___x_386_ = 0;
return v___x_386_;
}
}
}
LEAN_EXPORT lean_object* lp_semantics_PS_Step_changes___boxed(lean_object* v_s_387_){
_start:
{
uint8_t v_res_388_; lean_object* v_r_389_; 
v_res_388_ = lp_semantics_PS_Step_changes(v_s_387_);
v_r_389_ = lean_box(v_res_388_);
return v_r_389_;
}
}
LEAN_EXPORT uint8_t lp_semantics_PS_Step_isForGood(lean_object* v_s_390_){
_start:
{
lean_object* v_effect_391_; lean_object* v___x_392_; uint8_t v___x_393_; 
v_effect_391_ = lean_ctor_get(v_s_390_, 4);
lean_inc(v_effect_391_);
lean_dec_ref(v_s_390_);
v___x_392_ = lean_box(2);
v___x_393_ = lp_semantics_PS_instDecidableEqEffect_decEq(v_effect_391_, v___x_392_);
return v___x_393_;
}
}
LEAN_EXPORT lean_object* lp_semantics_PS_Step_isForGood___boxed(lean_object* v_s_394_){
_start:
{
uint8_t v_res_395_; lean_object* v_r_396_; 
v_res_395_ = lp_semantics_PS_Step_isForGood(v_s_394_);
v_r_396_ = lean_box(v_res_395_);
return v_r_396_;
}
}
LEAN_EXPORT lean_object* lp_semantics_PS_Step_restores(lean_object* v_s_397_){
_start:
{
lean_object* v_effect_398_; 
v_effect_398_ = lean_ctor_get(v_s_397_, 4);
if (lean_obj_tag(v_effect_398_) == 1)
{
lean_object* v_restores_399_; 
v_restores_399_ = lean_ctor_get(v_effect_398_, 0);
lean_inc(v_restores_399_);
return v_restores_399_;
}
else
{
lean_object* v___x_400_; 
v___x_400_ = lean_box(0);
return v___x_400_;
}
}
}
LEAN_EXPORT lean_object* lp_semantics_PS_Step_restores___boxed(lean_object* v_s_401_){
_start:
{
lean_object* v_res_402_; 
v_res_402_ = lp_semantics_PS_Step_restores(v_s_401_);
lean_dec_ref(v_s_401_);
return v_res_402_;
}
}
LEAN_EXPORT uint8_t lp_semantics_PS_Step_runsIn(lean_object* v_w_403_, lean_object* v_s_404_){
_start:
{
lean_object* v_condition_405_; 
v_condition_405_ = lean_ctor_get(v_s_404_, 5);
lean_inc(v_condition_405_);
lean_dec_ref(v_s_404_);
if (lean_obj_tag(v_condition_405_) == 0)
{
uint8_t v___x_406_; 
lean_dec_ref(v_w_403_);
v___x_406_ = 1;
return v___x_406_;
}
else
{
lean_object* v_val_407_; lean_object* v_fact_408_; lean_object* v_case_409_; lean_object* v___x_410_; uint8_t v___x_411_; 
v_val_407_ = lean_ctor_get(v_condition_405_, 0);
lean_inc(v_val_407_);
lean_dec_ref_known(v_condition_405_, 1);
v_fact_408_ = lean_ctor_get(v_val_407_, 0);
lean_inc_ref(v_fact_408_);
v_case_409_ = lean_ctor_get(v_val_407_, 1);
lean_inc_ref(v_case_409_);
lean_dec(v_val_407_);
v___x_410_ = lean_apply_1(v_w_403_, v_fact_408_);
v___x_411_ = lean_string_dec_eq(v___x_410_, v_case_409_);
lean_dec_ref(v_case_409_);
lean_dec_ref(v___x_410_);
return v___x_411_;
}
}
}
LEAN_EXPORT lean_object* lp_semantics_PS_Step_runsIn___boxed(lean_object* v_w_412_, lean_object* v_s_413_){
_start:
{
uint8_t v_res_414_; lean_object* v_r_415_; 
v_res_414_ = lp_semantics_PS_Step_runsIn(v_w_412_, v_s_413_);
v_r_415_ = lean_box(v_res_414_);
return v_r_415_;
}
}
LEAN_EXPORT uint8_t lp_semantics_PS_Step_excludes(lean_object* v_s_416_, lean_object* v_t_417_){
_start:
{
lean_object* v_condition_418_; 
v_condition_418_ = lean_ctor_get(v_s_416_, 5);
if (lean_obj_tag(v_condition_418_) == 1)
{
lean_object* v_condition_419_; 
v_condition_419_ = lean_ctor_get(v_t_417_, 5);
if (lean_obj_tag(v_condition_419_) == 1)
{
lean_object* v_val_420_; lean_object* v_val_421_; lean_object* v_fact_422_; lean_object* v_case_423_; lean_object* v_fact_424_; lean_object* v_case_425_; uint8_t v___x_426_; 
v_val_420_ = lean_ctor_get(v_condition_418_, 0);
v_val_421_ = lean_ctor_get(v_condition_419_, 0);
v_fact_422_ = lean_ctor_get(v_val_420_, 0);
v_case_423_ = lean_ctor_get(v_val_420_, 1);
v_fact_424_ = lean_ctor_get(v_val_421_, 0);
v_case_425_ = lean_ctor_get(v_val_421_, 1);
v___x_426_ = lean_string_dec_eq(v_fact_422_, v_fact_424_);
if (v___x_426_ == 0)
{
return v___x_426_;
}
else
{
uint8_t v___x_427_; 
v___x_427_ = lean_string_dec_eq(v_case_423_, v_case_425_);
if (v___x_427_ == 0)
{
return v___x_426_;
}
else
{
uint8_t v___x_428_; 
v___x_428_ = 0;
return v___x_428_;
}
}
}
else
{
uint8_t v___x_429_; 
v___x_429_ = 0;
return v___x_429_;
}
}
else
{
uint8_t v___x_430_; 
v___x_430_ = 0;
return v___x_430_;
}
}
}
LEAN_EXPORT lean_object* lp_semantics_PS_Step_excludes___boxed(lean_object* v_s_431_, lean_object* v_t_432_){
_start:
{
uint8_t v_res_433_; lean_object* v_r_434_; 
v_res_433_ = lp_semantics_PS_Step_excludes(v_s_431_, v_t_432_);
lean_dec_ref(v_t_432_);
lean_dec_ref(v_s_431_);
v_r_434_ = lean_box(v_res_433_);
return v_r_434_;
}
}
LEAN_EXPORT uint8_t lp_semantics_instBEqOption_beq___at___00PS_Step_runsWith_spec__0(lean_object* v_x_435_, lean_object* v_x_436_){
_start:
{
if (lean_obj_tag(v_x_435_) == 0)
{
if (lean_obj_tag(v_x_436_) == 0)
{
uint8_t v___x_437_; 
v___x_437_ = 1;
return v___x_437_;
}
else
{
uint8_t v___x_438_; 
v___x_438_ = 0;
return v___x_438_;
}
}
else
{
if (lean_obj_tag(v_x_436_) == 0)
{
uint8_t v___x_439_; 
v___x_439_ = 0;
return v___x_439_;
}
else
{
lean_object* v_val_440_; lean_object* v_val_441_; uint8_t v___x_442_; 
v_val_440_ = lean_ctor_get(v_x_435_, 0);
v_val_441_ = lean_ctor_get(v_x_436_, 0);
v___x_442_ = lp_semantics_PS_instDecidableEqCondition_decEq(v_val_440_, v_val_441_);
return v___x_442_;
}
}
}
}
LEAN_EXPORT lean_object* lp_semantics_instBEqOption_beq___at___00PS_Step_runsWith_spec__0___boxed(lean_object* v_x_443_, lean_object* v_x_444_){
_start:
{
uint8_t v_res_445_; lean_object* v_r_446_; 
v_res_445_ = lp_semantics_instBEqOption_beq___at___00PS_Step_runsWith_spec__0(v_x_443_, v_x_444_);
lean_dec(v_x_444_);
lean_dec(v_x_443_);
v_r_446_ = lean_box(v_res_445_);
return v_r_446_;
}
}
LEAN_EXPORT uint8_t lp_semantics_PS_Step_runsWith(lean_object* v_s_447_, lean_object* v_t_448_){
_start:
{
lean_object* v_condition_449_; lean_object* v___x_450_; uint8_t v___x_451_; 
v_condition_449_ = lean_ctor_get(v_s_447_, 5);
v___x_450_ = lean_box(0);
v___x_451_ = lp_semantics_instBEqOption_beq___at___00PS_Step_runsWith_spec__0(v_condition_449_, v___x_450_);
if (v___x_451_ == 0)
{
lean_object* v_condition_452_; uint8_t v___x_453_; 
v_condition_452_ = lean_ctor_get(v_t_448_, 5);
v___x_453_ = lp_semantics_instBEqOption_beq___at___00PS_Step_runsWith_spec__0(v_condition_449_, v_condition_452_);
return v___x_453_;
}
else
{
return v___x_451_;
}
}
}
LEAN_EXPORT lean_object* lp_semantics_PS_Step_runsWith___boxed(lean_object* v_s_454_, lean_object* v_t_455_){
_start:
{
uint8_t v_res_456_; lean_object* v_r_457_; 
v_res_456_ = lp_semantics_PS_Step_runsWith(v_s_454_, v_t_455_);
lean_dec_ref(v_t_455_);
lean_dec_ref(v_s_454_);
v_r_457_ = lean_box(v_res_456_);
return v_r_457_;
}
}
LEAN_EXPORT uint8_t lp_semantics_PS_at_x3f(lean_object* v_p_458_, lean_object* v_i_459_, lean_object* v_f_460_){
_start:
{
lean_object* v___x_461_; 
v___x_461_ = l_List_get_x3fInternal___redArg(v_p_458_, v_i_459_);
if (lean_obj_tag(v___x_461_) == 0)
{
uint8_t v___x_462_; 
lean_dec_ref(v_f_460_);
v___x_462_ = 0;
return v___x_462_;
}
else
{
lean_object* v_val_463_; lean_object* v___x_464_; uint8_t v___x_465_; 
v_val_463_ = lean_ctor_get(v___x_461_, 0);
lean_inc(v_val_463_);
lean_dec_ref_known(v___x_461_, 1);
v___x_464_ = lean_apply_1(v_f_460_, v_val_463_);
v___x_465_ = lean_unbox(v___x_464_);
return v___x_465_;
}
}
}
LEAN_EXPORT lean_object* lp_semantics_PS_at_x3f___boxed(lean_object* v_p_466_, lean_object* v_i_467_, lean_object* v_f_468_){
_start:
{
uint8_t v_res_469_; lean_object* v_r_470_; 
v_res_469_ = lp_semantics_PS_at_x3f(v_p_466_, v_i_467_, v_f_468_);
lean_dec(v_p_466_);
v_r_470_ = lean_box(v_res_469_);
return v_r_470_;
}
}
LEAN_EXPORT uint8_t lp_semantics_PS_both_x3f(lean_object* v_p_471_, lean_object* v_i_472_, lean_object* v_j_473_, lean_object* v_f_474_){
_start:
{
lean_object* v___x_475_; 
v___x_475_ = l_List_get_x3fInternal___redArg(v_p_471_, v_i_472_);
if (lean_obj_tag(v___x_475_) == 0)
{
uint8_t v___x_476_; 
lean_dec_ref(v_f_474_);
lean_dec(v_j_473_);
v___x_476_ = 0;
return v___x_476_;
}
else
{
lean_object* v_val_477_; lean_object* v___x_478_; 
v_val_477_ = lean_ctor_get(v___x_475_, 0);
lean_inc(v_val_477_);
lean_dec_ref_known(v___x_475_, 1);
v___x_478_ = l_List_get_x3fInternal___redArg(v_p_471_, v_j_473_);
if (lean_obj_tag(v___x_478_) == 0)
{
uint8_t v___x_479_; 
lean_dec(v_val_477_);
lean_dec_ref(v_f_474_);
v___x_479_ = 0;
return v___x_479_;
}
else
{
lean_object* v_val_480_; lean_object* v___x_481_; uint8_t v___x_482_; 
v_val_480_ = lean_ctor_get(v___x_478_, 0);
lean_inc(v_val_480_);
lean_dec_ref_known(v___x_478_, 1);
v___x_481_ = lean_apply_2(v_f_474_, v_val_477_, v_val_480_);
v___x_482_ = lean_unbox(v___x_481_);
return v___x_482_;
}
}
}
}
LEAN_EXPORT lean_object* lp_semantics_PS_both_x3f___boxed(lean_object* v_p_483_, lean_object* v_i_484_, lean_object* v_j_485_, lean_object* v_f_486_){
_start:
{
uint8_t v_res_487_; lean_object* v_r_488_; 
v_res_487_ = lp_semantics_PS_both_x3f(v_p_483_, v_i_484_, v_j_485_, v_f_486_);
lean_dec(v_p_483_);
v_r_488_ = lean_box(v_res_487_);
return v_r_488_;
}
}
LEAN_EXPORT uint8_t lp_semantics_PS_feeds___lam__0(uint8_t v___x_489_, lean_object* v_s_490_, lean_object* v_t_491_){
_start:
{
lean_object* v_gives_492_; lean_object* v_uses_493_; uint8_t v___x_494_; 
v_gives_492_ = lean_ctor_get(v_s_490_, 2);
v_uses_493_ = lean_ctor_get(v_t_491_, 1);
v___x_494_ = lp_semantics_List_any___at___00PS_meet_spec__1(v_uses_493_, v_gives_492_);
if (v___x_494_ == 0)
{
return v___x_494_;
}
else
{
uint8_t v___x_495_; 
v___x_495_ = lp_semantics_PS_Step_excludes(v_s_490_, v_t_491_);
if (v___x_495_ == 0)
{
return v___x_494_;
}
else
{
return v___x_489_;
}
}
}
}
LEAN_EXPORT lean_object* lp_semantics_PS_feeds___lam__0___boxed(lean_object* v___x_496_, lean_object* v_s_497_, lean_object* v_t_498_){
_start:
{
uint8_t v___x_89__boxed_499_; uint8_t v_res_500_; lean_object* v_r_501_; 
v___x_89__boxed_499_ = lean_unbox(v___x_496_);
v_res_500_ = lp_semantics_PS_feeds___lam__0(v___x_89__boxed_499_, v_s_497_, v_t_498_);
lean_dec_ref(v_t_498_);
lean_dec_ref(v_s_497_);
v_r_501_ = lean_box(v_res_500_);
return v_r_501_;
}
}
LEAN_EXPORT uint8_t lp_semantics_PS_feeds(lean_object* v_p_502_, lean_object* v_i_503_, lean_object* v_j_504_){
_start:
{
uint8_t v___x_505_; 
v___x_505_ = lean_nat_dec_eq(v_i_503_, v_j_504_);
if (v___x_505_ == 0)
{
lean_object* v___x_506_; lean_object* v___f_507_; uint8_t v___x_508_; 
v___x_506_ = lean_box(v___x_505_);
v___f_507_ = lean_alloc_closure((void*)(lp_semantics_PS_feeds___lam__0___boxed), 3, 1);
lean_closure_set(v___f_507_, 0, v___x_506_);
v___x_508_ = lp_semantics_PS_both_x3f(v_p_502_, v_i_503_, v_j_504_, v___f_507_);
return v___x_508_;
}
else
{
uint8_t v___x_509_; 
lean_dec(v_j_504_);
lean_dec(v_i_503_);
v___x_509_ = 0;
return v___x_509_;
}
}
}
LEAN_EXPORT lean_object* lp_semantics_PS_feeds___boxed(lean_object* v_p_510_, lean_object* v_i_511_, lean_object* v_j_512_){
_start:
{
uint8_t v_res_513_; lean_object* v_r_514_; 
v_res_513_ = lp_semantics_PS_feeds(v_p_510_, v_i_511_, v_j_512_);
lean_dec(v_p_510_);
v_r_514_ = lean_box(v_res_513_);
return v_r_514_;
}
}
LEAN_EXPORT uint8_t lp_semantics_PS_before_go(lean_object* v_p_515_, lean_object* v_a_516_, lean_object* v_a_517_, lean_object* v_a_518_){
_start:
{
lean_object* v_zero_519_; uint8_t v_isZero_520_; 
v_zero_519_ = lean_unsigned_to_nat(0u);
v_isZero_520_ = lean_nat_dec_eq(v_a_516_, v_zero_519_);
if (v_isZero_520_ == 1)
{
uint8_t v___x_521_; 
lean_dec(v_a_518_);
lean_dec(v_a_517_);
v___x_521_ = 0;
return v___x_521_;
}
else
{
uint8_t v___x_522_; 
lean_inc(v_a_518_);
lean_inc(v_a_517_);
v___x_522_ = lp_semantics_PS_feeds(v_p_515_, v_a_517_, v_a_518_);
if (v___x_522_ == 0)
{
lean_object* v_one_523_; lean_object* v_n_524_; lean_object* v___x_525_; lean_object* v___x_526_; uint8_t v___x_527_; 
v_one_523_ = lean_unsigned_to_nat(1u);
v_n_524_ = lean_nat_sub(v_a_516_, v_one_523_);
v___x_525_ = l_List_lengthTR___redArg(v_p_515_);
v___x_526_ = l_List_range(v___x_525_);
v___x_527_ = lp_semantics_List_any___at___00PS_before_go_spec__0(v_p_515_, v_a_517_, v_n_524_, v_a_518_, v___x_526_);
lean_dec(v_n_524_);
return v___x_527_;
}
else
{
lean_dec(v_a_518_);
lean_dec(v_a_517_);
return v___x_522_;
}
}
}
}
LEAN_EXPORT uint8_t lp_semantics_List_any___at___00PS_before_go_spec__0(lean_object* v_p_528_, lean_object* v_a_529_, lean_object* v_n_530_, lean_object* v_a_531_, lean_object* v_x_532_){
_start:
{
if (lean_obj_tag(v_x_532_) == 0)
{
uint8_t v___x_533_; 
lean_dec(v_a_531_);
lean_dec(v_a_529_);
v___x_533_ = 0;
return v___x_533_;
}
else
{
lean_object* v_head_534_; lean_object* v_tail_535_; uint8_t v___x_536_; 
v_head_534_ = lean_ctor_get(v_x_532_, 0);
lean_inc_n(v_head_534_, 2);
v_tail_535_ = lean_ctor_get(v_x_532_, 1);
lean_inc(v_tail_535_);
lean_dec_ref_known(v_x_532_, 2);
lean_inc(v_a_529_);
v___x_536_ = lp_semantics_PS_feeds(v_p_528_, v_a_529_, v_head_534_);
if (v___x_536_ == 0)
{
lean_dec(v_head_534_);
v_x_532_ = v_tail_535_;
goto _start;
}
else
{
uint8_t v___x_538_; 
lean_inc(v_a_531_);
v___x_538_ = lp_semantics_PS_before_go(v_p_528_, v_n_530_, v_head_534_, v_a_531_);
if (v___x_538_ == 0)
{
v_x_532_ = v_tail_535_;
goto _start;
}
else
{
lean_dec(v_tail_535_);
lean_dec(v_a_531_);
lean_dec(v_a_529_);
return v___x_538_;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_semantics_List_any___at___00PS_before_go_spec__0___boxed(lean_object* v_p_540_, lean_object* v_a_541_, lean_object* v_n_542_, lean_object* v_a_543_, lean_object* v_x_544_){
_start:
{
uint8_t v_res_545_; lean_object* v_r_546_; 
v_res_545_ = lp_semantics_List_any___at___00PS_before_go_spec__0(v_p_540_, v_a_541_, v_n_542_, v_a_543_, v_x_544_);
lean_dec(v_n_542_);
lean_dec(v_p_540_);
v_r_546_ = lean_box(v_res_545_);
return v_r_546_;
}
}
LEAN_EXPORT lean_object* lp_semantics_PS_before_go___boxed(lean_object* v_p_547_, lean_object* v_a_548_, lean_object* v_a_549_, lean_object* v_a_550_){
_start:
{
uint8_t v_res_551_; lean_object* v_r_552_; 
v_res_551_ = lp_semantics_PS_before_go(v_p_547_, v_a_548_, v_a_549_, v_a_550_);
lean_dec(v_a_548_);
lean_dec(v_p_547_);
v_r_552_ = lean_box(v_res_551_);
return v_r_552_;
}
}
LEAN_EXPORT uint8_t lp_semantics_PS_before(lean_object* v_p_553_, lean_object* v_i_554_, lean_object* v_j_555_){
_start:
{
lean_object* v___x_556_; uint8_t v___x_557_; 
v___x_556_ = l_List_lengthTR___redArg(v_p_553_);
v___x_557_ = lp_semantics_PS_before_go(v_p_553_, v___x_556_, v_i_554_, v_j_555_);
lean_dec(v___x_556_);
return v___x_557_;
}
}
LEAN_EXPORT lean_object* lp_semantics_PS_before___boxed(lean_object* v_p_558_, lean_object* v_i_559_, lean_object* v_j_560_){
_start:
{
uint8_t v_res_561_; lean_object* v_r_562_; 
v_res_561_ = lp_semantics_PS_before(v_p_558_, v_i_559_, v_j_560_);
lean_dec(v_p_558_);
v_r_562_ = lean_box(v_res_561_);
return v_r_562_;
}
}
LEAN_EXPORT uint8_t lp_semantics_List_any___at___00PS_isThere_spec__1___lam__0(lean_object* v_x_563_, lean_object* v_x_564_){
_start:
{
lean_object* v_gives_565_; uint8_t v___x_566_; 
v_gives_565_ = lean_ctor_get(v_x_564_, 2);
v___x_566_ = lp_semantics_List_elem___at___00PS_meet_spec__0(v_x_563_, v_gives_565_);
return v___x_566_;
}
}
LEAN_EXPORT lean_object* lp_semantics_List_any___at___00PS_isThere_spec__1___lam__0___boxed(lean_object* v_x_567_, lean_object* v_x_568_){
_start:
{
uint8_t v_res_569_; lean_object* v_r_570_; 
v_res_569_ = lp_semantics_List_any___at___00PS_isThere_spec__1___lam__0(v_x_567_, v_x_568_);
lean_dec_ref(v_x_568_);
lean_dec_ref(v_x_567_);
v_r_570_ = lean_box(v_res_569_);
return v_r_570_;
}
}
LEAN_EXPORT uint8_t lp_semantics_List_any___at___00PS_isThere_spec__1(lean_object* v_p_571_, lean_object* v_x_572_, lean_object* v_x_573_){
_start:
{
if (lean_obj_tag(v_x_573_) == 0)
{
uint8_t v___x_574_; 
lean_dec_ref(v_x_572_);
v___x_574_ = 0;
return v___x_574_;
}
else
{
lean_object* v_head_575_; lean_object* v_tail_576_; lean_object* v___f_577_; uint8_t v___x_578_; 
v_head_575_ = lean_ctor_get(v_x_573_, 0);
lean_inc(v_head_575_);
v_tail_576_ = lean_ctor_get(v_x_573_, 1);
lean_inc(v_tail_576_);
lean_dec_ref_known(v_x_573_, 2);
lean_inc_ref(v_x_572_);
v___f_577_ = lean_alloc_closure((void*)(lp_semantics_List_any___at___00PS_isThere_spec__1___lam__0___boxed), 2, 1);
lean_closure_set(v___f_577_, 0, v_x_572_);
v___x_578_ = lp_semantics_PS_at_x3f(v_p_571_, v_head_575_, v___f_577_);
if (v___x_578_ == 0)
{
v_x_573_ = v_tail_576_;
goto _start;
}
else
{
lean_dec(v_tail_576_);
lean_dec_ref(v_x_572_);
return v___x_578_;
}
}
}
}
LEAN_EXPORT lean_object* lp_semantics_List_any___at___00PS_isThere_spec__1___boxed(lean_object* v_p_580_, lean_object* v_x_581_, lean_object* v_x_582_){
_start:
{
uint8_t v_res_583_; lean_object* v_r_584_; 
v_res_583_ = lp_semantics_List_any___at___00PS_isThere_spec__1(v_p_580_, v_x_581_, v_x_582_);
lean_dec(v_p_580_);
v_r_584_ = lean_box(v_res_583_);
return v_r_584_;
}
}
LEAN_EXPORT uint8_t lp_semantics_List_any___at___00PS_isThere_spec__0(lean_object* v_x_585_, lean_object* v_x_586_){
_start:
{
if (lean_obj_tag(v_x_586_) == 0)
{
uint8_t v___x_587_; 
v___x_587_ = 0;
return v___x_587_;
}
else
{
lean_object* v_head_588_; lean_object* v_tail_589_; lean_object* v_gives_590_; uint8_t v___x_591_; 
v_head_588_ = lean_ctor_get(v_x_586_, 0);
v_tail_589_ = lean_ctor_get(v_x_586_, 1);
v_gives_590_ = lean_ctor_get(v_head_588_, 2);
v___x_591_ = lp_semantics_List_elem___at___00PS_meet_spec__0(v_x_585_, v_gives_590_);
if (v___x_591_ == 0)
{
v_x_586_ = v_tail_589_;
goto _start;
}
else
{
return v___x_591_;
}
}
}
}
LEAN_EXPORT lean_object* lp_semantics_List_any___at___00PS_isThere_spec__0___boxed(lean_object* v_x_593_, lean_object* v_x_594_){
_start:
{
uint8_t v_res_595_; lean_object* v_r_596_; 
v_res_595_ = lp_semantics_List_any___at___00PS_isThere_spec__0(v_x_593_, v_x_594_);
lean_dec(v_x_594_);
lean_dec_ref(v_x_593_);
v_r_596_ = lean_box(v_res_595_);
return v_r_596_;
}
}
LEAN_EXPORT uint8_t lp_semantics_List_all___at___00PS_isThere_spec__2(lean_object* v_p_597_, lean_object* v_done_598_, lean_object* v_x_599_){
_start:
{
if (lean_obj_tag(v_x_599_) == 0)
{
uint8_t v___x_600_; 
lean_dec(v_done_598_);
v___x_600_ = 1;
return v___x_600_;
}
else
{
lean_object* v_head_601_; lean_object* v_tail_602_; uint8_t v___x_603_; 
v_head_601_ = lean_ctor_get(v_x_599_, 0);
lean_inc(v_head_601_);
v_tail_602_ = lean_ctor_get(v_x_599_, 1);
lean_inc(v_tail_602_);
lean_dec_ref_known(v_x_599_, 2);
v___x_603_ = lp_semantics_List_any___at___00PS_isThere_spec__0(v_head_601_, v_p_597_);
if (v___x_603_ == 0)
{
lean_dec(v_head_601_);
v_x_599_ = v_tail_602_;
goto _start;
}
else
{
uint8_t v___x_605_; 
lean_inc(v_done_598_);
v___x_605_ = lp_semantics_List_any___at___00PS_isThere_spec__1(v_p_597_, v_head_601_, v_done_598_);
if (v___x_605_ == 0)
{
lean_dec(v_tail_602_);
lean_dec(v_done_598_);
return v___x_605_;
}
else
{
v_x_599_ = v_tail_602_;
goto _start;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_semantics_List_all___at___00PS_isThere_spec__2___boxed(lean_object* v_p_607_, lean_object* v_done_608_, lean_object* v_x_609_){
_start:
{
uint8_t v_res_610_; lean_object* v_r_611_; 
v_res_610_ = lp_semantics_List_all___at___00PS_isThere_spec__2(v_p_607_, v_done_608_, v_x_609_);
lean_dec(v_p_607_);
v_r_611_ = lean_box(v_res_610_);
return v_r_611_;
}
}
LEAN_EXPORT uint8_t lp_semantics_PS_isThere___lam__0(lean_object* v_p_612_, lean_object* v_done_613_, lean_object* v_s_614_){
_start:
{
lean_object* v_replaces_615_; uint8_t v___x_616_; 
v_replaces_615_ = lean_ctor_get(v_s_614_, 3);
lean_inc(v_replaces_615_);
lean_dec_ref(v_s_614_);
v___x_616_ = lp_semantics_List_all___at___00PS_isThere_spec__2(v_p_612_, v_done_613_, v_replaces_615_);
return v___x_616_;
}
}
LEAN_EXPORT lean_object* lp_semantics_PS_isThere___lam__0___boxed(lean_object* v_p_617_, lean_object* v_done_618_, lean_object* v_s_619_){
_start:
{
uint8_t v_res_620_; lean_object* v_r_621_; 
v_res_620_ = lp_semantics_PS_isThere___lam__0(v_p_617_, v_done_618_, v_s_619_);
lean_dec(v_p_617_);
v_r_621_ = lean_box(v_res_620_);
return v_r_621_;
}
}
LEAN_EXPORT uint8_t lp_semantics_PS_isThere(lean_object* v_p_622_, lean_object* v_done_623_, lean_object* v_k_624_){
_start:
{
lean_object* v___f_625_; uint8_t v___x_626_; 
lean_inc(v_p_622_);
v___f_625_ = lean_alloc_closure((void*)(lp_semantics_PS_isThere___lam__0___boxed), 3, 2);
lean_closure_set(v___f_625_, 0, v_p_622_);
lean_closure_set(v___f_625_, 1, v_done_623_);
v___x_626_ = lp_semantics_PS_at_x3f(v_p_622_, v_k_624_, v___f_625_);
lean_dec(v_p_622_);
return v___x_626_;
}
}
LEAN_EXPORT lean_object* lp_semantics_PS_isThere___boxed(lean_object* v_p_627_, lean_object* v_done_628_, lean_object* v_k_629_){
_start:
{
uint8_t v_res_630_; lean_object* v_r_631_; 
v_res_630_ = lp_semantics_PS_isThere(v_p_627_, v_done_628_, v_k_629_);
v_r_631_ = lean_box(v_res_630_);
return v_r_631_;
}
}
LEAN_EXPORT uint8_t lp_semantics_PS_mayStart___lam__0(lean_object* v_w_632_, lean_object* v_x_633_){
_start:
{
uint8_t v___x_634_; 
v___x_634_ = lp_semantics_PS_Step_runsIn(v_w_632_, v_x_633_);
return v___x_634_;
}
}
LEAN_EXPORT lean_object* lp_semantics_PS_mayStart___lam__0___boxed(lean_object* v_w_635_, lean_object* v_x_636_){
_start:
{
uint8_t v_res_637_; lean_object* v_r_638_; 
v_res_637_ = lp_semantics_PS_mayStart___lam__0(v_w_635_, v_x_636_);
v_r_638_ = lean_box(v_res_637_);
return v_r_638_;
}
}
LEAN_EXPORT uint8_t lp_semantics_List_all___at___00PS_mayStart_spec__0(lean_object* v_p_639_, lean_object* v_k_640_, uint8_t v___x_641_, lean_object* v_w_642_, lean_object* v_done_643_, lean_object* v_x_644_){
_start:
{
if (lean_obj_tag(v_x_644_) == 0)
{
uint8_t v___x_645_; 
lean_dec_ref(v_w_642_);
lean_dec(v_k_640_);
v___x_645_ = 1;
return v___x_645_;
}
else
{
lean_object* v_head_646_; lean_object* v_tail_647_; uint8_t v___y_649_; uint8_t v___x_651_; 
v_head_646_ = lean_ctor_get(v_x_644_, 0);
lean_inc_n(v_head_646_, 2);
v_tail_647_ = lean_ctor_get(v_x_644_, 1);
lean_inc(v_tail_647_);
lean_dec_ref_known(v_x_644_, 2);
lean_inc(v_k_640_);
v___x_651_ = lp_semantics_PS_before(v_p_639_, v_head_646_, v_k_640_);
if (v___x_651_ == 0)
{
lean_dec(v_head_646_);
v___y_649_ = v___x_641_;
goto v___jp_648_;
}
else
{
lean_object* v___f_652_; uint8_t v___x_653_; 
lean_inc_ref(v_w_642_);
v___f_652_ = lean_alloc_closure((void*)(lp_semantics_PS_mayStart___lam__0___boxed), 2, 1);
lean_closure_set(v___f_652_, 0, v_w_642_);
lean_inc(v_head_646_);
v___x_653_ = lp_semantics_PS_at_x3f(v_p_639_, v_head_646_, v___f_652_);
if (v___x_653_ == 0)
{
lean_dec(v_head_646_);
v___y_649_ = v___x_641_;
goto v___jp_648_;
}
else
{
uint8_t v___x_654_; 
v___x_654_ = l_List_elem___at___00Lean_Meta_Occurrences_contains_spec__0(v_head_646_, v_done_643_);
lean_dec(v_head_646_);
v___y_649_ = v___x_654_;
goto v___jp_648_;
}
}
v___jp_648_:
{
if (v___y_649_ == 0)
{
lean_dec(v_tail_647_);
lean_dec_ref(v_w_642_);
lean_dec(v_k_640_);
return v___y_649_;
}
else
{
v_x_644_ = v_tail_647_;
goto _start;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_semantics_List_all___at___00PS_mayStart_spec__0___boxed(lean_object* v_p_655_, lean_object* v_k_656_, lean_object* v___x_657_, lean_object* v_w_658_, lean_object* v_done_659_, lean_object* v_x_660_){
_start:
{
uint8_t v___x_245__boxed_661_; uint8_t v_res_662_; lean_object* v_r_663_; 
v___x_245__boxed_661_ = lean_unbox(v___x_657_);
v_res_662_ = lp_semantics_List_all___at___00PS_mayStart_spec__0(v_p_655_, v_k_656_, v___x_245__boxed_661_, v_w_658_, v_done_659_, v_x_660_);
lean_dec(v_done_659_);
lean_dec(v_p_655_);
v_r_663_ = lean_box(v_res_662_);
return v_r_663_;
}
}
LEAN_EXPORT uint8_t lp_semantics_PS_mayStart(lean_object* v_p_664_, lean_object* v_w_665_, lean_object* v_done_666_, lean_object* v_k_667_){
_start:
{
lean_object* v___f_668_; uint8_t v___x_669_; 
lean_inc_ref(v_w_665_);
v___f_668_ = lean_alloc_closure((void*)(lp_semantics_PS_mayStart___lam__0___boxed), 2, 1);
lean_closure_set(v___f_668_, 0, v_w_665_);
lean_inc(v_k_667_);
v___x_669_ = lp_semantics_PS_at_x3f(v_p_664_, v_k_667_, v___f_668_);
if (v___x_669_ == 0)
{
lean_dec(v_k_667_);
lean_dec(v_done_666_);
lean_dec_ref(v_w_665_);
lean_dec(v_p_664_);
return v___x_669_;
}
else
{
uint8_t v___x_670_; 
v___x_670_ = l_List_elem___at___00Lean_Meta_Occurrences_contains_spec__0(v_k_667_, v_done_666_);
if (v___x_670_ == 0)
{
uint8_t v___x_671_; 
lean_inc(v_k_667_);
lean_inc(v_done_666_);
lean_inc(v_p_664_);
v___x_671_ = lp_semantics_PS_isThere(v_p_664_, v_done_666_, v_k_667_);
if (v___x_671_ == 0)
{
lean_dec(v_k_667_);
lean_dec(v_done_666_);
lean_dec_ref(v_w_665_);
lean_dec(v_p_664_);
return v___x_671_;
}
else
{
lean_object* v___x_672_; lean_object* v___x_673_; uint8_t v___x_674_; 
v___x_672_ = l_List_lengthTR___redArg(v_p_664_);
v___x_673_ = l_List_range(v___x_672_);
v___x_674_ = lp_semantics_List_all___at___00PS_mayStart_spec__0(v_p_664_, v_k_667_, v___x_671_, v_w_665_, v_done_666_, v___x_673_);
lean_dec(v_done_666_);
lean_dec(v_p_664_);
return v___x_674_;
}
}
else
{
uint8_t v___x_675_; 
lean_dec(v_k_667_);
lean_dec(v_done_666_);
lean_dec_ref(v_w_665_);
lean_dec(v_p_664_);
v___x_675_ = 0;
return v___x_675_;
}
}
}
}
LEAN_EXPORT lean_object* lp_semantics_PS_mayStart___boxed(lean_object* v_p_676_, lean_object* v_w_677_, lean_object* v_done_678_, lean_object* v_k_679_){
_start:
{
uint8_t v_res_680_; lean_object* v_r_681_; 
v_res_680_ = lp_semantics_PS_mayStart(v_p_676_, v_w_677_, v_done_678_, v_k_679_);
v_r_681_ = lean_box(v_res_680_);
return v_r_681_;
}
}
LEAN_EXPORT uint8_t lp_semantics_PS_usesUp___lam__0(lean_object* v_s_682_, lean_object* v_t_683_){
_start:
{
lean_object* v_replaces_684_; lean_object* v_gives_685_; uint8_t v___x_686_; 
v_replaces_684_ = lean_ctor_get(v_s_682_, 3);
v_gives_685_ = lean_ctor_get(v_t_683_, 2);
v___x_686_ = lp_semantics_List_any___at___00PS_meet_spec__1(v_gives_685_, v_replaces_684_);
return v___x_686_;
}
}
LEAN_EXPORT lean_object* lp_semantics_PS_usesUp___lam__0___boxed(lean_object* v_s_687_, lean_object* v_t_688_){
_start:
{
uint8_t v_res_689_; lean_object* v_r_690_; 
v_res_689_ = lp_semantics_PS_usesUp___lam__0(v_s_687_, v_t_688_);
lean_dec_ref(v_t_688_);
lean_dec_ref(v_s_687_);
v_r_690_ = lean_box(v_res_689_);
return v_r_690_;
}
}
LEAN_EXPORT uint8_t lp_semantics_PS_usesUp(lean_object* v_p_692_, lean_object* v_k_693_, lean_object* v_i_694_){
_start:
{
lean_object* v___f_695_; uint8_t v___x_696_; 
v___f_695_ = ((lean_object*)(lp_semantics_PS_usesUp___closed__0));
v___x_696_ = lp_semantics_PS_both_x3f(v_p_692_, v_k_693_, v_i_694_, v___f_695_);
return v___x_696_;
}
}
LEAN_EXPORT lean_object* lp_semantics_PS_usesUp___boxed(lean_object* v_p_697_, lean_object* v_k_698_, lean_object* v_i_699_){
_start:
{
uint8_t v_res_700_; lean_object* v_r_701_; 
v_res_700_ = lp_semantics_PS_usesUp(v_p_697_, v_k_698_, v_i_699_);
lean_dec(v_p_697_);
v_r_701_ = lean_box(v_res_700_);
return v_r_701_;
}
}
LEAN_EXPORT lean_object* lp_semantics_List_filterTR_loop___at___00PS_inPlace_spec__0(lean_object* v_p_702_, lean_object* v_head_703_, lean_object* v_a_704_, lean_object* v_a_705_){
_start:
{
if (lean_obj_tag(v_a_704_) == 0)
{
lean_object* v___x_706_; 
lean_dec(v_head_703_);
v___x_706_ = l_List_reverse___redArg(v_a_705_);
return v___x_706_;
}
else
{
lean_object* v_head_707_; lean_object* v_tail_708_; lean_object* v___x_710_; uint8_t v_isShared_711_; uint8_t v_isSharedCheck_718_; 
v_head_707_ = lean_ctor_get(v_a_704_, 0);
v_tail_708_ = lean_ctor_get(v_a_704_, 1);
v_isSharedCheck_718_ = !lean_is_exclusive(v_a_704_);
if (v_isSharedCheck_718_ == 0)
{
v___x_710_ = v_a_704_;
v_isShared_711_ = v_isSharedCheck_718_;
goto v_resetjp_709_;
}
else
{
lean_inc(v_tail_708_);
lean_inc(v_head_707_);
lean_dec(v_a_704_);
v___x_710_ = lean_box(0);
v_isShared_711_ = v_isSharedCheck_718_;
goto v_resetjp_709_;
}
v_resetjp_709_:
{
uint8_t v___x_712_; 
lean_inc(v_head_707_);
lean_inc(v_head_703_);
v___x_712_ = lp_semantics_PS_usesUp(v_p_702_, v_head_703_, v_head_707_);
if (v___x_712_ == 0)
{
lean_object* v___x_714_; 
if (v_isShared_711_ == 0)
{
lean_ctor_set(v___x_710_, 1, v_a_705_);
v___x_714_ = v___x_710_;
goto v_reusejp_713_;
}
else
{
lean_object* v_reuseFailAlloc_716_; 
v_reuseFailAlloc_716_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v_reuseFailAlloc_716_, 0, v_head_707_);
lean_ctor_set(v_reuseFailAlloc_716_, 1, v_a_705_);
v___x_714_ = v_reuseFailAlloc_716_;
goto v_reusejp_713_;
}
v_reusejp_713_:
{
v_a_704_ = v_tail_708_;
v_a_705_ = v___x_714_;
goto _start;
}
}
else
{
lean_del_object(v___x_710_);
lean_dec(v_head_707_);
v_a_704_ = v_tail_708_;
goto _start;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_semantics_List_filterTR_loop___at___00PS_inPlace_spec__0___boxed(lean_object* v_p_719_, lean_object* v_head_720_, lean_object* v_a_721_, lean_object* v_a_722_){
_start:
{
lean_object* v_res_723_; 
v_res_723_ = lp_semantics_List_filterTR_loop___at___00PS_inPlace_spec__0(v_p_719_, v_head_720_, v_a_721_, v_a_722_);
lean_dec(v_p_719_);
return v_res_723_;
}
}
LEAN_EXPORT lean_object* lp_semantics_PS_inPlace(lean_object* v_p_725_, lean_object* v_x_726_){
_start:
{
if (lean_obj_tag(v_x_726_) == 0)
{
return v_x_726_;
}
else
{
lean_object* v_head_727_; lean_object* v_tail_728_; lean_object* v___x_730_; uint8_t v_isShared_731_; uint8_t v_isSharedCheck_740_; 
v_head_727_ = lean_ctor_get(v_x_726_, 0);
v_tail_728_ = lean_ctor_get(v_x_726_, 1);
v_isSharedCheck_740_ = !lean_is_exclusive(v_x_726_);
if (v_isSharedCheck_740_ == 0)
{
v___x_730_ = v_x_726_;
v_isShared_731_ = v_isSharedCheck_740_;
goto v_resetjp_729_;
}
else
{
lean_inc(v_tail_728_);
lean_inc(v_head_727_);
lean_dec(v_x_726_);
v___x_730_ = lean_box(0);
v_isShared_731_ = v_isSharedCheck_740_;
goto v_resetjp_729_;
}
v_resetjp_729_:
{
lean_object* v___f_732_; lean_object* v___x_733_; lean_object* v___x_734_; lean_object* v_rest_735_; uint8_t v___x_736_; 
v___f_732_ = ((lean_object*)(lp_semantics_PS_inPlace___closed__0));
v___x_733_ = lp_semantics_PS_inPlace(v_p_725_, v_tail_728_);
v___x_734_ = lean_box(0);
lean_inc_n(v_head_727_, 2);
v_rest_735_ = lp_semantics_List_filterTR_loop___at___00PS_inPlace_spec__0(v_p_725_, v_head_727_, v___x_733_, v___x_734_);
v___x_736_ = lp_semantics_PS_at_x3f(v_p_725_, v_head_727_, v___f_732_);
if (v___x_736_ == 0)
{
lean_del_object(v___x_730_);
lean_dec(v_head_727_);
return v_rest_735_;
}
else
{
lean_object* v___x_738_; 
if (v_isShared_731_ == 0)
{
lean_ctor_set(v___x_730_, 1, v_rest_735_);
v___x_738_ = v___x_730_;
goto v_reusejp_737_;
}
else
{
lean_object* v_reuseFailAlloc_739_; 
v_reuseFailAlloc_739_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v_reuseFailAlloc_739_, 0, v_head_727_);
lean_ctor_set(v_reuseFailAlloc_739_, 1, v_rest_735_);
v___x_738_ = v_reuseFailAlloc_739_;
goto v_reusejp_737_;
}
v_reusejp_737_:
{
return v___x_738_;
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_semantics_PS_inPlace___boxed(lean_object* v_p_741_, lean_object* v_x_742_){
_start:
{
lean_object* v_res_743_; 
v_res_743_ = lp_semantics_PS_inPlace(v_p_741_, v_x_742_);
lean_dec(v_p_741_);
return v_res_743_;
}
}
LEAN_EXPORT uint8_t lp_semantics_List_filterTR_loop___at___00PS_broughtBack_spec__0___lam__0(lean_object* v_s_744_, lean_object* v_t_745_){
_start:
{
lean_object* v_gives_746_; lean_object* v___x_747_; uint8_t v___x_748_; 
v_gives_746_ = lean_ctor_get(v_t_745_, 2);
v___x_747_ = lp_semantics_PS_Step_restores(v_s_744_);
v___x_748_ = lp_semantics_List_any___at___00PS_meet_spec__1(v_gives_746_, v___x_747_);
lean_dec(v___x_747_);
return v___x_748_;
}
}
LEAN_EXPORT lean_object* lp_semantics_List_filterTR_loop___at___00PS_broughtBack_spec__0___lam__0___boxed(lean_object* v_s_749_, lean_object* v_t_750_){
_start:
{
uint8_t v_res_751_; lean_object* v_r_752_; 
v_res_751_ = lp_semantics_List_filterTR_loop___at___00PS_broughtBack_spec__0___lam__0(v_s_749_, v_t_750_);
lean_dec_ref(v_t_750_);
lean_dec_ref(v_s_749_);
v_r_752_ = lean_box(v_res_751_);
return v_r_752_;
}
}
LEAN_EXPORT lean_object* lp_semantics_List_filterTR_loop___at___00PS_broughtBack_spec__0(lean_object* v_p_754_, lean_object* v_k_755_, lean_object* v_a_756_, lean_object* v_a_757_){
_start:
{
if (lean_obj_tag(v_a_756_) == 0)
{
lean_object* v___x_758_; 
lean_dec(v_k_755_);
v___x_758_ = l_List_reverse___redArg(v_a_757_);
return v___x_758_;
}
else
{
lean_object* v_head_759_; lean_object* v_tail_760_; lean_object* v___x_762_; uint8_t v_isShared_763_; uint8_t v_isSharedCheck_774_; 
v_head_759_ = lean_ctor_get(v_a_756_, 0);
v_tail_760_ = lean_ctor_get(v_a_756_, 1);
v_isSharedCheck_774_ = !lean_is_exclusive(v_a_756_);
if (v_isSharedCheck_774_ == 0)
{
v___x_762_ = v_a_756_;
v_isShared_763_ = v_isSharedCheck_774_;
goto v_resetjp_761_;
}
else
{
lean_inc(v_tail_760_);
lean_inc(v_head_759_);
lean_dec(v_a_756_);
v___x_762_ = lean_box(0);
v_isShared_763_ = v_isSharedCheck_774_;
goto v_resetjp_761_;
}
v_resetjp_761_:
{
lean_object* v___f_764_; uint8_t v___x_765_; 
v___f_764_ = ((lean_object*)(lp_semantics_PS_inPlace___closed__0));
lean_inc(v_head_759_);
v___x_765_ = lp_semantics_PS_at_x3f(v_p_754_, v_head_759_, v___f_764_);
if (v___x_765_ == 0)
{
lean_del_object(v___x_762_);
lean_dec(v_head_759_);
v_a_756_ = v_tail_760_;
goto _start;
}
else
{
lean_object* v___f_767_; uint8_t v___x_768_; 
v___f_767_ = ((lean_object*)(lp_semantics_List_filterTR_loop___at___00PS_broughtBack_spec__0___closed__0));
lean_inc(v_head_759_);
lean_inc(v_k_755_);
v___x_768_ = lp_semantics_PS_both_x3f(v_p_754_, v_k_755_, v_head_759_, v___f_767_);
if (v___x_768_ == 0)
{
lean_del_object(v___x_762_);
lean_dec(v_head_759_);
v_a_756_ = v_tail_760_;
goto _start;
}
else
{
lean_object* v___x_771_; 
if (v_isShared_763_ == 0)
{
lean_ctor_set(v___x_762_, 1, v_a_757_);
v___x_771_ = v___x_762_;
goto v_reusejp_770_;
}
else
{
lean_object* v_reuseFailAlloc_773_; 
v_reuseFailAlloc_773_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v_reuseFailAlloc_773_, 0, v_head_759_);
lean_ctor_set(v_reuseFailAlloc_773_, 1, v_a_757_);
v___x_771_ = v_reuseFailAlloc_773_;
goto v_reusejp_770_;
}
v_reusejp_770_:
{
v_a_756_ = v_tail_760_;
v_a_757_ = v___x_771_;
goto _start;
}
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_semantics_List_filterTR_loop___at___00PS_broughtBack_spec__0___boxed(lean_object* v_p_775_, lean_object* v_k_776_, lean_object* v_a_777_, lean_object* v_a_778_){
_start:
{
lean_object* v_res_779_; 
v_res_779_ = lp_semantics_List_filterTR_loop___at___00PS_broughtBack_spec__0(v_p_775_, v_k_776_, v_a_777_, v_a_778_);
lean_dec(v_p_775_);
return v_res_779_;
}
}
LEAN_EXPORT lean_object* lp_semantics_PS_broughtBack(lean_object* v_p_780_, lean_object* v_done_781_, lean_object* v_k_782_){
_start:
{
lean_object* v___x_783_; lean_object* v___x_784_; 
v___x_783_ = lean_box(0);
v___x_784_ = lp_semantics_List_filterTR_loop___at___00PS_broughtBack_spec__0(v_p_780_, v_k_782_, v_done_781_, v___x_783_);
return v___x_784_;
}
}
LEAN_EXPORT lean_object* lp_semantics_PS_broughtBack___boxed(lean_object* v_p_785_, lean_object* v_done_786_, lean_object* v_k_787_){
_start:
{
lean_object* v_res_788_; 
v_res_788_ = lp_semantics_PS_broughtBack(v_p_785_, v_done_786_, v_k_787_);
lean_dec(v_p_785_);
return v_res_788_;
}
}
LEAN_EXPORT uint8_t lp_semantics_PS_instDecidableEqUndone_decEq(lean_object* v_x_789_, lean_object* v_x_790_){
_start:
{
lean_object* v_order_791_; lean_object* v_failed_792_; lean_object* v_left_793_; lean_object* v_order_794_; lean_object* v_failed_795_; lean_object* v_left_796_; lean_object* v___x_797_; uint8_t v___x_798_; 
v_order_791_ = lean_ctor_get(v_x_789_, 0);
lean_inc(v_order_791_);
v_failed_792_ = lean_ctor_get(v_x_789_, 1);
lean_inc(v_failed_792_);
v_left_793_ = lean_ctor_get(v_x_789_, 2);
lean_inc(v_left_793_);
lean_dec_ref(v_x_789_);
v_order_794_ = lean_ctor_get(v_x_790_, 0);
lean_inc(v_order_794_);
v_failed_795_ = lean_ctor_get(v_x_790_, 1);
lean_inc(v_failed_795_);
v_left_796_ = lean_ctor_get(v_x_790_, 2);
lean_inc(v_left_796_);
lean_dec_ref(v_x_790_);
v___x_797_ = lean_alloc_closure((void*)(l_instDecidableEqNat___boxed), 2, 0);
lean_inc_ref(v___x_797_);
v___x_798_ = l_instDecidableEqList___redArg(v___x_797_, v_order_791_, v_order_794_);
if (v___x_798_ == 0)
{
lean_dec_ref(v___x_797_);
lean_dec(v_left_796_);
lean_dec(v_failed_795_);
lean_dec(v_left_793_);
lean_dec(v_failed_792_);
return v___x_798_;
}
else
{
uint8_t v___x_799_; 
lean_inc_ref(v___x_797_);
v___x_799_ = l_instDecidableEqList___redArg(v___x_797_, v_failed_792_, v_failed_795_);
if (v___x_799_ == 0)
{
lean_dec_ref(v___x_797_);
lean_dec(v_left_796_);
lean_dec(v_left_793_);
return v___x_799_;
}
else
{
uint8_t v___x_800_; 
v___x_800_ = l_instDecidableEqList___redArg(v___x_797_, v_left_793_, v_left_796_);
return v___x_800_;
}
}
}
}
LEAN_EXPORT lean_object* lp_semantics_PS_instDecidableEqUndone_decEq___boxed(lean_object* v_x_801_, lean_object* v_x_802_){
_start:
{
uint8_t v_res_803_; lean_object* v_r_804_; 
v_res_803_ = lp_semantics_PS_instDecidableEqUndone_decEq(v_x_801_, v_x_802_);
v_r_804_ = lean_box(v_res_803_);
return v_r_804_;
}
}
LEAN_EXPORT uint8_t lp_semantics_PS_instDecidableEqUndone(lean_object* v_x_805_, lean_object* v_x_806_){
_start:
{
uint8_t v___x_807_; 
v___x_807_ = lp_semantics_PS_instDecidableEqUndone_decEq(v_x_805_, v_x_806_);
return v___x_807_;
}
}
LEAN_EXPORT lean_object* lp_semantics_PS_instDecidableEqUndone___boxed(lean_object* v_x_808_, lean_object* v_x_809_){
_start:
{
uint8_t v_res_810_; lean_object* v_r_811_; 
v_res_810_ = lp_semantics_PS_instDecidableEqUndone(v_x_808_, v_x_809_);
v_r_811_ = lean_box(v_res_810_);
return v_r_811_;
}
}
LEAN_EXPORT lean_object* lp_semantics_Std_Format_joinSep___at___00List_repr_x27___at___00PS_instReprUndone_repr_spec__0_spec__0___lam__0(lean_object* v___y_812_){
_start:
{
lean_object* v___x_813_; lean_object* v___x_814_; 
v___x_813_ = l_Nat_reprFast(v___y_812_);
v___x_814_ = lean_alloc_ctor(3, 1, 0);
lean_ctor_set(v___x_814_, 0, v___x_813_);
return v___x_814_;
}
}
LEAN_EXPORT lean_object* lp_semantics_List_foldl___at___00List_foldl___at___00Std_Format_joinSep___at___00List_repr_x27___at___00PS_instReprUndone_repr_spec__0_spec__0_spec__1_spec__2(lean_object* v_x_815_, lean_object* v_x_816_, lean_object* v_x_817_){
_start:
{
if (lean_obj_tag(v_x_817_) == 0)
{
lean_dec(v_x_815_);
return v_x_816_;
}
else
{
lean_object* v_head_818_; lean_object* v_tail_819_; lean_object* v___x_821_; uint8_t v_isShared_822_; uint8_t v_isSharedCheck_830_; 
v_head_818_ = lean_ctor_get(v_x_817_, 0);
v_tail_819_ = lean_ctor_get(v_x_817_, 1);
v_isSharedCheck_830_ = !lean_is_exclusive(v_x_817_);
if (v_isSharedCheck_830_ == 0)
{
v___x_821_ = v_x_817_;
v_isShared_822_ = v_isSharedCheck_830_;
goto v_resetjp_820_;
}
else
{
lean_inc(v_tail_819_);
lean_inc(v_head_818_);
lean_dec(v_x_817_);
v___x_821_ = lean_box(0);
v_isShared_822_ = v_isSharedCheck_830_;
goto v_resetjp_820_;
}
v_resetjp_820_:
{
lean_object* v___x_824_; 
lean_inc(v_x_815_);
if (v_isShared_822_ == 0)
{
lean_ctor_set_tag(v___x_821_, 5);
lean_ctor_set(v___x_821_, 1, v_x_815_);
lean_ctor_set(v___x_821_, 0, v_x_816_);
v___x_824_ = v___x_821_;
goto v_reusejp_823_;
}
else
{
lean_object* v_reuseFailAlloc_829_; 
v_reuseFailAlloc_829_ = lean_alloc_ctor(5, 2, 0);
lean_ctor_set(v_reuseFailAlloc_829_, 0, v_x_816_);
lean_ctor_set(v_reuseFailAlloc_829_, 1, v_x_815_);
v___x_824_ = v_reuseFailAlloc_829_;
goto v_reusejp_823_;
}
v_reusejp_823_:
{
lean_object* v___x_825_; lean_object* v___x_826_; lean_object* v___x_827_; 
v___x_825_ = l_Nat_reprFast(v_head_818_);
v___x_826_ = lean_alloc_ctor(3, 1, 0);
lean_ctor_set(v___x_826_, 0, v___x_825_);
v___x_827_ = lean_alloc_ctor(5, 2, 0);
lean_ctor_set(v___x_827_, 0, v___x_824_);
lean_ctor_set(v___x_827_, 1, v___x_826_);
v_x_816_ = v___x_827_;
v_x_817_ = v_tail_819_;
goto _start;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_semantics_List_foldl___at___00Std_Format_joinSep___at___00List_repr_x27___at___00PS_instReprUndone_repr_spec__0_spec__0_spec__1(lean_object* v_x_831_, lean_object* v_x_832_, lean_object* v_x_833_){
_start:
{
if (lean_obj_tag(v_x_833_) == 0)
{
lean_dec(v_x_831_);
return v_x_832_;
}
else
{
lean_object* v_head_834_; lean_object* v_tail_835_; lean_object* v___x_837_; uint8_t v_isShared_838_; uint8_t v_isSharedCheck_846_; 
v_head_834_ = lean_ctor_get(v_x_833_, 0);
v_tail_835_ = lean_ctor_get(v_x_833_, 1);
v_isSharedCheck_846_ = !lean_is_exclusive(v_x_833_);
if (v_isSharedCheck_846_ == 0)
{
v___x_837_ = v_x_833_;
v_isShared_838_ = v_isSharedCheck_846_;
goto v_resetjp_836_;
}
else
{
lean_inc(v_tail_835_);
lean_inc(v_head_834_);
lean_dec(v_x_833_);
v___x_837_ = lean_box(0);
v_isShared_838_ = v_isSharedCheck_846_;
goto v_resetjp_836_;
}
v_resetjp_836_:
{
lean_object* v___x_840_; 
lean_inc(v_x_831_);
if (v_isShared_838_ == 0)
{
lean_ctor_set_tag(v___x_837_, 5);
lean_ctor_set(v___x_837_, 1, v_x_831_);
lean_ctor_set(v___x_837_, 0, v_x_832_);
v___x_840_ = v___x_837_;
goto v_reusejp_839_;
}
else
{
lean_object* v_reuseFailAlloc_845_; 
v_reuseFailAlloc_845_ = lean_alloc_ctor(5, 2, 0);
lean_ctor_set(v_reuseFailAlloc_845_, 0, v_x_832_);
lean_ctor_set(v_reuseFailAlloc_845_, 1, v_x_831_);
v___x_840_ = v_reuseFailAlloc_845_;
goto v_reusejp_839_;
}
v_reusejp_839_:
{
lean_object* v___x_841_; lean_object* v___x_842_; lean_object* v___x_843_; lean_object* v___x_844_; 
v___x_841_ = l_Nat_reprFast(v_head_834_);
v___x_842_ = lean_alloc_ctor(3, 1, 0);
lean_ctor_set(v___x_842_, 0, v___x_841_);
v___x_843_ = lean_alloc_ctor(5, 2, 0);
lean_ctor_set(v___x_843_, 0, v___x_840_);
lean_ctor_set(v___x_843_, 1, v___x_842_);
v___x_844_ = lp_semantics_List_foldl___at___00List_foldl___at___00Std_Format_joinSep___at___00List_repr_x27___at___00PS_instReprUndone_repr_spec__0_spec__0_spec__1_spec__2(v_x_831_, v___x_843_, v_tail_835_);
return v___x_844_;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_semantics_Std_Format_joinSep___at___00List_repr_x27___at___00PS_instReprUndone_repr_spec__0_spec__0(lean_object* v_x_847_, lean_object* v_x_848_){
_start:
{
if (lean_obj_tag(v_x_847_) == 0)
{
lean_object* v___x_849_; 
lean_dec(v_x_848_);
v___x_849_ = lean_box(0);
return v___x_849_;
}
else
{
lean_object* v_tail_850_; 
v_tail_850_ = lean_ctor_get(v_x_847_, 1);
if (lean_obj_tag(v_tail_850_) == 0)
{
lean_object* v_head_851_; lean_object* v___x_852_; 
lean_dec(v_x_848_);
v_head_851_ = lean_ctor_get(v_x_847_, 0);
lean_inc(v_head_851_);
lean_dec_ref_known(v_x_847_, 2);
v___x_852_ = lp_semantics_Std_Format_joinSep___at___00List_repr_x27___at___00PS_instReprUndone_repr_spec__0_spec__0___lam__0(v_head_851_);
return v___x_852_;
}
else
{
lean_object* v_head_853_; lean_object* v___x_854_; lean_object* v___x_855_; 
lean_inc(v_tail_850_);
v_head_853_ = lean_ctor_get(v_x_847_, 0);
lean_inc(v_head_853_);
lean_dec_ref_known(v_x_847_, 2);
v___x_854_ = lp_semantics_Std_Format_joinSep___at___00List_repr_x27___at___00PS_instReprUndone_repr_spec__0_spec__0___lam__0(v_head_853_);
v___x_855_ = lp_semantics_List_foldl___at___00Std_Format_joinSep___at___00List_repr_x27___at___00PS_instReprUndone_repr_spec__0_spec__0_spec__1(v_x_848_, v___x_854_, v_tail_850_);
return v___x_855_;
}
}
}
}
static lean_object* _init_lp_semantics_List_repr_x27___at___00PS_instReprUndone_repr_spec__0___redArg___closed__5(void){
_start:
{
lean_object* v___x_864_; lean_object* v___x_865_; 
v___x_864_ = ((lean_object*)(lp_semantics_List_repr_x27___at___00PS_instReprUndone_repr_spec__0___redArg___closed__2));
v___x_865_ = lean_string_length(v___x_864_);
return v___x_865_;
}
}
static lean_object* _init_lp_semantics_List_repr_x27___at___00PS_instReprUndone_repr_spec__0___redArg___closed__6(void){
_start:
{
lean_object* v___x_866_; lean_object* v___x_867_; 
v___x_866_ = lean_obj_once(&lp_semantics_List_repr_x27___at___00PS_instReprUndone_repr_spec__0___redArg___closed__5, &lp_semantics_List_repr_x27___at___00PS_instReprUndone_repr_spec__0___redArg___closed__5_once, _init_lp_semantics_List_repr_x27___at___00PS_instReprUndone_repr_spec__0___redArg___closed__5);
v___x_867_ = lean_nat_to_int(v___x_866_);
return v___x_867_;
}
}
LEAN_EXPORT lean_object* lp_semantics_List_repr_x27___at___00PS_instReprUndone_repr_spec__0___redArg(lean_object* v_a_872_){
_start:
{
if (lean_obj_tag(v_a_872_) == 0)
{
lean_object* v___x_873_; 
v___x_873_ = ((lean_object*)(lp_semantics_List_repr_x27___at___00PS_instReprUndone_repr_spec__0___redArg___closed__1));
return v___x_873_;
}
else
{
lean_object* v___x_874_; lean_object* v___x_875_; lean_object* v___x_876_; lean_object* v___x_877_; lean_object* v___x_878_; lean_object* v___x_879_; lean_object* v___x_880_; lean_object* v___x_881_; lean_object* v___x_882_; 
v___x_874_ = ((lean_object*)(lp_semantics_List_repr_x27___at___00PS_instReprUndone_repr_spec__0___redArg___closed__3));
v___x_875_ = lp_semantics_Std_Format_joinSep___at___00List_repr_x27___at___00PS_instReprUndone_repr_spec__0_spec__0(v_a_872_, v___x_874_);
v___x_876_ = lean_obj_once(&lp_semantics_List_repr_x27___at___00PS_instReprUndone_repr_spec__0___redArg___closed__6, &lp_semantics_List_repr_x27___at___00PS_instReprUndone_repr_spec__0___redArg___closed__6_once, _init_lp_semantics_List_repr_x27___at___00PS_instReprUndone_repr_spec__0___redArg___closed__6);
v___x_877_ = ((lean_object*)(lp_semantics_List_repr_x27___at___00PS_instReprUndone_repr_spec__0___redArg___closed__7));
v___x_878_ = lean_alloc_ctor(5, 2, 0);
lean_ctor_set(v___x_878_, 0, v___x_877_);
lean_ctor_set(v___x_878_, 1, v___x_875_);
v___x_879_ = ((lean_object*)(lp_semantics_List_repr_x27___at___00PS_instReprUndone_repr_spec__0___redArg___closed__8));
v___x_880_ = lean_alloc_ctor(5, 2, 0);
lean_ctor_set(v___x_880_, 0, v___x_878_);
lean_ctor_set(v___x_880_, 1, v___x_879_);
v___x_881_ = lean_alloc_ctor(4, 2, 0);
lean_ctor_set(v___x_881_, 0, v___x_876_);
lean_ctor_set(v___x_881_, 1, v___x_880_);
v___x_882_ = l_Std_Format_fill(v___x_881_);
return v___x_882_;
}
}
}
LEAN_EXPORT lean_object* lp_semantics_PS_instReprUndone_repr___redArg(lean_object* v_x_898_){
_start:
{
lean_object* v_order_899_; lean_object* v_failed_900_; lean_object* v_left_901_; lean_object* v___x_902_; lean_object* v___x_903_; lean_object* v___x_904_; lean_object* v___x_905_; lean_object* v___x_906_; uint8_t v___x_907_; lean_object* v___x_908_; lean_object* v___x_909_; lean_object* v___x_910_; lean_object* v___x_911_; lean_object* v___x_912_; lean_object* v___x_913_; lean_object* v___x_914_; lean_object* v___x_915_; lean_object* v___x_916_; lean_object* v___x_917_; lean_object* v___x_918_; lean_object* v___x_919_; lean_object* v___x_920_; lean_object* v___x_921_; lean_object* v___x_922_; lean_object* v___x_923_; lean_object* v___x_924_; lean_object* v___x_925_; lean_object* v___x_926_; lean_object* v___x_927_; lean_object* v___x_928_; lean_object* v___x_929_; lean_object* v___x_930_; lean_object* v___x_931_; lean_object* v___x_932_; lean_object* v___x_933_; lean_object* v___x_934_; lean_object* v___x_935_; lean_object* v___x_936_; lean_object* v___x_937_; lean_object* v___x_938_; 
v_order_899_ = lean_ctor_get(v_x_898_, 0);
lean_inc(v_order_899_);
v_failed_900_ = lean_ctor_get(v_x_898_, 1);
lean_inc(v_failed_900_);
v_left_901_ = lean_ctor_get(v_x_898_, 2);
lean_inc(v_left_901_);
lean_dec_ref(v_x_898_);
v___x_902_ = ((lean_object*)(lp_semantics_PS_instReprCondition_repr___redArg___closed__5));
v___x_903_ = ((lean_object*)(lp_semantics_PS_instReprUndone_repr___redArg___closed__3));
v___x_904_ = lean_obj_once(&lp_semantics_PS_instReprStep_repr___redArg___closed__8, &lp_semantics_PS_instReprStep_repr___redArg___closed__8_once, _init_lp_semantics_PS_instReprStep_repr___redArg___closed__8);
v___x_905_ = lp_semantics_List_repr_x27___at___00PS_instReprUndone_repr_spec__0___redArg(v_order_899_);
v___x_906_ = lean_alloc_ctor(4, 2, 0);
lean_ctor_set(v___x_906_, 0, v___x_904_);
lean_ctor_set(v___x_906_, 1, v___x_905_);
v___x_907_ = 0;
v___x_908_ = lean_alloc_ctor(6, 1, 1);
lean_ctor_set(v___x_908_, 0, v___x_906_);
lean_ctor_set_uint8(v___x_908_, sizeof(void*)*1, v___x_907_);
v___x_909_ = lean_alloc_ctor(5, 2, 0);
lean_ctor_set(v___x_909_, 0, v___x_903_);
lean_ctor_set(v___x_909_, 1, v___x_908_);
v___x_910_ = ((lean_object*)(lp_semantics_PS_instReprCondition_repr___redArg___closed__9));
v___x_911_ = lean_alloc_ctor(5, 2, 0);
lean_ctor_set(v___x_911_, 0, v___x_909_);
lean_ctor_set(v___x_911_, 1, v___x_910_);
v___x_912_ = lean_box(1);
v___x_913_ = lean_alloc_ctor(5, 2, 0);
lean_ctor_set(v___x_913_, 0, v___x_911_);
lean_ctor_set(v___x_913_, 1, v___x_912_);
v___x_914_ = ((lean_object*)(lp_semantics_PS_instReprUndone_repr___redArg___closed__5));
v___x_915_ = lean_alloc_ctor(5, 2, 0);
lean_ctor_set(v___x_915_, 0, v___x_913_);
lean_ctor_set(v___x_915_, 1, v___x_914_);
v___x_916_ = lean_alloc_ctor(5, 2, 0);
lean_ctor_set(v___x_916_, 0, v___x_915_);
lean_ctor_set(v___x_916_, 1, v___x_902_);
v___x_917_ = lean_obj_once(&lp_semantics_PS_instReprStep_repr___redArg___closed__14, &lp_semantics_PS_instReprStep_repr___redArg___closed__14_once, _init_lp_semantics_PS_instReprStep_repr___redArg___closed__14);
v___x_918_ = lp_semantics_List_repr_x27___at___00PS_instReprUndone_repr_spec__0___redArg(v_failed_900_);
v___x_919_ = lean_alloc_ctor(4, 2, 0);
lean_ctor_set(v___x_919_, 0, v___x_917_);
lean_ctor_set(v___x_919_, 1, v___x_918_);
v___x_920_ = lean_alloc_ctor(6, 1, 1);
lean_ctor_set(v___x_920_, 0, v___x_919_);
lean_ctor_set_uint8(v___x_920_, sizeof(void*)*1, v___x_907_);
v___x_921_ = lean_alloc_ctor(5, 2, 0);
lean_ctor_set(v___x_921_, 0, v___x_916_);
lean_ctor_set(v___x_921_, 1, v___x_920_);
v___x_922_ = lean_alloc_ctor(5, 2, 0);
lean_ctor_set(v___x_922_, 0, v___x_921_);
lean_ctor_set(v___x_922_, 1, v___x_910_);
v___x_923_ = lean_alloc_ctor(5, 2, 0);
lean_ctor_set(v___x_923_, 0, v___x_922_);
lean_ctor_set(v___x_923_, 1, v___x_912_);
v___x_924_ = ((lean_object*)(lp_semantics_PS_instReprUndone_repr___redArg___closed__7));
v___x_925_ = lean_alloc_ctor(5, 2, 0);
lean_ctor_set(v___x_925_, 0, v___x_923_);
lean_ctor_set(v___x_925_, 1, v___x_924_);
v___x_926_ = lean_alloc_ctor(5, 2, 0);
lean_ctor_set(v___x_926_, 0, v___x_925_);
lean_ctor_set(v___x_926_, 1, v___x_902_);
v___x_927_ = lean_obj_once(&lp_semantics_PS_instReprCondition_repr___redArg___closed__7, &lp_semantics_PS_instReprCondition_repr___redArg___closed__7_once, _init_lp_semantics_PS_instReprCondition_repr___redArg___closed__7);
v___x_928_ = lp_semantics_List_repr_x27___at___00PS_instReprUndone_repr_spec__0___redArg(v_left_901_);
v___x_929_ = lean_alloc_ctor(4, 2, 0);
lean_ctor_set(v___x_929_, 0, v___x_927_);
lean_ctor_set(v___x_929_, 1, v___x_928_);
v___x_930_ = lean_alloc_ctor(6, 1, 1);
lean_ctor_set(v___x_930_, 0, v___x_929_);
lean_ctor_set_uint8(v___x_930_, sizeof(void*)*1, v___x_907_);
v___x_931_ = lean_alloc_ctor(5, 2, 0);
lean_ctor_set(v___x_931_, 0, v___x_926_);
lean_ctor_set(v___x_931_, 1, v___x_930_);
v___x_932_ = lean_obj_once(&lp_semantics_PS_instReprCondition_repr___redArg___closed__14, &lp_semantics_PS_instReprCondition_repr___redArg___closed__14_once, _init_lp_semantics_PS_instReprCondition_repr___redArg___closed__14);
v___x_933_ = ((lean_object*)(lp_semantics_PS_instReprCondition_repr___redArg___closed__15));
v___x_934_ = lean_alloc_ctor(5, 2, 0);
lean_ctor_set(v___x_934_, 0, v___x_933_);
lean_ctor_set(v___x_934_, 1, v___x_931_);
v___x_935_ = ((lean_object*)(lp_semantics_PS_instReprCondition_repr___redArg___closed__16));
v___x_936_ = lean_alloc_ctor(5, 2, 0);
lean_ctor_set(v___x_936_, 0, v___x_934_);
lean_ctor_set(v___x_936_, 1, v___x_935_);
v___x_937_ = lean_alloc_ctor(4, 2, 0);
lean_ctor_set(v___x_937_, 0, v___x_932_);
lean_ctor_set(v___x_937_, 1, v___x_936_);
v___x_938_ = lean_alloc_ctor(6, 1, 1);
lean_ctor_set(v___x_938_, 0, v___x_937_);
lean_ctor_set_uint8(v___x_938_, sizeof(void*)*1, v___x_907_);
return v___x_938_;
}
}
LEAN_EXPORT lean_object* lp_semantics_PS_instReprUndone_repr(lean_object* v_x_939_, lean_object* v_prec_940_){
_start:
{
lean_object* v___x_941_; 
v___x_941_ = lp_semantics_PS_instReprUndone_repr___redArg(v_x_939_);
return v___x_941_;
}
}
LEAN_EXPORT lean_object* lp_semantics_PS_instReprUndone_repr___boxed(lean_object* v_x_942_, lean_object* v_prec_943_){
_start:
{
lean_object* v_res_944_; 
v_res_944_ = lp_semantics_PS_instReprUndone_repr(v_x_942_, v_prec_943_);
lean_dec(v_prec_943_);
return v_res_944_;
}
}
LEAN_EXPORT lean_object* lp_semantics_List_repr_x27___at___00PS_instReprUndone_repr_spec__0(lean_object* v_a_945_, lean_object* v_n_946_){
_start:
{
lean_object* v___x_947_; 
v___x_947_ = lp_semantics_List_repr_x27___at___00PS_instReprUndone_repr_spec__0___redArg(v_a_945_);
return v___x_947_;
}
}
LEAN_EXPORT lean_object* lp_semantics_List_repr_x27___at___00PS_instReprUndone_repr_spec__0___boxed(lean_object* v_a_948_, lean_object* v_n_949_){
_start:
{
lean_object* v_res_950_; 
v_res_950_ = lp_semantics_List_repr_x27___at___00PS_instReprUndone_repr_spec__0(v_a_948_, v_n_949_);
lean_dec(v_n_949_);
return v_res_950_;
}
}
LEAN_EXPORT lean_object* lp_semantics_List_filterTR_loop___at___00PS_undo_spec__0(lean_object* v_n_953_, uint8_t v___x_954_, uint8_t v___x_955_, lean_object* v_a_956_, lean_object* v_a_957_){
_start:
{
if (lean_obj_tag(v_a_956_) == 0)
{
lean_object* v___x_958_; 
v___x_958_ = l_List_reverse___redArg(v_a_957_);
return v___x_958_;
}
else
{
lean_object* v_head_959_; lean_object* v_tail_960_; lean_object* v___x_962_; uint8_t v_isShared_963_; uint8_t v_isSharedCheck_972_; 
v_head_959_ = lean_ctor_get(v_a_956_, 0);
v_tail_960_ = lean_ctor_get(v_a_956_, 1);
v_isSharedCheck_972_ = !lean_is_exclusive(v_a_956_);
if (v_isSharedCheck_972_ == 0)
{
v___x_962_ = v_a_956_;
v_isShared_963_ = v_isSharedCheck_972_;
goto v_resetjp_961_;
}
else
{
lean_inc(v_tail_960_);
lean_inc(v_head_959_);
lean_dec(v_a_956_);
v___x_962_ = lean_box(0);
v_isShared_963_ = v_isSharedCheck_972_;
goto v_resetjp_961_;
}
v_resetjp_961_:
{
uint8_t v___y_965_; uint8_t v___x_971_; 
v___x_971_ = lean_nat_dec_eq(v_head_959_, v_n_953_);
if (v___x_971_ == 0)
{
v___y_965_ = v___x_954_;
goto v___jp_964_;
}
else
{
v___y_965_ = v___x_955_;
goto v___jp_964_;
}
v___jp_964_:
{
if (v___y_965_ == 0)
{
lean_del_object(v___x_962_);
lean_dec(v_head_959_);
v_a_956_ = v_tail_960_;
goto _start;
}
else
{
lean_object* v___x_968_; 
if (v_isShared_963_ == 0)
{
lean_ctor_set(v___x_962_, 1, v_a_957_);
v___x_968_ = v___x_962_;
goto v_reusejp_967_;
}
else
{
lean_object* v_reuseFailAlloc_970_; 
v_reuseFailAlloc_970_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v_reuseFailAlloc_970_, 0, v_head_959_);
lean_ctor_set(v_reuseFailAlloc_970_, 1, v_a_957_);
v___x_968_ = v_reuseFailAlloc_970_;
goto v_reusejp_967_;
}
v_reusejp_967_:
{
v_a_956_ = v_tail_960_;
v_a_957_ = v___x_968_;
goto _start;
}
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_semantics_List_filterTR_loop___at___00PS_undo_spec__0___boxed(lean_object* v_n_973_, lean_object* v___x_974_, lean_object* v___x_975_, lean_object* v_a_976_, lean_object* v_a_977_){
_start:
{
uint8_t v___x_218__boxed_978_; uint8_t v___x_219__boxed_979_; lean_object* v_res_980_; 
v___x_218__boxed_978_ = lean_unbox(v___x_974_);
v___x_219__boxed_979_ = lean_unbox(v___x_975_);
v_res_980_ = lp_semantics_List_filterTR_loop___at___00PS_undo_spec__0(v_n_973_, v___x_218__boxed_978_, v___x_219__boxed_979_, v_a_976_, v_a_977_);
lean_dec(v_n_973_);
return v_res_980_;
}
}
LEAN_EXPORT lean_object* lp_semantics_List_filterTR_loop___at___00PS_undo_spec__1(lean_object* v_n_981_, uint8_t v___x_982_, lean_object* v_a_983_, lean_object* v_a_984_){
_start:
{
if (lean_obj_tag(v_a_983_) == 0)
{
lean_object* v___x_985_; 
v___x_985_ = l_List_reverse___redArg(v_a_984_);
return v___x_985_;
}
else
{
lean_object* v_head_986_; lean_object* v_tail_987_; lean_object* v___x_989_; uint8_t v_isShared_990_; uint8_t v_isSharedCheck_998_; 
v_head_986_ = lean_ctor_get(v_a_983_, 0);
v_tail_987_ = lean_ctor_get(v_a_983_, 1);
v_isSharedCheck_998_ = !lean_is_exclusive(v_a_983_);
if (v_isSharedCheck_998_ == 0)
{
v___x_989_ = v_a_983_;
v_isShared_990_ = v_isSharedCheck_998_;
goto v_resetjp_988_;
}
else
{
lean_inc(v_tail_987_);
lean_inc(v_head_986_);
lean_dec(v_a_983_);
v___x_989_ = lean_box(0);
v_isShared_990_ = v_isSharedCheck_998_;
goto v_resetjp_988_;
}
v_resetjp_988_:
{
uint8_t v___x_991_; 
v___x_991_ = lean_nat_dec_eq(v_head_986_, v_n_981_);
if (v___x_991_ == 0)
{
if (v___x_982_ == 0)
{
lean_del_object(v___x_989_);
lean_dec(v_head_986_);
v_a_983_ = v_tail_987_;
goto _start;
}
else
{
lean_object* v___x_994_; 
if (v_isShared_990_ == 0)
{
lean_ctor_set(v___x_989_, 1, v_a_984_);
v___x_994_ = v___x_989_;
goto v_reusejp_993_;
}
else
{
lean_object* v_reuseFailAlloc_996_; 
v_reuseFailAlloc_996_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v_reuseFailAlloc_996_, 0, v_head_986_);
lean_ctor_set(v_reuseFailAlloc_996_, 1, v_a_984_);
v___x_994_ = v_reuseFailAlloc_996_;
goto v_reusejp_993_;
}
v_reusejp_993_:
{
v_a_983_ = v_tail_987_;
v_a_984_ = v___x_994_;
goto _start;
}
}
}
else
{
lean_del_object(v___x_989_);
lean_dec(v_head_986_);
v_a_983_ = v_tail_987_;
goto _start;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_semantics_List_filterTR_loop___at___00PS_undo_spec__1___boxed(lean_object* v_n_999_, lean_object* v___x_1000_, lean_object* v_a_1001_, lean_object* v_a_1002_){
_start:
{
uint8_t v___x_263__boxed_1003_; lean_object* v_res_1004_; 
v___x_263__boxed_1003_ = lean_unbox(v___x_1000_);
v_res_1004_ = lp_semantics_List_filterTR_loop___at___00PS_undo_spec__1(v_n_999_, v___x_263__boxed_1003_, v_a_1001_, v_a_1002_);
lean_dec(v_n_999_);
return v_res_1004_;
}
}
LEAN_EXPORT lean_object* lp_semantics_PS_undo(lean_object* v_p_1005_, lean_object* v_done_1006_, lean_object* v_fails_1007_, lean_object* v_x_1008_, lean_object* v_x_1009_){
_start:
{
lean_object* v_zero_1010_; uint8_t v_isZero_1011_; 
v_zero_1010_ = lean_unsigned_to_nat(0u);
v_isZero_1011_ = lean_nat_dec_eq(v_x_1008_, v_zero_1010_);
if (v_isZero_1011_ == 1)
{
lean_object* v___x_1012_; lean_object* v___x_1013_; 
lean_dec(v_x_1008_);
lean_dec_ref(v_fails_1007_);
lean_dec(v_done_1006_);
v___x_1012_ = lean_box(0);
v___x_1013_ = lean_alloc_ctor(0, 3, 0);
lean_ctor_set(v___x_1013_, 0, v___x_1012_);
lean_ctor_set(v___x_1013_, 1, v___x_1012_);
lean_ctor_set(v___x_1013_, 2, v_x_1009_);
return v___x_1013_;
}
else
{
lean_object* v_one_1014_; lean_object* v_n_1015_; uint8_t v___x_1016_; 
v_one_1014_ = lean_unsigned_to_nat(1u);
v_n_1015_ = lean_nat_sub(v_x_1008_, v_one_1014_);
lean_dec(v_x_1008_);
v___x_1016_ = l_List_elem___at___00Lean_Meta_Occurrences_contains_spec__0(v_n_1015_, v_x_1009_);
if (v___x_1016_ == 0)
{
v_x_1008_ = v_n_1015_;
goto _start;
}
else
{
lean_object* v___x_1018_; uint8_t v___x_1019_; 
lean_inc_ref(v_fails_1007_);
lean_inc(v_n_1015_);
v___x_1018_ = lean_apply_1(v_fails_1007_, v_n_1015_);
v___x_1019_ = lean_unbox(v___x_1018_);
if (v___x_1019_ == 0)
{
lean_object* v___x_1020_; uint8_t v___x_1021_; lean_object* v___x_1022_; lean_object* v___x_1023_; lean_object* v___x_1024_; lean_object* v_rest_1025_; lean_object* v_order_1026_; lean_object* v_failed_1027_; lean_object* v_left_1028_; lean_object* v___x_1030_; uint8_t v_isShared_1031_; uint8_t v_isSharedCheck_1036_; 
v___x_1020_ = lean_box(0);
v___x_1021_ = lean_unbox(v___x_1018_);
v___x_1022_ = lp_semantics_List_filterTR_loop___at___00PS_undo_spec__0(v_n_1015_, v___x_1016_, v___x_1021_, v_x_1009_, v___x_1020_);
lean_inc_n(v_n_1015_, 2);
lean_inc(v_done_1006_);
v___x_1023_ = lp_semantics_PS_broughtBack(v_p_1005_, v_done_1006_, v_n_1015_);
v___x_1024_ = l_List_appendTR___redArg(v___x_1022_, v___x_1023_);
v_rest_1025_ = lp_semantics_PS_undo(v_p_1005_, v_done_1006_, v_fails_1007_, v_n_1015_, v___x_1024_);
v_order_1026_ = lean_ctor_get(v_rest_1025_, 0);
v_failed_1027_ = lean_ctor_get(v_rest_1025_, 1);
v_left_1028_ = lean_ctor_get(v_rest_1025_, 2);
v_isSharedCheck_1036_ = !lean_is_exclusive(v_rest_1025_);
if (v_isSharedCheck_1036_ == 0)
{
v___x_1030_ = v_rest_1025_;
v_isShared_1031_ = v_isSharedCheck_1036_;
goto v_resetjp_1029_;
}
else
{
lean_inc(v_left_1028_);
lean_inc(v_failed_1027_);
lean_inc(v_order_1026_);
lean_dec(v_rest_1025_);
v___x_1030_ = lean_box(0);
v_isShared_1031_ = v_isSharedCheck_1036_;
goto v_resetjp_1029_;
}
v_resetjp_1029_:
{
lean_object* v___x_1032_; lean_object* v___x_1034_; 
v___x_1032_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_1032_, 0, v_n_1015_);
lean_ctor_set(v___x_1032_, 1, v_order_1026_);
if (v_isShared_1031_ == 0)
{
lean_ctor_set(v___x_1030_, 0, v___x_1032_);
v___x_1034_ = v___x_1030_;
goto v_reusejp_1033_;
}
else
{
lean_object* v_reuseFailAlloc_1035_; 
v_reuseFailAlloc_1035_ = lean_alloc_ctor(0, 3, 0);
lean_ctor_set(v_reuseFailAlloc_1035_, 0, v___x_1032_);
lean_ctor_set(v_reuseFailAlloc_1035_, 1, v_failed_1027_);
lean_ctor_set(v_reuseFailAlloc_1035_, 2, v_left_1028_);
v___x_1034_ = v_reuseFailAlloc_1035_;
goto v_reusejp_1033_;
}
v_reusejp_1033_:
{
return v___x_1034_;
}
}
}
else
{
lean_object* v___x_1037_; uint8_t v___x_1038_; lean_object* v___x_1039_; lean_object* v_rest_1040_; lean_object* v_order_1041_; lean_object* v_failed_1042_; lean_object* v_left_1043_; lean_object* v___x_1045_; uint8_t v_isShared_1046_; uint8_t v_isSharedCheck_1051_; 
v___x_1037_ = lean_box(0);
v___x_1038_ = lean_unbox(v___x_1018_);
v___x_1039_ = lp_semantics_List_filterTR_loop___at___00PS_undo_spec__1(v_n_1015_, v___x_1038_, v_x_1009_, v___x_1037_);
lean_inc(v_n_1015_);
v_rest_1040_ = lp_semantics_PS_undo(v_p_1005_, v_done_1006_, v_fails_1007_, v_n_1015_, v___x_1039_);
v_order_1041_ = lean_ctor_get(v_rest_1040_, 0);
v_failed_1042_ = lean_ctor_get(v_rest_1040_, 1);
v_left_1043_ = lean_ctor_get(v_rest_1040_, 2);
v_isSharedCheck_1051_ = !lean_is_exclusive(v_rest_1040_);
if (v_isSharedCheck_1051_ == 0)
{
v___x_1045_ = v_rest_1040_;
v_isShared_1046_ = v_isSharedCheck_1051_;
goto v_resetjp_1044_;
}
else
{
lean_inc(v_left_1043_);
lean_inc(v_failed_1042_);
lean_inc(v_order_1041_);
lean_dec(v_rest_1040_);
v___x_1045_ = lean_box(0);
v_isShared_1046_ = v_isSharedCheck_1051_;
goto v_resetjp_1044_;
}
v_resetjp_1044_:
{
lean_object* v___x_1047_; lean_object* v___x_1049_; 
v___x_1047_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_1047_, 0, v_n_1015_);
lean_ctor_set(v___x_1047_, 1, v_failed_1042_);
if (v_isShared_1046_ == 0)
{
lean_ctor_set(v___x_1045_, 1, v___x_1047_);
v___x_1049_ = v___x_1045_;
goto v_reusejp_1048_;
}
else
{
lean_object* v_reuseFailAlloc_1050_; 
v_reuseFailAlloc_1050_ = lean_alloc_ctor(0, 3, 0);
lean_ctor_set(v_reuseFailAlloc_1050_, 0, v_order_1041_);
lean_ctor_set(v_reuseFailAlloc_1050_, 1, v___x_1047_);
lean_ctor_set(v_reuseFailAlloc_1050_, 2, v_left_1043_);
v___x_1049_ = v_reuseFailAlloc_1050_;
goto v_reusejp_1048_;
}
v_reusejp_1048_:
{
return v___x_1049_;
}
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_semantics_PS_undo___boxed(lean_object* v_p_1052_, lean_object* v_done_1053_, lean_object* v_fails_1054_, lean_object* v_x_1055_, lean_object* v_x_1056_){
_start:
{
lean_object* v_res_1057_; 
v_res_1057_ = lp_semantics_PS_undo(v_p_1052_, v_done_1053_, v_fails_1054_, v_x_1055_, v_x_1056_);
lean_dec(v_p_1052_);
return v_res_1057_;
}
}
LEAN_EXPORT lean_object* lp_semantics_PS_Ending_ctorIdx___impl(lean_object* v_x_1058_){
_start:
{
lean_object* v___x_1059_; 
v___x_1059_ = lean_obj_tag_nat(v_x_1058_);
return v___x_1059_;
}
}
LEAN_EXPORT lean_object* lp_semantics_PS_Ending_ctorIdx___impl___boxed(lean_object* v_x_1060_){
_start:
{
lean_object* v_res_1061_; 
v_res_1061_ = lp_semantics_PS_Ending_ctorIdx___impl(v_x_1060_);
lean_dec_ref(v_x_1060_);
return v_res_1061_;
}
}
LEAN_EXPORT lean_object* lp_semantics_PS_Ending_ctorElim___redArg(lean_object* v_t_1062_, lean_object* v_k_1063_){
_start:
{
if (lean_obj_tag(v_t_1062_) == 0)
{
lean_object* v_all_1064_; lean_object* v___x_1065_; 
v_all_1064_ = lean_ctor_get(v_t_1062_, 0);
lean_inc_ref(v_all_1064_);
lean_dec_ref_known(v_t_1062_, 1);
v___x_1065_ = lean_apply_1(v_k_1063_, v_all_1064_);
return v___x_1065_;
}
else
{
lean_object* v_inPlace_1066_; lean_object* v___x_1067_; 
v_inPlace_1066_ = lean_ctor_get(v_t_1062_, 0);
lean_inc(v_inPlace_1066_);
lean_dec_ref_known(v_t_1062_, 1);
v___x_1067_ = lean_apply_1(v_k_1063_, v_inPlace_1066_);
return v___x_1067_;
}
}
}
LEAN_EXPORT lean_object* lp_semantics_PS_Ending_ctorElim(lean_object* v_motive_1068_, lean_object* v_ctorIdx_1069_, lean_object* v_t_1070_, lean_object* v_h_1071_, lean_object* v_k_1072_){
_start:
{
lean_object* v___x_1073_; 
v___x_1073_ = lp_semantics_PS_Ending_ctorElim___redArg(v_t_1070_, v_k_1072_);
return v___x_1073_;
}
}
LEAN_EXPORT lean_object* lp_semantics_PS_Ending_ctorElim___boxed(lean_object* v_motive_1074_, lean_object* v_ctorIdx_1075_, lean_object* v_t_1076_, lean_object* v_h_1077_, lean_object* v_k_1078_){
_start:
{
lean_object* v_res_1079_; 
v_res_1079_ = lp_semantics_PS_Ending_ctorElim(v_motive_1074_, v_ctorIdx_1075_, v_t_1076_, v_h_1077_, v_k_1078_);
lean_dec(v_ctorIdx_1075_);
return v_res_1079_;
}
}
LEAN_EXPORT lean_object* lp_semantics_PS_Ending_undone_elim___redArg(lean_object* v_t_1080_, lean_object* v_undone_1081_){
_start:
{
lean_object* v___x_1082_; 
v___x_1082_ = lp_semantics_PS_Ending_ctorElim___redArg(v_t_1080_, v_undone_1081_);
return v___x_1082_;
}
}
LEAN_EXPORT lean_object* lp_semantics_PS_Ending_undone_elim(lean_object* v_motive_1083_, lean_object* v_t_1084_, lean_object* v_h_1085_, lean_object* v_undone_1086_){
_start:
{
lean_object* v___x_1087_; 
v___x_1087_ = lp_semantics_PS_Ending_ctorElim___redArg(v_t_1084_, v_undone_1086_);
return v___x_1087_;
}
}
LEAN_EXPORT lean_object* lp_semantics_PS_Ending_recorded_elim___redArg(lean_object* v_t_1088_, lean_object* v_recorded_1089_){
_start:
{
lean_object* v___x_1090_; 
v___x_1090_ = lp_semantics_PS_Ending_ctorElim___redArg(v_t_1088_, v_recorded_1089_);
return v___x_1090_;
}
}
LEAN_EXPORT lean_object* lp_semantics_PS_Ending_recorded_elim(lean_object* v_motive_1091_, lean_object* v_t_1092_, lean_object* v_h_1093_, lean_object* v_recorded_1094_){
_start:
{
lean_object* v___x_1095_; 
v___x_1095_ = lp_semantics_PS_Ending_ctorElim___redArg(v_t_1092_, v_recorded_1094_);
return v___x_1095_;
}
}
LEAN_EXPORT uint8_t lp_semantics_PS_instDecidableEqEnding_decEq(lean_object* v_x_1096_, lean_object* v_x_1097_){
_start:
{
if (lean_obj_tag(v_x_1096_) == 0)
{
if (lean_obj_tag(v_x_1097_) == 0)
{
lean_object* v_all_1098_; lean_object* v_all_1099_; uint8_t v___x_1100_; 
v_all_1098_ = lean_ctor_get(v_x_1096_, 0);
lean_inc_ref(v_all_1098_);
lean_dec_ref_known(v_x_1096_, 1);
v_all_1099_ = lean_ctor_get(v_x_1097_, 0);
lean_inc_ref(v_all_1099_);
lean_dec_ref_known(v_x_1097_, 1);
v___x_1100_ = lp_semantics_PS_instDecidableEqUndone_decEq(v_all_1098_, v_all_1099_);
return v___x_1100_;
}
else
{
uint8_t v___x_1101_; 
lean_dec_ref_known(v_x_1097_, 1);
lean_dec_ref_known(v_x_1096_, 1);
v___x_1101_ = 0;
return v___x_1101_;
}
}
else
{
if (lean_obj_tag(v_x_1097_) == 0)
{
uint8_t v___x_1102_; 
lean_dec_ref_known(v_x_1097_, 1);
lean_dec_ref_known(v_x_1096_, 1);
v___x_1102_ = 0;
return v___x_1102_;
}
else
{
lean_object* v_inPlace_1103_; lean_object* v_inPlace_1104_; lean_object* v___x_1105_; uint8_t v___x_1106_; 
v_inPlace_1103_ = lean_ctor_get(v_x_1096_, 0);
lean_inc(v_inPlace_1103_);
lean_dec_ref_known(v_x_1096_, 1);
v_inPlace_1104_ = lean_ctor_get(v_x_1097_, 0);
lean_inc(v_inPlace_1104_);
lean_dec_ref_known(v_x_1097_, 1);
v___x_1105_ = lean_alloc_closure((void*)(l_instDecidableEqNat___boxed), 2, 0);
v___x_1106_ = l_instDecidableEqList___redArg(v___x_1105_, v_inPlace_1103_, v_inPlace_1104_);
return v___x_1106_;
}
}
}
}
LEAN_EXPORT lean_object* lp_semantics_PS_instDecidableEqEnding_decEq___boxed(lean_object* v_x_1107_, lean_object* v_x_1108_){
_start:
{
uint8_t v_res_1109_; lean_object* v_r_1110_; 
v_res_1109_ = lp_semantics_PS_instDecidableEqEnding_decEq(v_x_1107_, v_x_1108_);
v_r_1110_ = lean_box(v_res_1109_);
return v_r_1110_;
}
}
LEAN_EXPORT uint8_t lp_semantics_PS_instDecidableEqEnding(lean_object* v_x_1111_, lean_object* v_x_1112_){
_start:
{
uint8_t v___x_1113_; 
v___x_1113_ = lp_semantics_PS_instDecidableEqEnding_decEq(v_x_1111_, v_x_1112_);
return v___x_1113_;
}
}
LEAN_EXPORT lean_object* lp_semantics_PS_instDecidableEqEnding___boxed(lean_object* v_x_1114_, lean_object* v_x_1115_){
_start:
{
uint8_t v_res_1116_; lean_object* v_r_1117_; 
v_res_1116_ = lp_semantics_PS_instDecidableEqEnding(v_x_1114_, v_x_1115_);
v_r_1117_ = lean_box(v_res_1116_);
return v_r_1117_;
}
}
LEAN_EXPORT lean_object* lp_semantics_PS_instReprEnding_repr(lean_object* v_x_1130_, lean_object* v_prec_1131_){
_start:
{
if (lean_obj_tag(v_x_1130_) == 0)
{
lean_object* v_all_1132_; lean_object* v___y_1134_; lean_object* v___x_1142_; uint8_t v___x_1143_; 
v_all_1132_ = lean_ctor_get(v_x_1130_, 0);
lean_inc_ref(v_all_1132_);
lean_dec_ref_known(v_x_1130_, 1);
v___x_1142_ = lean_unsigned_to_nat(1024u);
v___x_1143_ = lean_nat_dec_le(v___x_1142_, v_prec_1131_);
if (v___x_1143_ == 0)
{
lean_object* v___x_1144_; 
v___x_1144_ = lean_obj_once(&lp_semantics_PS_instReprEffect_repr___closed__4, &lp_semantics_PS_instReprEffect_repr___closed__4_once, _init_lp_semantics_PS_instReprEffect_repr___closed__4);
v___y_1134_ = v___x_1144_;
goto v___jp_1133_;
}
else
{
lean_object* v___x_1145_; 
v___x_1145_ = lean_obj_once(&lp_semantics_PS_instReprEffect_repr___closed__5, &lp_semantics_PS_instReprEffect_repr___closed__5_once, _init_lp_semantics_PS_instReprEffect_repr___closed__5);
v___y_1134_ = v___x_1145_;
goto v___jp_1133_;
}
v___jp_1133_:
{
lean_object* v___x_1135_; lean_object* v___x_1136_; lean_object* v___x_1137_; lean_object* v___x_1138_; uint8_t v___x_1139_; lean_object* v___x_1140_; lean_object* v___x_1141_; 
v___x_1135_ = ((lean_object*)(lp_semantics_PS_instReprEnding_repr___closed__2));
v___x_1136_ = lp_semantics_PS_instReprUndone_repr___redArg(v_all_1132_);
v___x_1137_ = lean_alloc_ctor(5, 2, 0);
lean_ctor_set(v___x_1137_, 0, v___x_1135_);
lean_ctor_set(v___x_1137_, 1, v___x_1136_);
lean_inc(v___y_1134_);
v___x_1138_ = lean_alloc_ctor(4, 2, 0);
lean_ctor_set(v___x_1138_, 0, v___y_1134_);
lean_ctor_set(v___x_1138_, 1, v___x_1137_);
v___x_1139_ = 0;
v___x_1140_ = lean_alloc_ctor(6, 1, 1);
lean_ctor_set(v___x_1140_, 0, v___x_1138_);
lean_ctor_set_uint8(v___x_1140_, sizeof(void*)*1, v___x_1139_);
v___x_1141_ = l_Repr_addAppParen(v___x_1140_, v_prec_1131_);
return v___x_1141_;
}
}
else
{
lean_object* v_inPlace_1146_; lean_object* v___y_1148_; lean_object* v___x_1156_; uint8_t v___x_1157_; 
v_inPlace_1146_ = lean_ctor_get(v_x_1130_, 0);
lean_inc(v_inPlace_1146_);
lean_dec_ref_known(v_x_1130_, 1);
v___x_1156_ = lean_unsigned_to_nat(1024u);
v___x_1157_ = lean_nat_dec_le(v___x_1156_, v_prec_1131_);
if (v___x_1157_ == 0)
{
lean_object* v___x_1158_; 
v___x_1158_ = lean_obj_once(&lp_semantics_PS_instReprEffect_repr___closed__4, &lp_semantics_PS_instReprEffect_repr___closed__4_once, _init_lp_semantics_PS_instReprEffect_repr___closed__4);
v___y_1148_ = v___x_1158_;
goto v___jp_1147_;
}
else
{
lean_object* v___x_1159_; 
v___x_1159_ = lean_obj_once(&lp_semantics_PS_instReprEffect_repr___closed__5, &lp_semantics_PS_instReprEffect_repr___closed__5_once, _init_lp_semantics_PS_instReprEffect_repr___closed__5);
v___y_1148_ = v___x_1159_;
goto v___jp_1147_;
}
v___jp_1147_:
{
lean_object* v___x_1149_; lean_object* v___x_1150_; lean_object* v___x_1151_; lean_object* v___x_1152_; uint8_t v___x_1153_; lean_object* v___x_1154_; lean_object* v___x_1155_; 
v___x_1149_ = ((lean_object*)(lp_semantics_PS_instReprEnding_repr___closed__5));
v___x_1150_ = lp_semantics_List_repr_x27___at___00PS_instReprUndone_repr_spec__0___redArg(v_inPlace_1146_);
v___x_1151_ = lean_alloc_ctor(5, 2, 0);
lean_ctor_set(v___x_1151_, 0, v___x_1149_);
lean_ctor_set(v___x_1151_, 1, v___x_1150_);
lean_inc(v___y_1148_);
v___x_1152_ = lean_alloc_ctor(4, 2, 0);
lean_ctor_set(v___x_1152_, 0, v___y_1148_);
lean_ctor_set(v___x_1152_, 1, v___x_1151_);
v___x_1153_ = 0;
v___x_1154_ = lean_alloc_ctor(6, 1, 1);
lean_ctor_set(v___x_1154_, 0, v___x_1152_);
lean_ctor_set_uint8(v___x_1154_, sizeof(void*)*1, v___x_1153_);
v___x_1155_ = l_Repr_addAppParen(v___x_1154_, v_prec_1131_);
return v___x_1155_;
}
}
}
}
LEAN_EXPORT lean_object* lp_semantics_PS_instReprEnding_repr___boxed(lean_object* v_x_1160_, lean_object* v_prec_1161_){
_start:
{
lean_object* v_res_1162_; 
v_res_1162_ = lp_semantics_PS_instReprEnding_repr(v_x_1160_, v_prec_1161_);
lean_dec(v_prec_1161_);
return v_res_1162_;
}
}
LEAN_EXPORT uint8_t lp_semantics_List_any___at___00PS_ending_spec__0(lean_object* v_p_1166_, lean_object* v_x_1167_){
_start:
{
if (lean_obj_tag(v_x_1167_) == 0)
{
uint8_t v___x_1168_; 
v___x_1168_ = 0;
return v___x_1168_;
}
else
{
lean_object* v_head_1169_; lean_object* v_tail_1170_; lean_object* v___f_1171_; uint8_t v___x_1172_; 
v_head_1169_ = lean_ctor_get(v_x_1167_, 0);
lean_inc(v_head_1169_);
v_tail_1170_ = lean_ctor_get(v_x_1167_, 1);
lean_inc(v_tail_1170_);
lean_dec_ref_known(v_x_1167_, 2);
v___f_1171_ = ((lean_object*)(lp_semantics_List_any___at___00PS_ending_spec__0___closed__0));
v___x_1172_ = lp_semantics_PS_at_x3f(v_p_1166_, v_head_1169_, v___f_1171_);
if (v___x_1172_ == 0)
{
v_x_1167_ = v_tail_1170_;
goto _start;
}
else
{
lean_dec(v_tail_1170_);
return v___x_1172_;
}
}
}
}
LEAN_EXPORT lean_object* lp_semantics_List_any___at___00PS_ending_spec__0___boxed(lean_object* v_p_1174_, lean_object* v_x_1175_){
_start:
{
uint8_t v_res_1176_; lean_object* v_r_1177_; 
v_res_1176_ = lp_semantics_List_any___at___00PS_ending_spec__0(v_p_1174_, v_x_1175_);
lean_dec(v_p_1174_);
v_r_1177_ = lean_box(v_res_1176_);
return v_r_1177_;
}
}
LEAN_EXPORT lean_object* lp_semantics_PS_ending(lean_object* v_p_1178_, lean_object* v_done_1179_, lean_object* v_fails_1180_){
_start:
{
uint8_t v___x_1181_; 
lean_inc(v_done_1179_);
v___x_1181_ = lp_semantics_List_any___at___00PS_ending_spec__0(v_p_1178_, v_done_1179_);
if (v___x_1181_ == 0)
{
lean_object* v___x_1182_; lean_object* v___x_1183_; lean_object* v___x_1184_; lean_object* v___x_1185_; 
v___x_1182_ = l_List_lengthTR___redArg(v_p_1178_);
lean_inc(v_done_1179_);
v___x_1183_ = lp_semantics_PS_inPlace(v_p_1178_, v_done_1179_);
v___x_1184_ = lp_semantics_PS_undo(v_p_1178_, v_done_1179_, v_fails_1180_, v___x_1182_, v___x_1183_);
v___x_1185_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_1185_, 0, v___x_1184_);
return v___x_1185_;
}
else
{
lean_object* v___x_1186_; lean_object* v___x_1187_; 
lean_dec_ref(v_fails_1180_);
v___x_1186_ = lp_semantics_PS_inPlace(v_p_1178_, v_done_1179_);
v___x_1187_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_1187_, 0, v___x_1186_);
return v___x_1187_;
}
}
}
LEAN_EXPORT lean_object* lp_semantics_PS_ending___boxed(lean_object* v_p_1188_, lean_object* v_done_1189_, lean_object* v_fails_1190_){
_start:
{
lean_object* v_res_1191_; 
v_res_1191_ = lp_semantics_PS_ending(v_p_1188_, v_done_1189_, v_fails_1190_);
lean_dec(v_p_1188_);
return v_res_1191_;
}
}
LEAN_EXPORT lean_object* lp_semantics___private_Process_0__PS_inPlace_match__1_splitter___redArg(lean_object* v_x_1192_, lean_object* v_h__1_1193_, lean_object* v_h__2_1194_){
_start:
{
if (lean_obj_tag(v_x_1192_) == 0)
{
lean_object* v___x_1195_; lean_object* v___x_1196_; 
lean_dec(v_h__2_1194_);
v___x_1195_ = lean_box(0);
v___x_1196_ = lean_apply_1(v_h__1_1193_, v___x_1195_);
return v___x_1196_;
}
else
{
lean_object* v_head_1197_; lean_object* v_tail_1198_; lean_object* v___x_1199_; 
lean_dec(v_h__1_1193_);
v_head_1197_ = lean_ctor_get(v_x_1192_, 0);
lean_inc(v_head_1197_);
v_tail_1198_ = lean_ctor_get(v_x_1192_, 1);
lean_inc(v_tail_1198_);
lean_dec_ref_known(v_x_1192_, 2);
v___x_1199_ = lean_apply_2(v_h__2_1194_, v_head_1197_, v_tail_1198_);
return v___x_1199_;
}
}
}
LEAN_EXPORT lean_object* lp_semantics___private_Process_0__PS_inPlace_match__1_splitter(lean_object* v_motive_1200_, lean_object* v_x_1201_, lean_object* v_h__1_1202_, lean_object* v_h__2_1203_){
_start:
{
if (lean_obj_tag(v_x_1201_) == 0)
{
lean_object* v___x_1204_; lean_object* v___x_1205_; 
lean_dec(v_h__2_1203_);
v___x_1204_ = lean_box(0);
v___x_1205_ = lean_apply_1(v_h__1_1202_, v___x_1204_);
return v___x_1205_;
}
else
{
lean_object* v_head_1206_; lean_object* v_tail_1207_; lean_object* v___x_1208_; 
lean_dec(v_h__1_1202_);
v_head_1206_ = lean_ctor_get(v_x_1201_, 0);
lean_inc(v_head_1206_);
v_tail_1207_ = lean_ctor_get(v_x_1201_, 1);
lean_inc(v_tail_1207_);
lean_dec_ref_known(v_x_1201_, 2);
v___x_1208_ = lean_apply_2(v_h__2_1203_, v_head_1206_, v_tail_1207_);
return v___x_1208_;
}
}
}
LEAN_EXPORT lean_object* lp_semantics___private_Process_0__PS_undo_match__1_splitter___redArg(lean_object* v_x_1209_, lean_object* v_x_1210_, lean_object* v_h__1_1211_, lean_object* v_h__2_1212_){
_start:
{
lean_object* v_zero_1213_; uint8_t v_isZero_1214_; 
v_zero_1213_ = lean_unsigned_to_nat(0u);
v_isZero_1214_ = lean_nat_dec_eq(v_x_1209_, v_zero_1213_);
if (v_isZero_1214_ == 1)
{
lean_object* v___x_1215_; 
lean_dec(v_h__2_1212_);
v___x_1215_ = lean_apply_1(v_h__1_1211_, v_x_1210_);
return v___x_1215_;
}
else
{
lean_object* v_one_1216_; lean_object* v_n_1217_; lean_object* v___x_1218_; 
lean_dec(v_h__1_1211_);
v_one_1216_ = lean_unsigned_to_nat(1u);
v_n_1217_ = lean_nat_sub(v_x_1209_, v_one_1216_);
v___x_1218_ = lean_apply_2(v_h__2_1212_, v_n_1217_, v_x_1210_);
return v___x_1218_;
}
}
}
LEAN_EXPORT lean_object* lp_semantics___private_Process_0__PS_undo_match__1_splitter___redArg___boxed(lean_object* v_x_1219_, lean_object* v_x_1220_, lean_object* v_h__1_1221_, lean_object* v_h__2_1222_){
_start:
{
lean_object* v_res_1223_; 
v_res_1223_ = lp_semantics___private_Process_0__PS_undo_match__1_splitter___redArg(v_x_1219_, v_x_1220_, v_h__1_1221_, v_h__2_1222_);
lean_dec(v_x_1219_);
return v_res_1223_;
}
}
LEAN_EXPORT lean_object* lp_semantics___private_Process_0__PS_undo_match__1_splitter(lean_object* v_motive_1224_, lean_object* v_x_1225_, lean_object* v_x_1226_, lean_object* v_h__1_1227_, lean_object* v_h__2_1228_){
_start:
{
lean_object* v_zero_1229_; uint8_t v_isZero_1230_; 
v_zero_1229_ = lean_unsigned_to_nat(0u);
v_isZero_1230_ = lean_nat_dec_eq(v_x_1225_, v_zero_1229_);
if (v_isZero_1230_ == 1)
{
lean_object* v___x_1231_; 
lean_dec(v_h__2_1228_);
v___x_1231_ = lean_apply_1(v_h__1_1227_, v_x_1226_);
return v___x_1231_;
}
else
{
lean_object* v_one_1232_; lean_object* v_n_1233_; lean_object* v___x_1234_; 
lean_dec(v_h__1_1227_);
v_one_1232_ = lean_unsigned_to_nat(1u);
v_n_1233_ = lean_nat_sub(v_x_1225_, v_one_1232_);
v___x_1234_ = lean_apply_2(v_h__2_1228_, v_n_1233_, v_x_1226_);
return v___x_1234_;
}
}
}
LEAN_EXPORT lean_object* lp_semantics___private_Process_0__PS_undo_match__1_splitter___boxed(lean_object* v_motive_1235_, lean_object* v_x_1236_, lean_object* v_x_1237_, lean_object* v_h__1_1238_, lean_object* v_h__2_1239_){
_start:
{
lean_object* v_res_1240_; 
v_res_1240_ = lp_semantics___private_Process_0__PS_undo_match__1_splitter(v_motive_1235_, v_x_1236_, v_x_1237_, v_h__1_1238_, v_h__2_1239_);
lean_dec(v_x_1236_);
return v_res_1240_;
}
}
lean_object* initialize_Init(uint8_t builtin);
lean_object* initialize_Init(uint8_t builtin);
void lean_initialize_runtime_module();
static bool _G_initialized = false;
LEAN_EXPORT lean_object* initialize_semantics_Process(uint8_t builtin) {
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
return lean_io_result_mk_ok(lean_box(0));
}
#ifdef __cplusplus
}
#endif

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
lean_object* lean_string_length(lean_object*);
lean_object* lean_nat_to_int(lean_object*);
lean_object* l_String_quote(lean_object*);
lean_object* l_Repr_addAppParen(lean_object*, lean_object*);
lean_object* l_Nat_reprFast(lean_object*);
lean_object* l_List_lengthTR___redArg(lean_object*);
lean_object* l_List_range(lean_object*);
lean_object* l_List_repr_x27___at___00Lean_Syntax_instReprPreresolved_repr_spec__0___redArg(lean_object*);
uint8_t lean_nat_dec_le(lean_object*, lean_object*);
lean_object* l_Std_Format_fill(lean_object*);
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
LEAN_EXPORT lean_object* lp_semantics_List_filterTR_loop___at___00PS_undo_spec__0(lean_object*, uint8_t, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_List_filterTR_loop___at___00PS_undo_spec__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_PS_undo(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_PS_undo___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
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
LEAN_EXPORT lean_object* lp_semantics_Std_Format_joinSep___at___00List_repr_x27___at___00PS_instReprEnding_repr_spec__0_spec__0___lam__0(lean_object*);
LEAN_EXPORT lean_object* lp_semantics_List_foldl___at___00List_foldl___at___00Std_Format_joinSep___at___00List_repr_x27___at___00PS_instReprEnding_repr_spec__0_spec__0_spec__1_spec__2(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_List_foldl___at___00Std_Format_joinSep___at___00List_repr_x27___at___00PS_instReprEnding_repr_spec__0_spec__0_spec__1(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_Std_Format_joinSep___at___00List_repr_x27___at___00PS_instReprEnding_repr_spec__0_spec__0(lean_object*, lean_object*);
static const lean_string_object lp_semantics_List_repr_x27___at___00PS_instReprEnding_repr_spec__0___redArg___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 3, .m_capacity = 3, .m_length = 2, .m_data = "[]"};
static const lean_object* lp_semantics_List_repr_x27___at___00PS_instReprEnding_repr_spec__0___redArg___closed__0 = (const lean_object*)&lp_semantics_List_repr_x27___at___00PS_instReprEnding_repr_spec__0___redArg___closed__0_value;
static const lean_ctor_object lp_semantics_List_repr_x27___at___00PS_instReprEnding_repr_spec__0___redArg___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 3}, .m_objs = {((lean_object*)&lp_semantics_List_repr_x27___at___00PS_instReprEnding_repr_spec__0___redArg___closed__0_value)}};
static const lean_object* lp_semantics_List_repr_x27___at___00PS_instReprEnding_repr_spec__0___redArg___closed__1 = (const lean_object*)&lp_semantics_List_repr_x27___at___00PS_instReprEnding_repr_spec__0___redArg___closed__1_value;
static const lean_string_object lp_semantics_List_repr_x27___at___00PS_instReprEnding_repr_spec__0___redArg___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 2, .m_capacity = 2, .m_length = 1, .m_data = "["};
static const lean_object* lp_semantics_List_repr_x27___at___00PS_instReprEnding_repr_spec__0___redArg___closed__2 = (const lean_object*)&lp_semantics_List_repr_x27___at___00PS_instReprEnding_repr_spec__0___redArg___closed__2_value;
static const lean_ctor_object lp_semantics_List_repr_x27___at___00PS_instReprEnding_repr_spec__0___redArg___closed__3_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 5}, .m_objs = {((lean_object*)&lp_semantics_PS_instReprCondition_repr___redArg___closed__9_value),((lean_object*)(((size_t)(1) << 1) | 1))}};
static const lean_object* lp_semantics_List_repr_x27___at___00PS_instReprEnding_repr_spec__0___redArg___closed__3 = (const lean_object*)&lp_semantics_List_repr_x27___at___00PS_instReprEnding_repr_spec__0___redArg___closed__3_value;
static const lean_string_object lp_semantics_List_repr_x27___at___00PS_instReprEnding_repr_spec__0___redArg___closed__4_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 2, .m_capacity = 2, .m_length = 1, .m_data = "]"};
static const lean_object* lp_semantics_List_repr_x27___at___00PS_instReprEnding_repr_spec__0___redArg___closed__4 = (const lean_object*)&lp_semantics_List_repr_x27___at___00PS_instReprEnding_repr_spec__0___redArg___closed__4_value;
static lean_once_cell_t lp_semantics_List_repr_x27___at___00PS_instReprEnding_repr_spec__0___redArg___closed__5_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_semantics_List_repr_x27___at___00PS_instReprEnding_repr_spec__0___redArg___closed__5;
static lean_once_cell_t lp_semantics_List_repr_x27___at___00PS_instReprEnding_repr_spec__0___redArg___closed__6_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_semantics_List_repr_x27___at___00PS_instReprEnding_repr_spec__0___redArg___closed__6;
static const lean_ctor_object lp_semantics_List_repr_x27___at___00PS_instReprEnding_repr_spec__0___redArg___closed__7_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 3}, .m_objs = {((lean_object*)&lp_semantics_List_repr_x27___at___00PS_instReprEnding_repr_spec__0___redArg___closed__2_value)}};
static const lean_object* lp_semantics_List_repr_x27___at___00PS_instReprEnding_repr_spec__0___redArg___closed__7 = (const lean_object*)&lp_semantics_List_repr_x27___at___00PS_instReprEnding_repr_spec__0___redArg___closed__7_value;
static const lean_ctor_object lp_semantics_List_repr_x27___at___00PS_instReprEnding_repr_spec__0___redArg___closed__8_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 3}, .m_objs = {((lean_object*)&lp_semantics_List_repr_x27___at___00PS_instReprEnding_repr_spec__0___redArg___closed__4_value)}};
static const lean_object* lp_semantics_List_repr_x27___at___00PS_instReprEnding_repr_spec__0___redArg___closed__8 = (const lean_object*)&lp_semantics_List_repr_x27___at___00PS_instReprEnding_repr_spec__0___redArg___closed__8_value;
LEAN_EXPORT lean_object* lp_semantics_List_repr_x27___at___00PS_instReprEnding_repr_spec__0___redArg(lean_object*);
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
LEAN_EXPORT lean_object* lp_semantics_List_repr_x27___at___00PS_instReprEnding_repr_spec__0(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_List_repr_x27___at___00PS_instReprEnding_repr_spec__0___boxed(lean_object*, lean_object*);
static const lean_closure_object lp_semantics_PS_instReprEnding___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_closure_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 245}, .m_fun = (void*)lp_semantics_PS_instReprEnding_repr___boxed, .m_arity = 2, .m_num_fixed = 0, .m_objs = {} };
static const lean_object* lp_semantics_PS_instReprEnding___closed__0 = (const lean_object*)&lp_semantics_PS_instReprEnding___closed__0_value;
LEAN_EXPORT const lean_object* lp_semantics_PS_instReprEnding = (const lean_object*)&lp_semantics_PS_instReprEnding___closed__0_value;
static const lean_closure_object lp_semantics_List_any___at___00PS_ending_spec__0___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_closure_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 245}, .m_fun = (void*)lp_semantics_PS_Step_isForGood___boxed, .m_arity = 1, .m_num_fixed = 0, .m_objs = {} };
static const lean_object* lp_semantics_List_any___at___00PS_ending_spec__0___closed__0 = (const lean_object*)&lp_semantics_List_any___at___00PS_ending_spec__0___closed__0_value;
LEAN_EXPORT uint8_t lp_semantics_List_any___at___00PS_ending_spec__0(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_List_any___at___00PS_ending_spec__0___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_PS_ending(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics_PS_ending___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics___private_Process_0__PS_inPlace_match__1_splitter___redArg(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics___private_Process_0__PS_inPlace_match__1_splitter(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics___private_Process_0__PS_undo_match__3_splitter___redArg(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics___private_Process_0__PS_undo_match__3_splitter___redArg___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics___private_Process_0__PS_undo_match__3_splitter(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics___private_Process_0__PS_undo_match__3_splitter___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics___private_Process_0__PS_undo_match__1_splitter___redArg(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_semantics___private_Process_0__PS_undo_match__1_splitter(lean_object*, lean_object*, lean_object*);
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
LEAN_EXPORT uint8_t lp_semantics_PS_mayStart___lam__0(lean_object* v_w_563_, lean_object* v_x_564_){
_start:
{
uint8_t v___x_565_; 
v___x_565_ = lp_semantics_PS_Step_runsIn(v_w_563_, v_x_564_);
return v___x_565_;
}
}
LEAN_EXPORT lean_object* lp_semantics_PS_mayStart___lam__0___boxed(lean_object* v_w_566_, lean_object* v_x_567_){
_start:
{
uint8_t v_res_568_; lean_object* v_r_569_; 
v_res_568_ = lp_semantics_PS_mayStart___lam__0(v_w_566_, v_x_567_);
v_r_569_ = lean_box(v_res_568_);
return v_r_569_;
}
}
LEAN_EXPORT uint8_t lp_semantics_List_all___at___00PS_mayStart_spec__0(lean_object* v_p_570_, lean_object* v_k_571_, uint8_t v___x_572_, lean_object* v_w_573_, lean_object* v_done_574_, lean_object* v_x_575_){
_start:
{
if (lean_obj_tag(v_x_575_) == 0)
{
uint8_t v___x_576_; 
lean_dec_ref(v_w_573_);
lean_dec(v_k_571_);
v___x_576_ = 1;
return v___x_576_;
}
else
{
lean_object* v_head_577_; lean_object* v_tail_578_; uint8_t v___y_580_; uint8_t v___x_582_; 
v_head_577_ = lean_ctor_get(v_x_575_, 0);
lean_inc_n(v_head_577_, 2);
v_tail_578_ = lean_ctor_get(v_x_575_, 1);
lean_inc(v_tail_578_);
lean_dec_ref_known(v_x_575_, 2);
lean_inc(v_k_571_);
v___x_582_ = lp_semantics_PS_before(v_p_570_, v_head_577_, v_k_571_);
if (v___x_582_ == 0)
{
lean_dec(v_head_577_);
v___y_580_ = v___x_572_;
goto v___jp_579_;
}
else
{
lean_object* v___f_583_; uint8_t v___x_584_; 
lean_inc_ref(v_w_573_);
v___f_583_ = lean_alloc_closure((void*)(lp_semantics_PS_mayStart___lam__0___boxed), 2, 1);
lean_closure_set(v___f_583_, 0, v_w_573_);
lean_inc(v_head_577_);
v___x_584_ = lp_semantics_PS_at_x3f(v_p_570_, v_head_577_, v___f_583_);
if (v___x_584_ == 0)
{
lean_dec(v_head_577_);
v___y_580_ = v___x_572_;
goto v___jp_579_;
}
else
{
uint8_t v___x_585_; 
v___x_585_ = l_List_elem___at___00Lean_Meta_Occurrences_contains_spec__0(v_head_577_, v_done_574_);
lean_dec(v_head_577_);
v___y_580_ = v___x_585_;
goto v___jp_579_;
}
}
v___jp_579_:
{
if (v___y_580_ == 0)
{
lean_dec(v_tail_578_);
lean_dec_ref(v_w_573_);
lean_dec(v_k_571_);
return v___y_580_;
}
else
{
v_x_575_ = v_tail_578_;
goto _start;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_semantics_List_all___at___00PS_mayStart_spec__0___boxed(lean_object* v_p_586_, lean_object* v_k_587_, lean_object* v___x_588_, lean_object* v_w_589_, lean_object* v_done_590_, lean_object* v_x_591_){
_start:
{
uint8_t v___x_216__boxed_592_; uint8_t v_res_593_; lean_object* v_r_594_; 
v___x_216__boxed_592_ = lean_unbox(v___x_588_);
v_res_593_ = lp_semantics_List_all___at___00PS_mayStart_spec__0(v_p_586_, v_k_587_, v___x_216__boxed_592_, v_w_589_, v_done_590_, v_x_591_);
lean_dec(v_done_590_);
lean_dec(v_p_586_);
v_r_594_ = lean_box(v_res_593_);
return v_r_594_;
}
}
LEAN_EXPORT uint8_t lp_semantics_PS_mayStart(lean_object* v_p_595_, lean_object* v_w_596_, lean_object* v_done_597_, lean_object* v_k_598_){
_start:
{
lean_object* v___f_599_; uint8_t v___x_600_; 
lean_inc_ref(v_w_596_);
v___f_599_ = lean_alloc_closure((void*)(lp_semantics_PS_mayStart___lam__0___boxed), 2, 1);
lean_closure_set(v___f_599_, 0, v_w_596_);
lean_inc(v_k_598_);
v___x_600_ = lp_semantics_PS_at_x3f(v_p_595_, v_k_598_, v___f_599_);
if (v___x_600_ == 0)
{
lean_dec(v_k_598_);
lean_dec_ref(v_w_596_);
return v___x_600_;
}
else
{
uint8_t v___x_601_; 
v___x_601_ = l_List_elem___at___00Lean_Meta_Occurrences_contains_spec__0(v_k_598_, v_done_597_);
if (v___x_601_ == 0)
{
lean_object* v___x_602_; lean_object* v___x_603_; uint8_t v___x_604_; 
v___x_602_ = l_List_lengthTR___redArg(v_p_595_);
v___x_603_ = l_List_range(v___x_602_);
v___x_604_ = lp_semantics_List_all___at___00PS_mayStart_spec__0(v_p_595_, v_k_598_, v___x_600_, v_w_596_, v_done_597_, v___x_603_);
return v___x_604_;
}
else
{
uint8_t v___x_605_; 
lean_dec(v_k_598_);
lean_dec_ref(v_w_596_);
v___x_605_ = 0;
return v___x_605_;
}
}
}
}
LEAN_EXPORT lean_object* lp_semantics_PS_mayStart___boxed(lean_object* v_p_606_, lean_object* v_w_607_, lean_object* v_done_608_, lean_object* v_k_609_){
_start:
{
uint8_t v_res_610_; lean_object* v_r_611_; 
v_res_610_ = lp_semantics_PS_mayStart(v_p_606_, v_w_607_, v_done_608_, v_k_609_);
lean_dec(v_done_608_);
lean_dec(v_p_606_);
v_r_611_ = lean_box(v_res_610_);
return v_r_611_;
}
}
LEAN_EXPORT uint8_t lp_semantics_PS_usesUp___lam__0(lean_object* v_s_612_, lean_object* v_t_613_){
_start:
{
lean_object* v_replaces_614_; lean_object* v_gives_615_; uint8_t v___x_616_; 
v_replaces_614_ = lean_ctor_get(v_s_612_, 3);
v_gives_615_ = lean_ctor_get(v_t_613_, 2);
v___x_616_ = lp_semantics_List_any___at___00PS_meet_spec__1(v_gives_615_, v_replaces_614_);
return v___x_616_;
}
}
LEAN_EXPORT lean_object* lp_semantics_PS_usesUp___lam__0___boxed(lean_object* v_s_617_, lean_object* v_t_618_){
_start:
{
uint8_t v_res_619_; lean_object* v_r_620_; 
v_res_619_ = lp_semantics_PS_usesUp___lam__0(v_s_617_, v_t_618_);
lean_dec_ref(v_t_618_);
lean_dec_ref(v_s_617_);
v_r_620_ = lean_box(v_res_619_);
return v_r_620_;
}
}
LEAN_EXPORT uint8_t lp_semantics_PS_usesUp(lean_object* v_p_622_, lean_object* v_k_623_, lean_object* v_i_624_){
_start:
{
lean_object* v___f_625_; uint8_t v___x_626_; 
v___f_625_ = ((lean_object*)(lp_semantics_PS_usesUp___closed__0));
v___x_626_ = lp_semantics_PS_both_x3f(v_p_622_, v_k_623_, v_i_624_, v___f_625_);
return v___x_626_;
}
}
LEAN_EXPORT lean_object* lp_semantics_PS_usesUp___boxed(lean_object* v_p_627_, lean_object* v_k_628_, lean_object* v_i_629_){
_start:
{
uint8_t v_res_630_; lean_object* v_r_631_; 
v_res_630_ = lp_semantics_PS_usesUp(v_p_627_, v_k_628_, v_i_629_);
lean_dec(v_p_627_);
v_r_631_ = lean_box(v_res_630_);
return v_r_631_;
}
}
LEAN_EXPORT lean_object* lp_semantics_List_filterTR_loop___at___00PS_inPlace_spec__0(lean_object* v_p_632_, lean_object* v_head_633_, lean_object* v_a_634_, lean_object* v_a_635_){
_start:
{
if (lean_obj_tag(v_a_634_) == 0)
{
lean_object* v___x_636_; 
lean_dec(v_head_633_);
v___x_636_ = l_List_reverse___redArg(v_a_635_);
return v___x_636_;
}
else
{
lean_object* v_head_637_; lean_object* v_tail_638_; lean_object* v___x_640_; uint8_t v_isShared_641_; uint8_t v_isSharedCheck_648_; 
v_head_637_ = lean_ctor_get(v_a_634_, 0);
v_tail_638_ = lean_ctor_get(v_a_634_, 1);
v_isSharedCheck_648_ = !lean_is_exclusive(v_a_634_);
if (v_isSharedCheck_648_ == 0)
{
v___x_640_ = v_a_634_;
v_isShared_641_ = v_isSharedCheck_648_;
goto v_resetjp_639_;
}
else
{
lean_inc(v_tail_638_);
lean_inc(v_head_637_);
lean_dec(v_a_634_);
v___x_640_ = lean_box(0);
v_isShared_641_ = v_isSharedCheck_648_;
goto v_resetjp_639_;
}
v_resetjp_639_:
{
uint8_t v___x_642_; 
lean_inc(v_head_637_);
lean_inc(v_head_633_);
v___x_642_ = lp_semantics_PS_usesUp(v_p_632_, v_head_633_, v_head_637_);
if (v___x_642_ == 0)
{
lean_object* v___x_644_; 
if (v_isShared_641_ == 0)
{
lean_ctor_set(v___x_640_, 1, v_a_635_);
v___x_644_ = v___x_640_;
goto v_reusejp_643_;
}
else
{
lean_object* v_reuseFailAlloc_646_; 
v_reuseFailAlloc_646_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v_reuseFailAlloc_646_, 0, v_head_637_);
lean_ctor_set(v_reuseFailAlloc_646_, 1, v_a_635_);
v___x_644_ = v_reuseFailAlloc_646_;
goto v_reusejp_643_;
}
v_reusejp_643_:
{
v_a_634_ = v_tail_638_;
v_a_635_ = v___x_644_;
goto _start;
}
}
else
{
lean_del_object(v___x_640_);
lean_dec(v_head_637_);
v_a_634_ = v_tail_638_;
goto _start;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_semantics_List_filterTR_loop___at___00PS_inPlace_spec__0___boxed(lean_object* v_p_649_, lean_object* v_head_650_, lean_object* v_a_651_, lean_object* v_a_652_){
_start:
{
lean_object* v_res_653_; 
v_res_653_ = lp_semantics_List_filterTR_loop___at___00PS_inPlace_spec__0(v_p_649_, v_head_650_, v_a_651_, v_a_652_);
lean_dec(v_p_649_);
return v_res_653_;
}
}
LEAN_EXPORT lean_object* lp_semantics_PS_inPlace(lean_object* v_p_655_, lean_object* v_x_656_){
_start:
{
if (lean_obj_tag(v_x_656_) == 0)
{
return v_x_656_;
}
else
{
lean_object* v_head_657_; lean_object* v_tail_658_; lean_object* v___x_660_; uint8_t v_isShared_661_; uint8_t v_isSharedCheck_670_; 
v_head_657_ = lean_ctor_get(v_x_656_, 0);
v_tail_658_ = lean_ctor_get(v_x_656_, 1);
v_isSharedCheck_670_ = !lean_is_exclusive(v_x_656_);
if (v_isSharedCheck_670_ == 0)
{
v___x_660_ = v_x_656_;
v_isShared_661_ = v_isSharedCheck_670_;
goto v_resetjp_659_;
}
else
{
lean_inc(v_tail_658_);
lean_inc(v_head_657_);
lean_dec(v_x_656_);
v___x_660_ = lean_box(0);
v_isShared_661_ = v_isSharedCheck_670_;
goto v_resetjp_659_;
}
v_resetjp_659_:
{
lean_object* v___f_662_; lean_object* v___x_663_; lean_object* v___x_664_; lean_object* v_rest_665_; uint8_t v___x_666_; 
v___f_662_ = ((lean_object*)(lp_semantics_PS_inPlace___closed__0));
v___x_663_ = lp_semantics_PS_inPlace(v_p_655_, v_tail_658_);
v___x_664_ = lean_box(0);
lean_inc_n(v_head_657_, 2);
v_rest_665_ = lp_semantics_List_filterTR_loop___at___00PS_inPlace_spec__0(v_p_655_, v_head_657_, v___x_663_, v___x_664_);
v___x_666_ = lp_semantics_PS_at_x3f(v_p_655_, v_head_657_, v___f_662_);
if (v___x_666_ == 0)
{
lean_del_object(v___x_660_);
lean_dec(v_head_657_);
return v_rest_665_;
}
else
{
lean_object* v___x_668_; 
if (v_isShared_661_ == 0)
{
lean_ctor_set(v___x_660_, 1, v_rest_665_);
v___x_668_ = v___x_660_;
goto v_reusejp_667_;
}
else
{
lean_object* v_reuseFailAlloc_669_; 
v_reuseFailAlloc_669_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v_reuseFailAlloc_669_, 0, v_head_657_);
lean_ctor_set(v_reuseFailAlloc_669_, 1, v_rest_665_);
v___x_668_ = v_reuseFailAlloc_669_;
goto v_reusejp_667_;
}
v_reusejp_667_:
{
return v___x_668_;
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_semantics_PS_inPlace___boxed(lean_object* v_p_671_, lean_object* v_x_672_){
_start:
{
lean_object* v_res_673_; 
v_res_673_ = lp_semantics_PS_inPlace(v_p_671_, v_x_672_);
lean_dec(v_p_671_);
return v_res_673_;
}
}
LEAN_EXPORT uint8_t lp_semantics_List_filterTR_loop___at___00PS_broughtBack_spec__0___lam__0(lean_object* v_s_674_, lean_object* v_t_675_){
_start:
{
lean_object* v_gives_676_; lean_object* v___x_677_; uint8_t v___x_678_; 
v_gives_676_ = lean_ctor_get(v_t_675_, 2);
v___x_677_ = lp_semantics_PS_Step_restores(v_s_674_);
v___x_678_ = lp_semantics_List_any___at___00PS_meet_spec__1(v_gives_676_, v___x_677_);
lean_dec(v___x_677_);
return v___x_678_;
}
}
LEAN_EXPORT lean_object* lp_semantics_List_filterTR_loop___at___00PS_broughtBack_spec__0___lam__0___boxed(lean_object* v_s_679_, lean_object* v_t_680_){
_start:
{
uint8_t v_res_681_; lean_object* v_r_682_; 
v_res_681_ = lp_semantics_List_filterTR_loop___at___00PS_broughtBack_spec__0___lam__0(v_s_679_, v_t_680_);
lean_dec_ref(v_t_680_);
lean_dec_ref(v_s_679_);
v_r_682_ = lean_box(v_res_681_);
return v_r_682_;
}
}
LEAN_EXPORT lean_object* lp_semantics_List_filterTR_loop___at___00PS_broughtBack_spec__0(lean_object* v_p_684_, lean_object* v_k_685_, lean_object* v_a_686_, lean_object* v_a_687_){
_start:
{
if (lean_obj_tag(v_a_686_) == 0)
{
lean_object* v___x_688_; 
lean_dec(v_k_685_);
v___x_688_ = l_List_reverse___redArg(v_a_687_);
return v___x_688_;
}
else
{
lean_object* v_head_689_; lean_object* v_tail_690_; lean_object* v___x_692_; uint8_t v_isShared_693_; uint8_t v_isSharedCheck_704_; 
v_head_689_ = lean_ctor_get(v_a_686_, 0);
v_tail_690_ = lean_ctor_get(v_a_686_, 1);
v_isSharedCheck_704_ = !lean_is_exclusive(v_a_686_);
if (v_isSharedCheck_704_ == 0)
{
v___x_692_ = v_a_686_;
v_isShared_693_ = v_isSharedCheck_704_;
goto v_resetjp_691_;
}
else
{
lean_inc(v_tail_690_);
lean_inc(v_head_689_);
lean_dec(v_a_686_);
v___x_692_ = lean_box(0);
v_isShared_693_ = v_isSharedCheck_704_;
goto v_resetjp_691_;
}
v_resetjp_691_:
{
lean_object* v___f_694_; uint8_t v___x_695_; 
v___f_694_ = ((lean_object*)(lp_semantics_PS_inPlace___closed__0));
lean_inc(v_head_689_);
v___x_695_ = lp_semantics_PS_at_x3f(v_p_684_, v_head_689_, v___f_694_);
if (v___x_695_ == 0)
{
lean_del_object(v___x_692_);
lean_dec(v_head_689_);
v_a_686_ = v_tail_690_;
goto _start;
}
else
{
lean_object* v___f_697_; uint8_t v___x_698_; 
v___f_697_ = ((lean_object*)(lp_semantics_List_filterTR_loop___at___00PS_broughtBack_spec__0___closed__0));
lean_inc(v_head_689_);
lean_inc(v_k_685_);
v___x_698_ = lp_semantics_PS_both_x3f(v_p_684_, v_k_685_, v_head_689_, v___f_697_);
if (v___x_698_ == 0)
{
lean_del_object(v___x_692_);
lean_dec(v_head_689_);
v_a_686_ = v_tail_690_;
goto _start;
}
else
{
lean_object* v___x_701_; 
if (v_isShared_693_ == 0)
{
lean_ctor_set(v___x_692_, 1, v_a_687_);
v___x_701_ = v___x_692_;
goto v_reusejp_700_;
}
else
{
lean_object* v_reuseFailAlloc_703_; 
v_reuseFailAlloc_703_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v_reuseFailAlloc_703_, 0, v_head_689_);
lean_ctor_set(v_reuseFailAlloc_703_, 1, v_a_687_);
v___x_701_ = v_reuseFailAlloc_703_;
goto v_reusejp_700_;
}
v_reusejp_700_:
{
v_a_686_ = v_tail_690_;
v_a_687_ = v___x_701_;
goto _start;
}
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_semantics_List_filterTR_loop___at___00PS_broughtBack_spec__0___boxed(lean_object* v_p_705_, lean_object* v_k_706_, lean_object* v_a_707_, lean_object* v_a_708_){
_start:
{
lean_object* v_res_709_; 
v_res_709_ = lp_semantics_List_filterTR_loop___at___00PS_broughtBack_spec__0(v_p_705_, v_k_706_, v_a_707_, v_a_708_);
lean_dec(v_p_705_);
return v_res_709_;
}
}
LEAN_EXPORT lean_object* lp_semantics_PS_broughtBack(lean_object* v_p_710_, lean_object* v_done_711_, lean_object* v_k_712_){
_start:
{
lean_object* v___x_713_; lean_object* v___x_714_; 
v___x_713_ = lean_box(0);
v___x_714_ = lp_semantics_List_filterTR_loop___at___00PS_broughtBack_spec__0(v_p_710_, v_k_712_, v_done_711_, v___x_713_);
return v___x_714_;
}
}
LEAN_EXPORT lean_object* lp_semantics_PS_broughtBack___boxed(lean_object* v_p_715_, lean_object* v_done_716_, lean_object* v_k_717_){
_start:
{
lean_object* v_res_718_; 
v_res_718_ = lp_semantics_PS_broughtBack(v_p_715_, v_done_716_, v_k_717_);
lean_dec(v_p_715_);
return v_res_718_;
}
}
LEAN_EXPORT lean_object* lp_semantics_List_filterTR_loop___at___00PS_undo_spec__0(lean_object* v_n_719_, uint8_t v___x_720_, lean_object* v_a_721_, lean_object* v_a_722_){
_start:
{
if (lean_obj_tag(v_a_721_) == 0)
{
lean_object* v___x_723_; 
v___x_723_ = l_List_reverse___redArg(v_a_722_);
return v___x_723_;
}
else
{
lean_object* v_head_724_; lean_object* v_tail_725_; lean_object* v___x_727_; uint8_t v_isShared_728_; uint8_t v_isSharedCheck_736_; 
v_head_724_ = lean_ctor_get(v_a_721_, 0);
v_tail_725_ = lean_ctor_get(v_a_721_, 1);
v_isSharedCheck_736_ = !lean_is_exclusive(v_a_721_);
if (v_isSharedCheck_736_ == 0)
{
v___x_727_ = v_a_721_;
v_isShared_728_ = v_isSharedCheck_736_;
goto v_resetjp_726_;
}
else
{
lean_inc(v_tail_725_);
lean_inc(v_head_724_);
lean_dec(v_a_721_);
v___x_727_ = lean_box(0);
v_isShared_728_ = v_isSharedCheck_736_;
goto v_resetjp_726_;
}
v_resetjp_726_:
{
uint8_t v___x_729_; 
v___x_729_ = lean_nat_dec_eq(v_head_724_, v_n_719_);
if (v___x_729_ == 0)
{
if (v___x_720_ == 0)
{
lean_del_object(v___x_727_);
lean_dec(v_head_724_);
v_a_721_ = v_tail_725_;
goto _start;
}
else
{
lean_object* v___x_732_; 
if (v_isShared_728_ == 0)
{
lean_ctor_set(v___x_727_, 1, v_a_722_);
v___x_732_ = v___x_727_;
goto v_reusejp_731_;
}
else
{
lean_object* v_reuseFailAlloc_734_; 
v_reuseFailAlloc_734_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v_reuseFailAlloc_734_, 0, v_head_724_);
lean_ctor_set(v_reuseFailAlloc_734_, 1, v_a_722_);
v___x_732_ = v_reuseFailAlloc_734_;
goto v_reusejp_731_;
}
v_reusejp_731_:
{
v_a_721_ = v_tail_725_;
v_a_722_ = v___x_732_;
goto _start;
}
}
}
else
{
lean_del_object(v___x_727_);
lean_dec(v_head_724_);
v_a_721_ = v_tail_725_;
goto _start;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_semantics_List_filterTR_loop___at___00PS_undo_spec__0___boxed(lean_object* v_n_737_, lean_object* v___x_738_, lean_object* v_a_739_, lean_object* v_a_740_){
_start:
{
uint8_t v___x_141__boxed_741_; lean_object* v_res_742_; 
v___x_141__boxed_741_ = lean_unbox(v___x_738_);
v_res_742_ = lp_semantics_List_filterTR_loop___at___00PS_undo_spec__0(v_n_737_, v___x_141__boxed_741_, v_a_739_, v_a_740_);
lean_dec(v_n_737_);
return v_res_742_;
}
}
LEAN_EXPORT lean_object* lp_semantics_PS_undo(lean_object* v_p_743_, lean_object* v_done_744_, lean_object* v_x_745_, lean_object* v_x_746_){
_start:
{
lean_object* v_zero_747_; uint8_t v_isZero_748_; 
v_zero_747_ = lean_unsigned_to_nat(0u);
v_isZero_748_ = lean_nat_dec_eq(v_x_745_, v_zero_747_);
if (v_isZero_748_ == 1)
{
lean_object* v___x_749_; lean_object* v___x_750_; 
lean_dec(v_x_745_);
lean_dec(v_done_744_);
v___x_749_ = lean_box(0);
v___x_750_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_750_, 0, v___x_749_);
lean_ctor_set(v___x_750_, 1, v_x_746_);
return v___x_750_;
}
else
{
lean_object* v_one_751_; lean_object* v_n_752_; uint8_t v___x_753_; 
v_one_751_ = lean_unsigned_to_nat(1u);
v_n_752_ = lean_nat_sub(v_x_745_, v_one_751_);
lean_dec(v_x_745_);
v___x_753_ = l_List_elem___at___00Lean_Meta_Occurrences_contains_spec__0(v_n_752_, v_x_746_);
if (v___x_753_ == 0)
{
v_x_745_ = v_n_752_;
goto _start;
}
else
{
lean_object* v___x_755_; lean_object* v___x_756_; lean_object* v___x_757_; lean_object* v___x_758_; lean_object* v___x_759_; lean_object* v_fst_760_; lean_object* v_snd_761_; lean_object* v___x_763_; uint8_t v_isShared_764_; uint8_t v_isSharedCheck_769_; 
v___x_755_ = lean_box(0);
v___x_756_ = lp_semantics_List_filterTR_loop___at___00PS_undo_spec__0(v_n_752_, v___x_753_, v_x_746_, v___x_755_);
lean_inc_n(v_n_752_, 2);
lean_inc(v_done_744_);
v___x_757_ = lp_semantics_PS_broughtBack(v_p_743_, v_done_744_, v_n_752_);
v___x_758_ = l_List_appendTR___redArg(v___x_756_, v___x_757_);
v___x_759_ = lp_semantics_PS_undo(v_p_743_, v_done_744_, v_n_752_, v___x_758_);
v_fst_760_ = lean_ctor_get(v___x_759_, 0);
v_snd_761_ = lean_ctor_get(v___x_759_, 1);
v_isSharedCheck_769_ = !lean_is_exclusive(v___x_759_);
if (v_isSharedCheck_769_ == 0)
{
v___x_763_ = v___x_759_;
v_isShared_764_ = v_isSharedCheck_769_;
goto v_resetjp_762_;
}
else
{
lean_inc(v_snd_761_);
lean_inc(v_fst_760_);
lean_dec(v___x_759_);
v___x_763_ = lean_box(0);
v_isShared_764_ = v_isSharedCheck_769_;
goto v_resetjp_762_;
}
v_resetjp_762_:
{
lean_object* v___x_765_; lean_object* v___x_767_; 
v___x_765_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_765_, 0, v_n_752_);
lean_ctor_set(v___x_765_, 1, v_fst_760_);
if (v_isShared_764_ == 0)
{
lean_ctor_set(v___x_763_, 0, v___x_765_);
v___x_767_ = v___x_763_;
goto v_reusejp_766_;
}
else
{
lean_object* v_reuseFailAlloc_768_; 
v_reuseFailAlloc_768_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_768_, 0, v___x_765_);
lean_ctor_set(v_reuseFailAlloc_768_, 1, v_snd_761_);
v___x_767_ = v_reuseFailAlloc_768_;
goto v_reusejp_766_;
}
v_reusejp_766_:
{
return v___x_767_;
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_semantics_PS_undo___boxed(lean_object* v_p_770_, lean_object* v_done_771_, lean_object* v_x_772_, lean_object* v_x_773_){
_start:
{
lean_object* v_res_774_; 
v_res_774_ = lp_semantics_PS_undo(v_p_770_, v_done_771_, v_x_772_, v_x_773_);
lean_dec(v_p_770_);
return v_res_774_;
}
}
LEAN_EXPORT lean_object* lp_semantics_PS_Ending_ctorIdx___impl(lean_object* v_x_775_){
_start:
{
lean_object* v___x_776_; 
v___x_776_ = lean_obj_tag_nat(v_x_775_);
return v___x_776_;
}
}
LEAN_EXPORT lean_object* lp_semantics_PS_Ending_ctorIdx___impl___boxed(lean_object* v_x_777_){
_start:
{
lean_object* v_res_778_; 
v_res_778_ = lp_semantics_PS_Ending_ctorIdx___impl(v_x_777_);
lean_dec_ref(v_x_777_);
return v_res_778_;
}
}
LEAN_EXPORT lean_object* lp_semantics_PS_Ending_ctorElim___redArg(lean_object* v_t_779_, lean_object* v_k_780_){
_start:
{
if (lean_obj_tag(v_t_779_) == 0)
{
lean_object* v_order_781_; lean_object* v_left_782_; lean_object* v___x_783_; 
v_order_781_ = lean_ctor_get(v_t_779_, 0);
lean_inc(v_order_781_);
v_left_782_ = lean_ctor_get(v_t_779_, 1);
lean_inc(v_left_782_);
lean_dec_ref_known(v_t_779_, 2);
v___x_783_ = lean_apply_2(v_k_780_, v_order_781_, v_left_782_);
return v___x_783_;
}
else
{
lean_object* v_inPlace_784_; lean_object* v___x_785_; 
v_inPlace_784_ = lean_ctor_get(v_t_779_, 0);
lean_inc(v_inPlace_784_);
lean_dec_ref_known(v_t_779_, 1);
v___x_785_ = lean_apply_1(v_k_780_, v_inPlace_784_);
return v___x_785_;
}
}
}
LEAN_EXPORT lean_object* lp_semantics_PS_Ending_ctorElim(lean_object* v_motive_786_, lean_object* v_ctorIdx_787_, lean_object* v_t_788_, lean_object* v_h_789_, lean_object* v_k_790_){
_start:
{
lean_object* v___x_791_; 
v___x_791_ = lp_semantics_PS_Ending_ctorElim___redArg(v_t_788_, v_k_790_);
return v___x_791_;
}
}
LEAN_EXPORT lean_object* lp_semantics_PS_Ending_ctorElim___boxed(lean_object* v_motive_792_, lean_object* v_ctorIdx_793_, lean_object* v_t_794_, lean_object* v_h_795_, lean_object* v_k_796_){
_start:
{
lean_object* v_res_797_; 
v_res_797_ = lp_semantics_PS_Ending_ctorElim(v_motive_792_, v_ctorIdx_793_, v_t_794_, v_h_795_, v_k_796_);
lean_dec(v_ctorIdx_793_);
return v_res_797_;
}
}
LEAN_EXPORT lean_object* lp_semantics_PS_Ending_undone_elim___redArg(lean_object* v_t_798_, lean_object* v_undone_799_){
_start:
{
lean_object* v___x_800_; 
v___x_800_ = lp_semantics_PS_Ending_ctorElim___redArg(v_t_798_, v_undone_799_);
return v___x_800_;
}
}
LEAN_EXPORT lean_object* lp_semantics_PS_Ending_undone_elim(lean_object* v_motive_801_, lean_object* v_t_802_, lean_object* v_h_803_, lean_object* v_undone_804_){
_start:
{
lean_object* v___x_805_; 
v___x_805_ = lp_semantics_PS_Ending_ctorElim___redArg(v_t_802_, v_undone_804_);
return v___x_805_;
}
}
LEAN_EXPORT lean_object* lp_semantics_PS_Ending_recorded_elim___redArg(lean_object* v_t_806_, lean_object* v_recorded_807_){
_start:
{
lean_object* v___x_808_; 
v___x_808_ = lp_semantics_PS_Ending_ctorElim___redArg(v_t_806_, v_recorded_807_);
return v___x_808_;
}
}
LEAN_EXPORT lean_object* lp_semantics_PS_Ending_recorded_elim(lean_object* v_motive_809_, lean_object* v_t_810_, lean_object* v_h_811_, lean_object* v_recorded_812_){
_start:
{
lean_object* v___x_813_; 
v___x_813_ = lp_semantics_PS_Ending_ctorElim___redArg(v_t_810_, v_recorded_812_);
return v___x_813_;
}
}
LEAN_EXPORT uint8_t lp_semantics_PS_instDecidableEqEnding_decEq(lean_object* v_x_814_, lean_object* v_x_815_){
_start:
{
if (lean_obj_tag(v_x_814_) == 0)
{
if (lean_obj_tag(v_x_815_) == 0)
{
lean_object* v_order_816_; lean_object* v_left_817_; lean_object* v_order_818_; lean_object* v_left_819_; lean_object* v___x_820_; uint8_t v___x_821_; 
v_order_816_ = lean_ctor_get(v_x_814_, 0);
lean_inc(v_order_816_);
v_left_817_ = lean_ctor_get(v_x_814_, 1);
lean_inc(v_left_817_);
lean_dec_ref_known(v_x_814_, 2);
v_order_818_ = lean_ctor_get(v_x_815_, 0);
lean_inc(v_order_818_);
v_left_819_ = lean_ctor_get(v_x_815_, 1);
lean_inc(v_left_819_);
lean_dec_ref_known(v_x_815_, 2);
v___x_820_ = lean_alloc_closure((void*)(l_instDecidableEqNat___boxed), 2, 0);
lean_inc_ref(v___x_820_);
v___x_821_ = l_instDecidableEqList___redArg(v___x_820_, v_order_816_, v_order_818_);
if (v___x_821_ == 0)
{
lean_dec_ref(v___x_820_);
lean_dec(v_left_819_);
lean_dec(v_left_817_);
return v___x_821_;
}
else
{
uint8_t v___x_822_; 
v___x_822_ = l_instDecidableEqList___redArg(v___x_820_, v_left_817_, v_left_819_);
return v___x_822_;
}
}
else
{
uint8_t v___x_823_; 
lean_dec_ref_known(v_x_815_, 1);
lean_dec_ref_known(v_x_814_, 2);
v___x_823_ = 0;
return v___x_823_;
}
}
else
{
if (lean_obj_tag(v_x_815_) == 0)
{
uint8_t v___x_824_; 
lean_dec_ref_known(v_x_815_, 2);
lean_dec_ref_known(v_x_814_, 1);
v___x_824_ = 0;
return v___x_824_;
}
else
{
lean_object* v_inPlace_825_; lean_object* v_inPlace_826_; lean_object* v___x_827_; uint8_t v___x_828_; 
v_inPlace_825_ = lean_ctor_get(v_x_814_, 0);
lean_inc(v_inPlace_825_);
lean_dec_ref_known(v_x_814_, 1);
v_inPlace_826_ = lean_ctor_get(v_x_815_, 0);
lean_inc(v_inPlace_826_);
lean_dec_ref_known(v_x_815_, 1);
v___x_827_ = lean_alloc_closure((void*)(l_instDecidableEqNat___boxed), 2, 0);
v___x_828_ = l_instDecidableEqList___redArg(v___x_827_, v_inPlace_825_, v_inPlace_826_);
return v___x_828_;
}
}
}
}
LEAN_EXPORT lean_object* lp_semantics_PS_instDecidableEqEnding_decEq___boxed(lean_object* v_x_829_, lean_object* v_x_830_){
_start:
{
uint8_t v_res_831_; lean_object* v_r_832_; 
v_res_831_ = lp_semantics_PS_instDecidableEqEnding_decEq(v_x_829_, v_x_830_);
v_r_832_ = lean_box(v_res_831_);
return v_r_832_;
}
}
LEAN_EXPORT uint8_t lp_semantics_PS_instDecidableEqEnding(lean_object* v_x_833_, lean_object* v_x_834_){
_start:
{
uint8_t v___x_835_; 
v___x_835_ = lp_semantics_PS_instDecidableEqEnding_decEq(v_x_833_, v_x_834_);
return v___x_835_;
}
}
LEAN_EXPORT lean_object* lp_semantics_PS_instDecidableEqEnding___boxed(lean_object* v_x_836_, lean_object* v_x_837_){
_start:
{
uint8_t v_res_838_; lean_object* v_r_839_; 
v_res_838_ = lp_semantics_PS_instDecidableEqEnding(v_x_836_, v_x_837_);
v_r_839_ = lean_box(v_res_838_);
return v_r_839_;
}
}
LEAN_EXPORT lean_object* lp_semantics_Std_Format_joinSep___at___00List_repr_x27___at___00PS_instReprEnding_repr_spec__0_spec__0___lam__0(lean_object* v___y_840_){
_start:
{
lean_object* v___x_841_; lean_object* v___x_842_; 
v___x_841_ = l_Nat_reprFast(v___y_840_);
v___x_842_ = lean_alloc_ctor(3, 1, 0);
lean_ctor_set(v___x_842_, 0, v___x_841_);
return v___x_842_;
}
}
LEAN_EXPORT lean_object* lp_semantics_List_foldl___at___00List_foldl___at___00Std_Format_joinSep___at___00List_repr_x27___at___00PS_instReprEnding_repr_spec__0_spec__0_spec__1_spec__2(lean_object* v_x_843_, lean_object* v_x_844_, lean_object* v_x_845_){
_start:
{
if (lean_obj_tag(v_x_845_) == 0)
{
lean_dec(v_x_843_);
return v_x_844_;
}
else
{
lean_object* v_head_846_; lean_object* v_tail_847_; lean_object* v___x_849_; uint8_t v_isShared_850_; uint8_t v_isSharedCheck_858_; 
v_head_846_ = lean_ctor_get(v_x_845_, 0);
v_tail_847_ = lean_ctor_get(v_x_845_, 1);
v_isSharedCheck_858_ = !lean_is_exclusive(v_x_845_);
if (v_isSharedCheck_858_ == 0)
{
v___x_849_ = v_x_845_;
v_isShared_850_ = v_isSharedCheck_858_;
goto v_resetjp_848_;
}
else
{
lean_inc(v_tail_847_);
lean_inc(v_head_846_);
lean_dec(v_x_845_);
v___x_849_ = lean_box(0);
v_isShared_850_ = v_isSharedCheck_858_;
goto v_resetjp_848_;
}
v_resetjp_848_:
{
lean_object* v___x_852_; 
lean_inc(v_x_843_);
if (v_isShared_850_ == 0)
{
lean_ctor_set_tag(v___x_849_, 5);
lean_ctor_set(v___x_849_, 1, v_x_843_);
lean_ctor_set(v___x_849_, 0, v_x_844_);
v___x_852_ = v___x_849_;
goto v_reusejp_851_;
}
else
{
lean_object* v_reuseFailAlloc_857_; 
v_reuseFailAlloc_857_ = lean_alloc_ctor(5, 2, 0);
lean_ctor_set(v_reuseFailAlloc_857_, 0, v_x_844_);
lean_ctor_set(v_reuseFailAlloc_857_, 1, v_x_843_);
v___x_852_ = v_reuseFailAlloc_857_;
goto v_reusejp_851_;
}
v_reusejp_851_:
{
lean_object* v___x_853_; lean_object* v___x_854_; lean_object* v___x_855_; 
v___x_853_ = l_Nat_reprFast(v_head_846_);
v___x_854_ = lean_alloc_ctor(3, 1, 0);
lean_ctor_set(v___x_854_, 0, v___x_853_);
v___x_855_ = lean_alloc_ctor(5, 2, 0);
lean_ctor_set(v___x_855_, 0, v___x_852_);
lean_ctor_set(v___x_855_, 1, v___x_854_);
v_x_844_ = v___x_855_;
v_x_845_ = v_tail_847_;
goto _start;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_semantics_List_foldl___at___00Std_Format_joinSep___at___00List_repr_x27___at___00PS_instReprEnding_repr_spec__0_spec__0_spec__1(lean_object* v_x_859_, lean_object* v_x_860_, lean_object* v_x_861_){
_start:
{
if (lean_obj_tag(v_x_861_) == 0)
{
lean_dec(v_x_859_);
return v_x_860_;
}
else
{
lean_object* v_head_862_; lean_object* v_tail_863_; lean_object* v___x_865_; uint8_t v_isShared_866_; uint8_t v_isSharedCheck_874_; 
v_head_862_ = lean_ctor_get(v_x_861_, 0);
v_tail_863_ = lean_ctor_get(v_x_861_, 1);
v_isSharedCheck_874_ = !lean_is_exclusive(v_x_861_);
if (v_isSharedCheck_874_ == 0)
{
v___x_865_ = v_x_861_;
v_isShared_866_ = v_isSharedCheck_874_;
goto v_resetjp_864_;
}
else
{
lean_inc(v_tail_863_);
lean_inc(v_head_862_);
lean_dec(v_x_861_);
v___x_865_ = lean_box(0);
v_isShared_866_ = v_isSharedCheck_874_;
goto v_resetjp_864_;
}
v_resetjp_864_:
{
lean_object* v___x_868_; 
lean_inc(v_x_859_);
if (v_isShared_866_ == 0)
{
lean_ctor_set_tag(v___x_865_, 5);
lean_ctor_set(v___x_865_, 1, v_x_859_);
lean_ctor_set(v___x_865_, 0, v_x_860_);
v___x_868_ = v___x_865_;
goto v_reusejp_867_;
}
else
{
lean_object* v_reuseFailAlloc_873_; 
v_reuseFailAlloc_873_ = lean_alloc_ctor(5, 2, 0);
lean_ctor_set(v_reuseFailAlloc_873_, 0, v_x_860_);
lean_ctor_set(v_reuseFailAlloc_873_, 1, v_x_859_);
v___x_868_ = v_reuseFailAlloc_873_;
goto v_reusejp_867_;
}
v_reusejp_867_:
{
lean_object* v___x_869_; lean_object* v___x_870_; lean_object* v___x_871_; lean_object* v___x_872_; 
v___x_869_ = l_Nat_reprFast(v_head_862_);
v___x_870_ = lean_alloc_ctor(3, 1, 0);
lean_ctor_set(v___x_870_, 0, v___x_869_);
v___x_871_ = lean_alloc_ctor(5, 2, 0);
lean_ctor_set(v___x_871_, 0, v___x_868_);
lean_ctor_set(v___x_871_, 1, v___x_870_);
v___x_872_ = lp_semantics_List_foldl___at___00List_foldl___at___00Std_Format_joinSep___at___00List_repr_x27___at___00PS_instReprEnding_repr_spec__0_spec__0_spec__1_spec__2(v_x_859_, v___x_871_, v_tail_863_);
return v___x_872_;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_semantics_Std_Format_joinSep___at___00List_repr_x27___at___00PS_instReprEnding_repr_spec__0_spec__0(lean_object* v_x_875_, lean_object* v_x_876_){
_start:
{
if (lean_obj_tag(v_x_875_) == 0)
{
lean_object* v___x_877_; 
lean_dec(v_x_876_);
v___x_877_ = lean_box(0);
return v___x_877_;
}
else
{
lean_object* v_tail_878_; 
v_tail_878_ = lean_ctor_get(v_x_875_, 1);
if (lean_obj_tag(v_tail_878_) == 0)
{
lean_object* v_head_879_; lean_object* v___x_880_; 
lean_dec(v_x_876_);
v_head_879_ = lean_ctor_get(v_x_875_, 0);
lean_inc(v_head_879_);
lean_dec_ref_known(v_x_875_, 2);
v___x_880_ = lp_semantics_Std_Format_joinSep___at___00List_repr_x27___at___00PS_instReprEnding_repr_spec__0_spec__0___lam__0(v_head_879_);
return v___x_880_;
}
else
{
lean_object* v_head_881_; lean_object* v___x_882_; lean_object* v___x_883_; 
lean_inc(v_tail_878_);
v_head_881_ = lean_ctor_get(v_x_875_, 0);
lean_inc(v_head_881_);
lean_dec_ref_known(v_x_875_, 2);
v___x_882_ = lp_semantics_Std_Format_joinSep___at___00List_repr_x27___at___00PS_instReprEnding_repr_spec__0_spec__0___lam__0(v_head_881_);
v___x_883_ = lp_semantics_List_foldl___at___00Std_Format_joinSep___at___00List_repr_x27___at___00PS_instReprEnding_repr_spec__0_spec__0_spec__1(v_x_876_, v___x_882_, v_tail_878_);
return v___x_883_;
}
}
}
}
static lean_object* _init_lp_semantics_List_repr_x27___at___00PS_instReprEnding_repr_spec__0___redArg___closed__5(void){
_start:
{
lean_object* v___x_892_; lean_object* v___x_893_; 
v___x_892_ = ((lean_object*)(lp_semantics_List_repr_x27___at___00PS_instReprEnding_repr_spec__0___redArg___closed__2));
v___x_893_ = lean_string_length(v___x_892_);
return v___x_893_;
}
}
static lean_object* _init_lp_semantics_List_repr_x27___at___00PS_instReprEnding_repr_spec__0___redArg___closed__6(void){
_start:
{
lean_object* v___x_894_; lean_object* v___x_895_; 
v___x_894_ = lean_obj_once(&lp_semantics_List_repr_x27___at___00PS_instReprEnding_repr_spec__0___redArg___closed__5, &lp_semantics_List_repr_x27___at___00PS_instReprEnding_repr_spec__0___redArg___closed__5_once, _init_lp_semantics_List_repr_x27___at___00PS_instReprEnding_repr_spec__0___redArg___closed__5);
v___x_895_ = lean_nat_to_int(v___x_894_);
return v___x_895_;
}
}
LEAN_EXPORT lean_object* lp_semantics_List_repr_x27___at___00PS_instReprEnding_repr_spec__0___redArg(lean_object* v_a_900_){
_start:
{
if (lean_obj_tag(v_a_900_) == 0)
{
lean_object* v___x_901_; 
v___x_901_ = ((lean_object*)(lp_semantics_List_repr_x27___at___00PS_instReprEnding_repr_spec__0___redArg___closed__1));
return v___x_901_;
}
else
{
lean_object* v___x_902_; lean_object* v___x_903_; lean_object* v___x_904_; lean_object* v___x_905_; lean_object* v___x_906_; lean_object* v___x_907_; lean_object* v___x_908_; lean_object* v___x_909_; lean_object* v___x_910_; 
v___x_902_ = ((lean_object*)(lp_semantics_List_repr_x27___at___00PS_instReprEnding_repr_spec__0___redArg___closed__3));
v___x_903_ = lp_semantics_Std_Format_joinSep___at___00List_repr_x27___at___00PS_instReprEnding_repr_spec__0_spec__0(v_a_900_, v___x_902_);
v___x_904_ = lean_obj_once(&lp_semantics_List_repr_x27___at___00PS_instReprEnding_repr_spec__0___redArg___closed__6, &lp_semantics_List_repr_x27___at___00PS_instReprEnding_repr_spec__0___redArg___closed__6_once, _init_lp_semantics_List_repr_x27___at___00PS_instReprEnding_repr_spec__0___redArg___closed__6);
v___x_905_ = ((lean_object*)(lp_semantics_List_repr_x27___at___00PS_instReprEnding_repr_spec__0___redArg___closed__7));
v___x_906_ = lean_alloc_ctor(5, 2, 0);
lean_ctor_set(v___x_906_, 0, v___x_905_);
lean_ctor_set(v___x_906_, 1, v___x_903_);
v___x_907_ = ((lean_object*)(lp_semantics_List_repr_x27___at___00PS_instReprEnding_repr_spec__0___redArg___closed__8));
v___x_908_ = lean_alloc_ctor(5, 2, 0);
lean_ctor_set(v___x_908_, 0, v___x_906_);
lean_ctor_set(v___x_908_, 1, v___x_907_);
v___x_909_ = lean_alloc_ctor(4, 2, 0);
lean_ctor_set(v___x_909_, 0, v___x_904_);
lean_ctor_set(v___x_909_, 1, v___x_908_);
v___x_910_ = l_Std_Format_fill(v___x_909_);
return v___x_910_;
}
}
}
LEAN_EXPORT lean_object* lp_semantics_PS_instReprEnding_repr(lean_object* v_x_923_, lean_object* v_prec_924_){
_start:
{
if (lean_obj_tag(v_x_923_) == 0)
{
lean_object* v_order_925_; lean_object* v_left_926_; lean_object* v___x_928_; uint8_t v_isShared_929_; uint8_t v_isSharedCheck_949_; 
v_order_925_ = lean_ctor_get(v_x_923_, 0);
v_left_926_ = lean_ctor_get(v_x_923_, 1);
v_isSharedCheck_949_ = !lean_is_exclusive(v_x_923_);
if (v_isSharedCheck_949_ == 0)
{
v___x_928_ = v_x_923_;
v_isShared_929_ = v_isSharedCheck_949_;
goto v_resetjp_927_;
}
else
{
lean_inc(v_left_926_);
lean_inc(v_order_925_);
lean_dec(v_x_923_);
v___x_928_ = lean_box(0);
v_isShared_929_ = v_isSharedCheck_949_;
goto v_resetjp_927_;
}
v_resetjp_927_:
{
lean_object* v___y_931_; lean_object* v___x_945_; uint8_t v___x_946_; 
v___x_945_ = lean_unsigned_to_nat(1024u);
v___x_946_ = lean_nat_dec_le(v___x_945_, v_prec_924_);
if (v___x_946_ == 0)
{
lean_object* v___x_947_; 
v___x_947_ = lean_obj_once(&lp_semantics_PS_instReprEffect_repr___closed__4, &lp_semantics_PS_instReprEffect_repr___closed__4_once, _init_lp_semantics_PS_instReprEffect_repr___closed__4);
v___y_931_ = v___x_947_;
goto v___jp_930_;
}
else
{
lean_object* v___x_948_; 
v___x_948_ = lean_obj_once(&lp_semantics_PS_instReprEffect_repr___closed__5, &lp_semantics_PS_instReprEffect_repr___closed__5_once, _init_lp_semantics_PS_instReprEffect_repr___closed__5);
v___y_931_ = v___x_948_;
goto v___jp_930_;
}
v___jp_930_:
{
lean_object* v___x_932_; lean_object* v___x_933_; lean_object* v___x_934_; lean_object* v___x_936_; 
v___x_932_ = lean_box(1);
v___x_933_ = ((lean_object*)(lp_semantics_PS_instReprEnding_repr___closed__2));
v___x_934_ = lp_semantics_List_repr_x27___at___00PS_instReprEnding_repr_spec__0___redArg(v_order_925_);
if (v_isShared_929_ == 0)
{
lean_ctor_set_tag(v___x_928_, 5);
lean_ctor_set(v___x_928_, 1, v___x_934_);
lean_ctor_set(v___x_928_, 0, v___x_933_);
v___x_936_ = v___x_928_;
goto v_reusejp_935_;
}
else
{
lean_object* v_reuseFailAlloc_944_; 
v_reuseFailAlloc_944_ = lean_alloc_ctor(5, 2, 0);
lean_ctor_set(v_reuseFailAlloc_944_, 0, v___x_933_);
lean_ctor_set(v_reuseFailAlloc_944_, 1, v___x_934_);
v___x_936_ = v_reuseFailAlloc_944_;
goto v_reusejp_935_;
}
v_reusejp_935_:
{
lean_object* v___x_937_; lean_object* v___x_938_; lean_object* v___x_939_; lean_object* v___x_940_; uint8_t v___x_941_; lean_object* v___x_942_; lean_object* v___x_943_; 
v___x_937_ = lean_alloc_ctor(5, 2, 0);
lean_ctor_set(v___x_937_, 0, v___x_936_);
lean_ctor_set(v___x_937_, 1, v___x_932_);
v___x_938_ = lp_semantics_List_repr_x27___at___00PS_instReprEnding_repr_spec__0___redArg(v_left_926_);
v___x_939_ = lean_alloc_ctor(5, 2, 0);
lean_ctor_set(v___x_939_, 0, v___x_937_);
lean_ctor_set(v___x_939_, 1, v___x_938_);
lean_inc(v___y_931_);
v___x_940_ = lean_alloc_ctor(4, 2, 0);
lean_ctor_set(v___x_940_, 0, v___y_931_);
lean_ctor_set(v___x_940_, 1, v___x_939_);
v___x_941_ = 0;
v___x_942_ = lean_alloc_ctor(6, 1, 1);
lean_ctor_set(v___x_942_, 0, v___x_940_);
lean_ctor_set_uint8(v___x_942_, sizeof(void*)*1, v___x_941_);
v___x_943_ = l_Repr_addAppParen(v___x_942_, v_prec_924_);
return v___x_943_;
}
}
}
}
else
{
lean_object* v_inPlace_950_; lean_object* v___y_952_; lean_object* v___x_960_; uint8_t v___x_961_; 
v_inPlace_950_ = lean_ctor_get(v_x_923_, 0);
lean_inc(v_inPlace_950_);
lean_dec_ref_known(v_x_923_, 1);
v___x_960_ = lean_unsigned_to_nat(1024u);
v___x_961_ = lean_nat_dec_le(v___x_960_, v_prec_924_);
if (v___x_961_ == 0)
{
lean_object* v___x_962_; 
v___x_962_ = lean_obj_once(&lp_semantics_PS_instReprEffect_repr___closed__4, &lp_semantics_PS_instReprEffect_repr___closed__4_once, _init_lp_semantics_PS_instReprEffect_repr___closed__4);
v___y_952_ = v___x_962_;
goto v___jp_951_;
}
else
{
lean_object* v___x_963_; 
v___x_963_ = lean_obj_once(&lp_semantics_PS_instReprEffect_repr___closed__5, &lp_semantics_PS_instReprEffect_repr___closed__5_once, _init_lp_semantics_PS_instReprEffect_repr___closed__5);
v___y_952_ = v___x_963_;
goto v___jp_951_;
}
v___jp_951_:
{
lean_object* v___x_953_; lean_object* v___x_954_; lean_object* v___x_955_; lean_object* v___x_956_; uint8_t v___x_957_; lean_object* v___x_958_; lean_object* v___x_959_; 
v___x_953_ = ((lean_object*)(lp_semantics_PS_instReprEnding_repr___closed__5));
v___x_954_ = lp_semantics_List_repr_x27___at___00PS_instReprEnding_repr_spec__0___redArg(v_inPlace_950_);
v___x_955_ = lean_alloc_ctor(5, 2, 0);
lean_ctor_set(v___x_955_, 0, v___x_953_);
lean_ctor_set(v___x_955_, 1, v___x_954_);
lean_inc(v___y_952_);
v___x_956_ = lean_alloc_ctor(4, 2, 0);
lean_ctor_set(v___x_956_, 0, v___y_952_);
lean_ctor_set(v___x_956_, 1, v___x_955_);
v___x_957_ = 0;
v___x_958_ = lean_alloc_ctor(6, 1, 1);
lean_ctor_set(v___x_958_, 0, v___x_956_);
lean_ctor_set_uint8(v___x_958_, sizeof(void*)*1, v___x_957_);
v___x_959_ = l_Repr_addAppParen(v___x_958_, v_prec_924_);
return v___x_959_;
}
}
}
}
LEAN_EXPORT lean_object* lp_semantics_PS_instReprEnding_repr___boxed(lean_object* v_x_964_, lean_object* v_prec_965_){
_start:
{
lean_object* v_res_966_; 
v_res_966_ = lp_semantics_PS_instReprEnding_repr(v_x_964_, v_prec_965_);
lean_dec(v_prec_965_);
return v_res_966_;
}
}
LEAN_EXPORT lean_object* lp_semantics_List_repr_x27___at___00PS_instReprEnding_repr_spec__0(lean_object* v_a_967_, lean_object* v_n_968_){
_start:
{
lean_object* v___x_969_; 
v___x_969_ = lp_semantics_List_repr_x27___at___00PS_instReprEnding_repr_spec__0___redArg(v_a_967_);
return v___x_969_;
}
}
LEAN_EXPORT lean_object* lp_semantics_List_repr_x27___at___00PS_instReprEnding_repr_spec__0___boxed(lean_object* v_a_970_, lean_object* v_n_971_){
_start:
{
lean_object* v_res_972_; 
v_res_972_ = lp_semantics_List_repr_x27___at___00PS_instReprEnding_repr_spec__0(v_a_970_, v_n_971_);
lean_dec(v_n_971_);
return v_res_972_;
}
}
LEAN_EXPORT uint8_t lp_semantics_List_any___at___00PS_ending_spec__0(lean_object* v_p_976_, lean_object* v_x_977_){
_start:
{
if (lean_obj_tag(v_x_977_) == 0)
{
uint8_t v___x_978_; 
v___x_978_ = 0;
return v___x_978_;
}
else
{
lean_object* v_head_979_; lean_object* v_tail_980_; lean_object* v___f_981_; uint8_t v___x_982_; 
v_head_979_ = lean_ctor_get(v_x_977_, 0);
lean_inc(v_head_979_);
v_tail_980_ = lean_ctor_get(v_x_977_, 1);
lean_inc(v_tail_980_);
lean_dec_ref_known(v_x_977_, 2);
v___f_981_ = ((lean_object*)(lp_semantics_List_any___at___00PS_ending_spec__0___closed__0));
v___x_982_ = lp_semantics_PS_at_x3f(v_p_976_, v_head_979_, v___f_981_);
if (v___x_982_ == 0)
{
v_x_977_ = v_tail_980_;
goto _start;
}
else
{
lean_dec(v_tail_980_);
return v___x_982_;
}
}
}
}
LEAN_EXPORT lean_object* lp_semantics_List_any___at___00PS_ending_spec__0___boxed(lean_object* v_p_984_, lean_object* v_x_985_){
_start:
{
uint8_t v_res_986_; lean_object* v_r_987_; 
v_res_986_ = lp_semantics_List_any___at___00PS_ending_spec__0(v_p_984_, v_x_985_);
lean_dec(v_p_984_);
v_r_987_ = lean_box(v_res_986_);
return v_r_987_;
}
}
LEAN_EXPORT lean_object* lp_semantics_PS_ending(lean_object* v_p_988_, lean_object* v_done_989_){
_start:
{
uint8_t v___x_990_; 
lean_inc(v_done_989_);
v___x_990_ = lp_semantics_List_any___at___00PS_ending_spec__0(v_p_988_, v_done_989_);
if (v___x_990_ == 0)
{
lean_object* v___x_991_; lean_object* v___x_992_; lean_object* v___x_993_; lean_object* v_fst_994_; lean_object* v_snd_995_; lean_object* v___x_997_; uint8_t v_isShared_998_; uint8_t v_isSharedCheck_1002_; 
v___x_991_ = l_List_lengthTR___redArg(v_p_988_);
lean_inc(v_done_989_);
v___x_992_ = lp_semantics_PS_inPlace(v_p_988_, v_done_989_);
v___x_993_ = lp_semantics_PS_undo(v_p_988_, v_done_989_, v___x_991_, v___x_992_);
v_fst_994_ = lean_ctor_get(v___x_993_, 0);
v_snd_995_ = lean_ctor_get(v___x_993_, 1);
v_isSharedCheck_1002_ = !lean_is_exclusive(v___x_993_);
if (v_isSharedCheck_1002_ == 0)
{
v___x_997_ = v___x_993_;
v_isShared_998_ = v_isSharedCheck_1002_;
goto v_resetjp_996_;
}
else
{
lean_inc(v_snd_995_);
lean_inc(v_fst_994_);
lean_dec(v___x_993_);
v___x_997_ = lean_box(0);
v_isShared_998_ = v_isSharedCheck_1002_;
goto v_resetjp_996_;
}
v_resetjp_996_:
{
lean_object* v___x_1000_; 
if (v_isShared_998_ == 0)
{
v___x_1000_ = v___x_997_;
goto v_reusejp_999_;
}
else
{
lean_object* v_reuseFailAlloc_1001_; 
v_reuseFailAlloc_1001_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_1001_, 0, v_fst_994_);
lean_ctor_set(v_reuseFailAlloc_1001_, 1, v_snd_995_);
v___x_1000_ = v_reuseFailAlloc_1001_;
goto v_reusejp_999_;
}
v_reusejp_999_:
{
return v___x_1000_;
}
}
}
else
{
lean_object* v___x_1003_; lean_object* v___x_1004_; 
v___x_1003_ = lp_semantics_PS_inPlace(v_p_988_, v_done_989_);
v___x_1004_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_1004_, 0, v___x_1003_);
return v___x_1004_;
}
}
}
LEAN_EXPORT lean_object* lp_semantics_PS_ending___boxed(lean_object* v_p_1005_, lean_object* v_done_1006_){
_start:
{
lean_object* v_res_1007_; 
v_res_1007_ = lp_semantics_PS_ending(v_p_1005_, v_done_1006_);
lean_dec(v_p_1005_);
return v_res_1007_;
}
}
LEAN_EXPORT lean_object* lp_semantics___private_Process_0__PS_inPlace_match__1_splitter___redArg(lean_object* v_x_1008_, lean_object* v_h__1_1009_, lean_object* v_h__2_1010_){
_start:
{
if (lean_obj_tag(v_x_1008_) == 0)
{
lean_object* v___x_1011_; lean_object* v___x_1012_; 
lean_dec(v_h__2_1010_);
v___x_1011_ = lean_box(0);
v___x_1012_ = lean_apply_1(v_h__1_1009_, v___x_1011_);
return v___x_1012_;
}
else
{
lean_object* v_head_1013_; lean_object* v_tail_1014_; lean_object* v___x_1015_; 
lean_dec(v_h__1_1009_);
v_head_1013_ = lean_ctor_get(v_x_1008_, 0);
lean_inc(v_head_1013_);
v_tail_1014_ = lean_ctor_get(v_x_1008_, 1);
lean_inc(v_tail_1014_);
lean_dec_ref_known(v_x_1008_, 2);
v___x_1015_ = lean_apply_2(v_h__2_1010_, v_head_1013_, v_tail_1014_);
return v___x_1015_;
}
}
}
LEAN_EXPORT lean_object* lp_semantics___private_Process_0__PS_inPlace_match__1_splitter(lean_object* v_motive_1016_, lean_object* v_x_1017_, lean_object* v_h__1_1018_, lean_object* v_h__2_1019_){
_start:
{
if (lean_obj_tag(v_x_1017_) == 0)
{
lean_object* v___x_1020_; lean_object* v___x_1021_; 
lean_dec(v_h__2_1019_);
v___x_1020_ = lean_box(0);
v___x_1021_ = lean_apply_1(v_h__1_1018_, v___x_1020_);
return v___x_1021_;
}
else
{
lean_object* v_head_1022_; lean_object* v_tail_1023_; lean_object* v___x_1024_; 
lean_dec(v_h__1_1018_);
v_head_1022_ = lean_ctor_get(v_x_1017_, 0);
lean_inc(v_head_1022_);
v_tail_1023_ = lean_ctor_get(v_x_1017_, 1);
lean_inc(v_tail_1023_);
lean_dec_ref_known(v_x_1017_, 2);
v___x_1024_ = lean_apply_2(v_h__2_1019_, v_head_1022_, v_tail_1023_);
return v___x_1024_;
}
}
}
LEAN_EXPORT lean_object* lp_semantics___private_Process_0__PS_undo_match__3_splitter___redArg(lean_object* v_x_1025_, lean_object* v_x_1026_, lean_object* v_h__1_1027_, lean_object* v_h__2_1028_){
_start:
{
lean_object* v_zero_1029_; uint8_t v_isZero_1030_; 
v_zero_1029_ = lean_unsigned_to_nat(0u);
v_isZero_1030_ = lean_nat_dec_eq(v_x_1025_, v_zero_1029_);
if (v_isZero_1030_ == 1)
{
lean_object* v___x_1031_; 
lean_dec(v_h__2_1028_);
v___x_1031_ = lean_apply_1(v_h__1_1027_, v_x_1026_);
return v___x_1031_;
}
else
{
lean_object* v_one_1032_; lean_object* v_n_1033_; lean_object* v___x_1034_; 
lean_dec(v_h__1_1027_);
v_one_1032_ = lean_unsigned_to_nat(1u);
v_n_1033_ = lean_nat_sub(v_x_1025_, v_one_1032_);
v___x_1034_ = lean_apply_2(v_h__2_1028_, v_n_1033_, v_x_1026_);
return v___x_1034_;
}
}
}
LEAN_EXPORT lean_object* lp_semantics___private_Process_0__PS_undo_match__3_splitter___redArg___boxed(lean_object* v_x_1035_, lean_object* v_x_1036_, lean_object* v_h__1_1037_, lean_object* v_h__2_1038_){
_start:
{
lean_object* v_res_1039_; 
v_res_1039_ = lp_semantics___private_Process_0__PS_undo_match__3_splitter___redArg(v_x_1035_, v_x_1036_, v_h__1_1037_, v_h__2_1038_);
lean_dec(v_x_1035_);
return v_res_1039_;
}
}
LEAN_EXPORT lean_object* lp_semantics___private_Process_0__PS_undo_match__3_splitter(lean_object* v_motive_1040_, lean_object* v_x_1041_, lean_object* v_x_1042_, lean_object* v_h__1_1043_, lean_object* v_h__2_1044_){
_start:
{
lean_object* v_zero_1045_; uint8_t v_isZero_1046_; 
v_zero_1045_ = lean_unsigned_to_nat(0u);
v_isZero_1046_ = lean_nat_dec_eq(v_x_1041_, v_zero_1045_);
if (v_isZero_1046_ == 1)
{
lean_object* v___x_1047_; 
lean_dec(v_h__2_1044_);
v___x_1047_ = lean_apply_1(v_h__1_1043_, v_x_1042_);
return v___x_1047_;
}
else
{
lean_object* v_one_1048_; lean_object* v_n_1049_; lean_object* v___x_1050_; 
lean_dec(v_h__1_1043_);
v_one_1048_ = lean_unsigned_to_nat(1u);
v_n_1049_ = lean_nat_sub(v_x_1041_, v_one_1048_);
v___x_1050_ = lean_apply_2(v_h__2_1044_, v_n_1049_, v_x_1042_);
return v___x_1050_;
}
}
}
LEAN_EXPORT lean_object* lp_semantics___private_Process_0__PS_undo_match__3_splitter___boxed(lean_object* v_motive_1051_, lean_object* v_x_1052_, lean_object* v_x_1053_, lean_object* v_h__1_1054_, lean_object* v_h__2_1055_){
_start:
{
lean_object* v_res_1056_; 
v_res_1056_ = lp_semantics___private_Process_0__PS_undo_match__3_splitter(v_motive_1051_, v_x_1052_, v_x_1053_, v_h__1_1054_, v_h__2_1055_);
lean_dec(v_x_1052_);
return v_res_1056_;
}
}
LEAN_EXPORT lean_object* lp_semantics___private_Process_0__PS_undo_match__1_splitter___redArg(lean_object* v_x_1057_, lean_object* v_h__1_1058_){
_start:
{
lean_object* v_fst_1059_; lean_object* v_snd_1060_; lean_object* v___x_1061_; 
v_fst_1059_ = lean_ctor_get(v_x_1057_, 0);
lean_inc(v_fst_1059_);
v_snd_1060_ = lean_ctor_get(v_x_1057_, 1);
lean_inc(v_snd_1060_);
lean_dec_ref(v_x_1057_);
v___x_1061_ = lean_apply_2(v_h__1_1058_, v_fst_1059_, v_snd_1060_);
return v___x_1061_;
}
}
LEAN_EXPORT lean_object* lp_semantics___private_Process_0__PS_undo_match__1_splitter(lean_object* v_motive_1062_, lean_object* v_x_1063_, lean_object* v_h__1_1064_){
_start:
{
lean_object* v_fst_1065_; lean_object* v_snd_1066_; lean_object* v___x_1067_; 
v_fst_1065_ = lean_ctor_get(v_x_1063_, 0);
lean_inc(v_fst_1065_);
v_snd_1066_ = lean_ctor_get(v_x_1063_, 1);
lean_inc(v_snd_1066_);
lean_dec_ref(v_x_1063_);
v___x_1067_ = lean_apply_2(v_h__1_1064_, v_fst_1065_, v_snd_1066_);
return v___x_1067_;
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

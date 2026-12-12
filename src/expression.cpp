/***************************************************************************
 *            src/expression.cpp
 *
 *  Copyright  2009-20  Pieter Collins
 *
 ****************************************************************************/

/*
 *  This file is part of Ariadne Symbolic.
 *
 *  Ariadne Symbolic is free software: you can redistribute it and/or modify
 *  it under the terms of the GNU General Public License as published by
 *  the Free Software Foundation, either version 3 of the License, or
 *  (at your option) any later version.
 *
 *  Ariadne Symbolic is distributed in the hope that it will be useful,
 *  but WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
 *  GNU General Public License for more details.
 *
 *  You should have received a copy of the GNU General Public License
 *  along with Ariadne Symbolic. If not, see <https://www.gnu.org/licenses/>.
 */

/** @file src/expression.cpp
 *  @brief Implement symbolic expressions and their evaluation.
 */

#include "symbolic/expression.hpp"

#include <map>
#include <stdexcept>
#include <vector>

#include "algebra/algebra.hpp"
#include "algebra/algebra_wrapper.hpp"
#include "function/formula.hpp"
#include "function/formula.tpl.hpp"
#include "function/function.hpp"
#include "function/symbolic_function.hpp"
#include "symbolic/assignment.hpp"
#include "symbolic/constant.hpp"
#include "symbolic/space.hpp"
#include "symbolic/valuation.hpp"
#include "symbolic/variable.hpp"
#include "utility/standard.hpp"

namespace Ariadne {
String evaluate(const Expression<String>& e, const Map<Identifier, Integer>& x);
}

#include "expression.tpl.hpp"
#include "symbolic/templates.tpl.hpp"

namespace Ariadne {

template<>
Expression<String>::Expression(const String& c)
    : _root(new ExpressionNode<String>(Constant<String>(c))) {}

String evaluate(const Expression<String>& e, const Map<Identifier, Integer>& x) {
    return e.node_ref().accept([&x](auto en) -> String {
        if constexpr (IncompatibleEvaluationVariable<decltype(en), Integer>::value) {
            ARIADNE_THROW(std::runtime_error, "evaluate_as(Variable,Map)",
                          "Variable " << en << " cannot be evaluated with a valuation of a different value type.");
        } else {
            return evaluate_as<String>(en, x);
        }
    });
}

template<class T>
Expression<T>::operator ElementaryAlgebra<Real>() const
    requires Same<T, Real>
{
    return ElementaryAlgebra<Real>(new ElementaryAlgebraWrapper<Expression<Real>, Real>(*this));
}

template<class T>
Writer<Expression<T>> Expression<T>::_default_writer = Writer<Expression<T>>(OperatorExpressionWriter());

template class Expression<Boolean>;
template class Expression<Kleenean>;
template class Expression<String>;
template class Expression<Integer>;
template class Expression<Real>;
template const Expression<Real>& Expression<Kleenean>::cmp1<Real>(Real*) const;
template const Expression<Real>& Expression<Kleenean>::cmp2<Real>(Real*) const;

template Bool identical<RealVector>(const Expression<RealVector>& e1, const Expression<RealVector>& e2);
template Bool before<Real>(const Expression<Real>& e1, const Expression<Real>& e2);
template Bool before<RealVector>(const Expression<RealVector>& e1, const Expression<RealVector>& e2);
template SizeType count_nodes<Real>(const Expression<Real>& e);
template SizeType count_distinct_nodes<Real>(const Expression<Real>& e);
template SizeType count_distinct_node_pointers<Real>(const Expression<Real>& e);

template Expression<Real> ElementaryAlgebra<Real>::extract() const;

Expression<Boolean> operator&&(const Expression<Boolean>& e1, const Expression<Boolean>& e2) {
    return make_expression<Boolean>(AndOp(), e1, e2);
}
Expression<Boolean> operator||(const Expression<Boolean>& e1, const Expression<Boolean>& e2) {
    return make_expression<Boolean>(OrOp(), e1, e2);
}
Expression<Boolean> operator!(const Expression<Boolean>& e) {
    return make_expression<Boolean>(NotOp(), e);
}

Expression<Kleenean> operator&&(const Expression<Kleenean>& e1, const Expression<Kleenean>& e2) {
    return make_expression<Kleenean>(AndOp(), e1, e2);
}
Expression<Kleenean> operator||(const Expression<Kleenean>& e1, const Expression<Kleenean>& e2) {
    return make_expression<Kleenean>(OrOp(), e1, e2);
}
Expression<Kleenean> operator!(const Expression<Kleenean>& e) {
    return make_expression<Kleenean>(NotOp(), e);
}

Expression<Boolean> operator==(Variable<String> v1, const String& s2) {
    return make_expression<Boolean>(Equal(), Expression<String>(v1), Expression<String>::constant(s2));
}
Expression<Boolean> operator!=(Variable<String> v1, const String& s2) {
    return make_expression<Boolean>(Unequal(), Expression<String>(v1), Expression<String>::constant(s2));
}

Expression<Boolean> operator==(const Expression<Integer>& e1, const Expression<Integer>& e2) {
    return make_expression<Boolean>(Equal(), e1, e2);
}
Expression<Boolean> operator!=(const Expression<Integer>& e1, const Expression<Integer>& e2) {
    return make_expression<Boolean>(Unequal(), e1, e2);
}
Expression<Boolean> operator>=(const Expression<Integer>& e1, const Expression<Integer>& e2) {
    return make_expression<Boolean>(Geq(), e1, e2);
}
Expression<Boolean> operator<=(const Expression<Integer>& e1, const Expression<Integer>& e2) {
    return make_expression<Boolean>(Leq(), e1, e2);
}
Expression<Boolean> operator>(const Expression<Integer>& e1, const Expression<Integer>& e2) {
    return make_expression<Boolean>(Gtr(), e1, e2);
}
Expression<Boolean> operator<(const Expression<Integer>& e1, const Expression<Integer>& e2) {
    return make_expression<Boolean>(Less(), e1, e2);
}

Expression<Integer> operator+(const Expression<Integer>& e) {
    return make_expression<Integer>(Pos(), e);
}
Expression<Integer> operator-(const Expression<Integer>& e) {
    return make_expression<Integer>(Neg(), e);
}
Expression<Integer> operator+(const Expression<Integer>& e1, const Expression<Integer>& e2) {
    return make_expression<Integer>(Add(), e1, e2);
}
Expression<Integer> operator-(const Expression<Integer>& e1, const Expression<Integer>& e2) {
    return make_expression<Integer>(Sub(), e1, e2);
}
Expression<Integer> operator*(const Expression<Integer>& e1, const Expression<Integer>& e2) {
    return make_expression<Integer>(Mul(), e1, e2);
}

Expression<Integer>& operator+=(Expression<Integer>& e1, const Expression<Integer>& e2) {
    return e1 = e1 + e2;
}
Expression<Integer>& operator-=(Expression<Integer>& e1, const Expression<Integer>& e2) {
    return e1 = e1 - e2;
}
Expression<Integer>& operator*=(Expression<Integer>& e1, const Expression<Integer>& e2) {
    return e1 = e1 * e2;
}

Expression<Kleenean> sgn(const Expression<Real>& e) {
    return make_expression<Kleenean>(Sgn(), e);
}

Expression<Kleenean> operator==(const Expression<Real>& e1, const Expression<Real>& e2) {
    return make_expression<Kleenean>(Equal(), e1, e2);
}
Expression<Kleenean> operator!=(const Expression<Real>& e1, const Expression<Real>& e2) {
    return make_expression<Kleenean>(Unequal(), e1, e2);
}
Expression<Kleenean> operator>=(const Expression<Real>& e1, const Expression<Real>& e2) {
    return make_expression<Kleenean>(Geq(), e1, e2);
}
Expression<Kleenean> operator<=(const Expression<Real>& e1, const Expression<Real>& e2) {
    return make_expression<Kleenean>(Leq(), e1, e2);
}
Expression<Kleenean> operator>(const Expression<Real>& e1, const Expression<Real>& e2) {
    return make_expression<Kleenean>(Gtr(), e1, e2);
}
Expression<Kleenean> operator<(const Expression<Real>& e1, const Expression<Real>& e2) {
    return make_expression<Kleenean>(Less(), e1, e2);
}

Expression<Real> operator+(const Expression<Real>& e) {
    return make_expression<Real>(Pos(), e);
}
Expression<Real> operator-(const Expression<Real>& e) {
    return make_expression<Real>(Neg(), e);
}
Expression<Real> operator+(const Expression<Real>& e1, const Expression<Real>& e2) {
    return make_expression<Real>(Add(), e1, e2);
}
Expression<Real> operator-(const Expression<Real>& e1, const Expression<Real>& e2) {
    return make_expression<Real>(Sub(), e1, e2);
}
Expression<Real> operator*(const Expression<Real>& e1, const Expression<Real>& e2) {
    return make_expression<Real>(Mul(), e1, e2);
}
Expression<Real> operator/(const Expression<Real>& e1, const Expression<Real>& e2) {
    return make_expression<Real>(Div(), e1, e2);
}

Expression<Real>& operator+=(Expression<Real>& e1, const Expression<Real>& e2) {
    return e1 = e1 + e2;
}
Expression<Real>& operator-=(Expression<Real>& e1, const Expression<Real>& e2) {
    return e1 = e1 - e2;
}
Expression<Real>& operator*=(Expression<Real>& e1, const Expression<Real>& e2) {
    return e1 = e1 * e2;
}
Expression<Real>& operator/=(Expression<Real>& e1, const Expression<Real>& e2) {
    return e1 = e1 / e2;
}

Expression<Real> add(const Expression<Real>& e1, const Expression<Real>& e2) {
    return make_expression<Real>(Add(), e1, e2);
}
Expression<Real> sub(const Expression<Real>& e1, const Expression<Real>& e2) {
    return make_expression<Real>(Sub(), e1, e2);
}
Expression<Real> mul(const Expression<Real>& e1, const Expression<Real>& e2) {
    return make_expression<Real>(Mul(), e1, e2);
}
Expression<Real> div(const Expression<Real>& e1, const Expression<Real>& e2) {
    return make_expression<Real>(Div(), e1, e2);
}
Expression<Real> pow(const Expression<Real>& e, Int n) {
    return make_expression<Real>(Pow(), e, n);
}

Expression<Real> nul(const Expression<Real>&) {
    return make_expression<Real>(Real(0));
}
Expression<Real> pos(const Expression<Real>& e) {
    return make_expression<Real>(Pos(), e);
}
Expression<Real> neg(const Expression<Real>& e) {
    return make_expression<Real>(Neg(), e);
}
Expression<Real> rec(const Expression<Real>& e) {
    return make_expression<Real>(Rec(), e);
}
Expression<Real> sqr(const Expression<Real>& e) {
    return make_expression<Real>(Sqr(), e);
}
Expression<Real> hlf(const Expression<Real>& e) {
    return make_expression<Real>(Hlf(), e);
}
Expression<Real> sqrt(const Expression<Real>& e) {
    return make_expression<Real>(Sqrt(), e);
}
Expression<Real> exp(const Expression<Real>& e) {
    return make_expression<Real>(Exp(), e);
}
Expression<Real> log(const Expression<Real>& e) {
    return make_expression<Real>(Log(), e);
}
Expression<Real> sin(const Expression<Real>& e) {
    return make_expression<Real>(Sin(), e);
}
Expression<Real> cos(const Expression<Real>& e) {
    return make_expression<Real>(Cos(), e);
}
Expression<Real> tan(const Expression<Real>& e) {
    return make_expression<Real>(Tan(), e);
}
Expression<Real> tanh(const Expression<Real>& e) {
    return make_expression<Real>(Tanh(), e);
}
// The elementary numerical activations are defined in Numeric. These are
// symbolic compositions of existing Expression<Real> elementary operators,
// not reimplementations of numeric sigmoid or softplus.
Expression<Real> sigmoid(const Expression<Real>& e) {
    return rec(Expression<Real>(1) + exp(-e));
}
Expression<Real> softplus(const Expression<Real>& e) {
    return log(Expression<Real>(1) + exp(e));
}
Expression<Real> asin(const Expression<Real>& e) {
    return make_expression<Real>(Asin(), e);
}
Expression<Real> acos(const Expression<Real>& e) {
    return make_expression<Real>(Acos(), e);
}
Expression<Real> atan(const Expression<Real>& e) {
    return make_expression<Real>(Atan(), e);
}

Expression<Real> max(const Expression<Real>& e1, const Expression<Real>& e2) {
    return make_expression<Real>(Max(), e1, e2);
}
Expression<Real> min(const Expression<Real>& e1, const Expression<Real>& e2) {
    return make_expression<Real>(Min(), e1, e2);
}
Expression<Real> abs(const Expression<Real>& e) {
    return make_expression<Real>(Abs(), e);
}

Expression<RealVector> operator+(const Expression<RealVector>& e1, const Expression<RealVector>& e2) {
    return make_expression<RealVector>(Add(), e1, e2);
}
Expression<RealVector> operator-(const Expression<RealVector>& e1, const Expression<RealVector>& e2) {
    return make_expression<RealVector>(Sub(), e1, e2);
}
Expression<RealVector> operator*(const Expression<Real>& e1, const Expression<RealVector>& e2) {
    return make_expression<RealVector>(Mul(), e1, e2);
}
Expression<RealVector> operator*(const Expression<RealVector>& e1, const Expression<Real>& e2) {
    return make_expression<RealVector>(Mul(), e1, e2);
}
Expression<RealVector> operator/(const Expression<RealVector>& e1, const Expression<Real>& e2) {
    return make_expression<RealVector>(Div(), e1, e2);
}

Expression<RealVector>::Expression(RealVector v)
    : _root(new ExpressionNode<T>(Constant<T>(v))) {}
Expression<RealVector>::Expression(Constant<RealVector> cnst)
    : Expression(std::make_shared<ExpressionNode<T>>(cnst)) {}
Expression<RealVector>::Expression(Variable<RealVector> var)
    : Expression(std::make_shared<ExpressionNode<T>>(var)) {}
Expression<RealVector>::Expression(Vector<Expression<Real>> ve)
    : _root(std::make_shared<ExpressionNode<T>>(ve)) {}
Expression<RealVector>::Expression(RealVariables vars)
    : Expression(Vector<Expression<Real>>(vars)) {}
Expression<RealVector>::Expression(InitializerList<Expression<Real>> vars)
    : Expression(Vector<Expression<Real>>(vars)) {}
Bool Expression<RealVector>::is_application() const {
    return std::holds_alternative<FunctionApplication<RealVector>>(this->node_ref());
}
Operator Expression<RealVector>::op() const {
    return this->node_ptr()->op();
}
SizeType Expression<RealVector>::size() const {
    return this->node_ref().accept([](auto en) { return _size_impl(en); });
}
Expression<Real> Expression<RealVector>::get(SizeType i) const {
    if (this->is_application() && i >= this->size()) {
        throw std::out_of_range("Function application component index");
    }
    return make_expression<Real>(OperatorType<Real(RealVector, SizeType)>(Get()), *this, i);
}
namespace {

template<class R>
Expression<R> make_application(const Function<EffectiveTag, R(RealVector)>& f, const Expression<RealVector>& argument) {
    if (f.raw_pointer() == nullptr || f.argument_size() != argument.size()) {
        throw std::invalid_argument("Invalid Function application dimensions or null function");
    }
    return Expression<R>(std::make_shared<ExpressionNode<R>>(FunctionApplication<R>{f, argument}));
}

template<class R>
const FunctionApplication<R>& application_node(const Expression<R>& e) {
    const auto* app = std::get_if<FunctionApplication<R>>(&e.node_ref());
    if (app == nullptr) {
        throw std::invalid_argument("Not a direct Function application");
    }
    return *app;
}

} // namespace

Real evaluate_application(const FunctionApplication<Real>& app, const Map<Identifier, Real>& values) {
    return app.function(evaluate(app.argument, values));
}

RealVector evaluate_application(const FunctionApplication<RealVector>& app, const Map<Identifier, Real>& values) {
    return app.function(evaluate(app.argument, values));
}

Expression<Real> apply(const EffectiveScalarMultivariateFunction& f, const Expression<RealVector>& argument) {
    return make_application<Real>(f, argument);
}

Expression<RealVector> apply(const EffectiveVectorMultivariateFunction& f, const Expression<RealVector>& argument) {
    return make_application<RealVector>(f, argument);
}

EffectiveScalarMultivariateFunction application_function(const Expression<Real>& e) {
    return application_node(e).function;
}

EffectiveVectorMultivariateFunction application_function(const Expression<RealVector>& e) {
    return application_node(e).function;
}

Expression<RealVector> application_argument(const Expression<Real>& e) {
    return application_node(e).argument;
}

Expression<RealVector> application_argument(const Expression<RealVector>& e) {
    return application_node(e).argument;
}

Set<UntypedVariable> Expression<RealVector>::arguments() const {
    return this->node_ref().accept([](auto s) { return _arguments(s); });
}
Expression<RealVector> nul(Expression<RealVector> e) {
    return make_expression<RealVector>(Nul(), e);
}
Expression<RealVector> pos(Expression<RealVector> e) {
    return make_expression<RealVector>(Pos(), e);
}
Expression<RealVector> neg(Expression<RealVector> e) {
    return make_expression<RealVector>(Neg(), e);
}
Expression<RealVector> add(Expression<RealVector> e1, Expression<RealVector> e2) {
    return make_expression<RealVector>(Add(), e1, e2);
}
Expression<RealVector> sub(Expression<RealVector> e1, Expression<RealVector> e2) {
    return make_expression<RealVector>(Sub(), e1, e2);
}
Expression<RealVector> mul(Expression<Real> e1, Expression<RealVector> e2) {
    return make_expression<RealVector>(Mul(), e1, e2);
}
Expression<RealVector> mul(Expression<RealVector> e1, Expression<Real> e2) {
    return make_expression<RealVector>(Mul(), e1, e2);
}
Expression<RealVector> div(Expression<RealVector> e1, Expression<Real> e2) {
    return make_expression<RealVector>(Div(), e1, e2);
}

OutputStream& Expression<RealVector>::_write(OutputStream& os) const {
    auto writer = OperationExpressionWriter();
    return os << writer(*this);
}

template String evaluate(const Expression<String>& e, const Valuation<String>& x);
template Integer evaluate(const Expression<Integer>& e, const Valuation<Integer>& x);
template Real evaluate(const Expression<Real>& e, const Valuation<Real>& x);
template Boolean evaluate(const Expression<Boolean>& e, const Valuation<String>& x);
template Boolean evaluate(const Expression<Boolean>& e, const Valuation<Integer>& x);
template Kleenean evaluate(const Expression<Kleenean>& e, const Valuation<Real>& x);
template RealVector evaluate(const Expression<RealVector>& e, const Valuation<Real>& x);

template String evaluate(const Expression<String>&, const Map<Identifier, String>&);
template Integer evaluate(const Expression<Integer>&, const Map<Identifier, Integer>&);
template Real evaluate(const Expression<Real>&, const Map<Identifier, Real>&);
template RealVector evaluate(const Expression<RealVector>&, const Map<Identifier, Real>&);

template Set<Identifier> arguments(const Expression<Boolean>& e);
template Set<Identifier> arguments(const Expression<Kleenean>& e);
template Set<Identifier> arguments(const Expression<Real>& e);

template Expression<Kleenean> substitute(const Expression<Kleenean>& e, const Variable<Kleenean>& v, const Kleenean& c);
template Expression<Kleenean> substitute(const Expression<Kleenean>& e, const Variable<Real>& v, const Real& c);
template Expression<Real> substitute(const Expression<Real>& e, const Variable<Real>& v, const Real& c);
template Expression<Real> substitute(const Expression<Real>& e, const Variable<Real>& v, const Expression<Real>& c);
template Expression<Vector<Real>> substitute(const Expression<Vector<Real>>& e, const Variable<Real>& v, const Real& c);
template Expression<Vector<Real>> substitute(const Expression<Vector<Real>>& e, const Variable<Real>& v, const Expression<Real>& c);
template Expression<Real> substitute(const Expression<Real>& e, const List<Assignment<Variable<Real>, Expression<Real>>>& c);
template Vector<Expression<Real>> substitute(const Vector<Expression<Real>>& e, const List<Assignment<Variable<Real>, Expression<Real>>>& c);
template Expression<Kleenean> substitute(const Expression<Kleenean>& e, const List<Assignment<Variable<Real>, Expression<Real>>>& c);

template Expression<Real> simplify(const Expression<Real>& e);
template Expression<RealVector> simplify(const Expression<RealVector>& e);
template Expression<Kleenean> simplify(const Expression<Kleenean>& e);

template Void eliminate_common_subexpressions(Expression<Real>&);
template Void eliminate_common_subexpressions(Vector<Expression<Real>>&);

template<class VIS, class A, class... OPS>
decltype(auto) visit_symbolic(VIS vis, Symbolic<OperatorVariant<OPS...>, A> s) {
    return s.op().accept([&s, &vis](auto op) { return vis(op, s.arg()); });
}
template<class VIS, class A1, class A2, class... OPS>
decltype(auto) visit_symbolic(VIS vis, Symbolic<OperatorVariant<OPS...>, A1, A2> s) {
    return s.op().accept([&s, &vis](auto op) { return vis(op, s.arg1(), s.arg2()); });
}

namespace {
using RE = Expression<Real>;
using KE = Expression<Kleenean>;

RE _indicator(Sgn, RE e, Sign sign) {
    if (sign == Sign::POSITIVE) {
        return e;
    } else {
        return -e;
    }
}
RE _indicator(Geq, RE e1, RE e2, Sign sign) {
    if (sign == Sign::POSITIVE) {
        return e1 - e2;
    } else {
        return e2 - e1;
    }
}
RE _indicator(Gtr, RE e1, RE e2, Sign sign) { return _indicator(Geq(), e1, e2, sign); }
RE _indicator(Leq, RE e1, RE e2, Sign sign) { return _indicator(Geq(), e1, e2, -sign); }
RE _indicator(Less, RE e1, RE e2, Sign sign) { return _indicator(Leq(), e1, e2, sign); }

RE _indicator(AndOp, KE e1, KE e2, Sign sign) { return min(indicator(e1, sign), indicator(e2, sign)); }
RE _indicator(OrOp, KE e1, KE e2, Sign sign) { return max(indicator(e1, sign), indicator(e2, sign)); }
RE _indicator(NotOp, KE e, Sign sign) { return neg(indicator(e, sign)); }

Expression<Real> indicator(ConstantExpressionNode<Kleenean> e, Sign sign) {
    Kleenean value = (sign == Sign::POSITIVE ? e.value() : !e.value());
    ValidatedKleenean checked_value = value.check(Effort::get_default());
    if (definitely(checked_value)) {
        return Expression<Real>::constant(+1);
    } else if (not possibly(checked_value)) {
        return Expression<Real>::constant(-1);
    } else {
        return Expression<Real>::constant(0);
    }
}
Expression<Real> indicator(UnaryExpressionNode<Kleenean> e, Sign sign) {
    return e.op().accept([&](auto op) { return _indicator(op, e.arg(), sign); });
}
Expression<Real> indicator(BinaryExpressionNode<Kleenean> e, Sign sign) {
    return e.op().accept([&](auto op) { return _indicator(op, e.arg1(), e.arg2(), sign); });
}
Expression<Real> indicator(UnaryExpressionNode<Kleenean, Real> e, Sign sign) {
    return e.op().accept([&](auto op) { return _indicator(op, e.arg(), sign); });
}
Expression<Real> indicator(BinaryExpressionNode<Kleenean, Real, Real> e, Sign sign) {
    return e.op().accept([&](auto op) -> Expression<Real> {
        if constexpr (Same<decltype(op), Equal> || Same<decltype(op), Unequal>) {
            ARIADNE_FAIL_MSG("Cannot compute indicator function of expression " << op(e.arg1(), e.arg2()));
        } else {
            return _indicator(op, e.arg1(), e.arg2(), sign);
        }
    });
}
} // namespace

Expression<Real> indicator(Expression<Kleenean> e, Sign sign) {
    return e.node_ref().accept([&](auto en) -> Expression<Real> {
        if constexpr (Same<decltype(en), Variable<Kleenean>>) {
            ARIADNE_FAIL_MSG("Cannot compute indicator function of expression " << en);
        } else {
            return indicator(en, sign);
        }
    });
}

template Bool is_constant(const Expression<Real>&, const Real&);
template Bool is_constant(const Expression<Kleenean>&, const Kleenean&);

template Bool is_variable(const Expression<Real>&, const Variable<Real>&);
template Bool identical(const Expression<Real>&, const Expression<Real>&);
template Bool identical(const Expression<Kleenean>&, const Expression<Kleenean>&);

template Bool is_constant_in(const Expression<Real>& e, const Set<Variable<Real>>& spc);
template Bool is_constant_in(const Expression<Vector<Real>>& e, const Set<Variable<Real>>& spc);
template Bool is_constant_in(const Vector<Expression<Real>>& e, const Set<Variable<Real>>& spc);
template Bool component_is_constant_in(const Expression<Vector<Real>>& e, SizeType i, const Set<Variable<Real>>& spc);

Bool is_affine_in(const Expression<Real>& e, const Set<Variable<Real>>& spc) {
    return e.node_ref().accept([&spc](auto en) { return is_affine_in(en, spc); });
}

Bool is_affine_in(const Vector<Expression<Real>>& e, const Set<Variable<Real>>& spc) {
    for (auto i: range(e.size())) {
        if (not is_affine_in(e[i], spc))
            return false;
    }
    return true;
}
Bool is_affine_in(const Expression<Vector<Real>>& ve, const Set<Variable<Real>>& spc) {
    return ve.node_ref().accept([&spc](auto en) { return is_affine_in(en, spc); });
}

namespace {
Bool is_polynomial_in(
    const Symbolic<OperatorVariant<Get>, Expression<RealVector>, SizeType>& s,
    const Set<Variable<Real>>& spc) {
    const auto component = simplify_component(s.vec(), s.ind());
    if (const auto* getter = std::get_if<IndexExpressionNode<RealVector>>(&component.node_ref())) {
        if (getter->vec().is_application()) {
            return is_constant_in(getter->vec(), spc);
        }
    }
    return Ariadne::is_polynomial_in(component, spc);
}
} // namespace

Bool is_polynomial_in(const Expression<Real>& e, const Set<Variable<Real>>& spc) {
    return e.node_ref().accept([&spc](auto en) { return is_polynomial_in(en, spc); });
}

Bool is_polynomial_in(const Vector<Expression<Real>>& e, const Set<Variable<Real>>& spc) {
    for (auto i: range(e.size())) {
        if (not is_polynomial_in(e[i], spc))
            return false;
    }
    return true;
}

Bool is_constant_in(const Expression<Real>& e, const Variable<Real>& var) { return is_constant_in(e, Set<RealVariable>{var}); }

namespace {
typedef Expression<Real> RE;
typedef const Expression<Real>& REcr;
typedef const Variable<Real>& RVcr;
typedef const Constant<Real>& RCcr;

inline Bool _is_additive_in_impl(Add, REcr e1, REcr e2, RVcr var) {
    return (is_additive_in(e1, var) && is_constant_in(e2, var)) || (is_constant_in(e1, var) && is_additive_in(e2, var));
}
inline Bool _is_additive_in_impl(Sub, REcr e1, REcr e2, RVcr var) {
    return is_additive_in(e1, var) && is_constant_in(e2, var);
}
inline Bool _is_additive_in_impl(Variant<Mul, Div, Max, Min>, REcr, REcr, RVcr) { return false; }
template<class... OPS>
inline Bool _is_additive_in_impl(const OperatorVariant<OPS...>& ops, REcr e1, REcr e2, RVcr var) {
    return ops.accept([&](auto op) { return _is_additive_in_impl(op, e1, e2, var); });
}

inline Bool _is_additive_in(RCcr, RVcr) { return true; }
inline Bool _is_additive_in(RVcr, RVcr) { return true; }
inline Bool _is_additive_in(const FunctionApplication<Real>& app, RVcr var) {
    return is_constant_in(app, Set<RealVariable>{var});
}
template<class OP>
inline Bool _is_additive_in(const Symbolic<OP, RE>&, RVcr) { return false; }
template<class OP>
inline Bool _is_additive_in(const Symbolic<OP, RE, RE>& e, RVcr var) { return _is_additive_in_impl(e._op, e._arg1, e._arg2, var); }
template<class OP>
    requires AGraded<OP>
inline Bool _is_additive_in(const Symbolic<OP, RE, Int>&, RVcr) { return false; }
template<class OP>
    requires AGetter<OP>
inline Bool _is_additive_in(const Symbolic<OP, Expression<RealVector>, SizeType>& s, RVcr var) {
    const auto component = simplify_component(s.vec(), s.ind());
    if (const auto* getter = std::get_if<IndexExpressionNode<RealVector>>(&component.node_ref())) {
        if (getter->vec().is_application()) {
            return is_constant_in(getter->vec(), Set<RealVariable>{var});
        }
    }
    return is_additive_in(component, var);
}
} // namespace

Bool is_additive_in(const Expression<Real>& e, const Variable<Real>& var) {
    return e.node_ref().accept([&](auto en) { return _is_additive_in(en, var); });
}

Bool is_additive_in(const Vector<Expression<Real>>& ev, const Set<Variable<Real>>& spc) {
    // We treat the vector of expressions as additive in spc if each variable in spc appears at most once in all expressions,
    // with a constant value of 1
    // (FIXME: this simplifies the case of a constant multiplier, for which would need to rescale the variable)
    // (FIXME: more generally, this simplifies the case of a diagonalisable matrix of constant multipliers)

    for (auto v: spc) {
        Bool already_found = false;
        for (auto i: range(ev.size())) {
            const Expression<Real>& e = ev[i];
            if (not is_constant_in(e, v)) {
                if (already_found) {
                    return false;
                } else {
                    already_found = true;
                    if (not is_additive_in(e, v)) {
                        return false;
                    }
                }
            }
        }
    }
    return true;
}

namespace {

Bool opposite(BinaryComparisonOperator ops1, BinaryComparisonOperator ops2) {
    OperatorCode c1 = ops1.code();
    OperatorCode c2 = ops2.code();
    if (c1 == OperatorCode::GEQ) {
        return c2 == OperatorCode::LEQ;
    }
    if (c1 == OperatorCode::LEQ) {
        return c2 == OperatorCode::GEQ;
    }
    if (c1 == OperatorCode::GT) {
        return c2 == OperatorCode::LT;
    }
    if (c1 == OperatorCode::LT) {
        return c2 == OperatorCode::GT;
    }
    return false;
}
Bool identical(BinaryComparisonOperator ops1, BinaryComparisonOperator ops2) {
    return ops1.code() == ops2.code();
}
} // namespace

Bool opposite(Expression<Kleenean> e1, Expression<Kleenean> e2) {
    auto* e1cp = std::get_if<BinaryExpressionNode<Kleenean, Real>>(&e1.node_ref());
    auto* e2cp = std::get_if<BinaryExpressionNode<Kleenean, Real>>(&e2.node_ref());

    if (e1cp && e2cp) {
        if (identical(e1cp->op(), e2cp->op())) {
            return identical(e1cp->arg1(), e2cp->arg2()) && identical(e1cp->arg2(), e2cp->arg1());
        } else if (opposite(e1cp->op(), e2cp->op())) {
            return identical(e1cp->arg1(), e2cp->arg1()) && identical(e1cp->arg2(), e2cp->arg2());
        }
    }
    return false;
}

namespace {
Expression<Real> derivative(const Constant<Real>&, Variable<Real>) { return Expression<Real>(Real(0)); }
Expression<Real> derivative(const Variable<Real>& e, Variable<Real> v) { return Expression<Real>(Real(e == v ? 1 : 0)); }

Expression<Real> derivative(const FunctionApplication<Real>& app, Variable<Real> v) {
    Expression<Real> result(0);
    for (SizeType i = 0; i != app.argument.size(); ++i) {
        const auto darg = simplify(derivative(simplify_component(app.argument, i), v));
        if (not is_constant(darg, Real(0))) {
            result = result + apply(app.function.derivative(i), app.argument) * darg;
        }
    }
    return simplify(result);
}

Expression<Real> derivative(const IndexExpressionNode<RealVector>& getter, Variable<Real> v) {
    const auto component = simplify_component(getter.vec(), getter.ind());
    const auto* projected = std::get_if<IndexExpressionNode<RealVector>>(&component.node_ref());
    if (projected != nullptr) {
        const auto* app = std::get_if<FunctionApplication<RealVector>>(&projected->vec().node_ref());
        if (app != nullptr) {
            Expression<Real> result(0);
            for (SizeType i = 0; i != app->argument.size(); ++i) {
                const auto darg = simplify(derivative(simplify_component(app->argument, i), v));
                if (not is_constant(darg, Real(0))) {
                    result = result + apply(app->function.derivative(i), app->argument)[projected->ind()] * darg;
                }
            }
            return simplify(result);
        }
    }
    return derivative(component, v);
}
} // namespace

Expression<Real> derivative(const Expression<Real>& e, Variable<Real> v) {
    return e.node_ref().accept([&v](auto en) { return derivative(en, v); });
}

namespace {

using Y = EffectiveNumber;
using F = Formula<Y>;
using S = EffectiveScalarMultivariateFunction;
using V = EffectiveVectorMultivariateFunction;
using Joined = JoinedFunction<EffectiveTag, EuclideanDomain, EuclideanDomain, EuclideanDomain>;

// Each retained application is evaluated once and appends its complete
// result to the intermediate coordinate vector. Later formulae refer to
// those coordinates. No Formula call is made on an opaque Function in
// preserving mode. Ordinary elementary expressions still use a Formula DAG.
class ExpressionCompiler {
    const Map<Identifier, SizeType> _indices;
    const bool _preserve;
    SizeType _size;
    V _state;
    bool _has_stages = false;
    std::map<const ExpressionNode<Real>*, F> _cache;
    std::vector<Expression<Real>> _owners;

    template<class R>
    struct Record {
        FunctionApplication<R> application;
        Vector<F> outputs;
    };
    std::vector<Record<Real>> _scalar_apps;
    std::vector<Record<RealVector>> _vector_apps;

    Vector<F> append(const V& application) {
        const auto offset = _size;
        const auto count = application.result_size();
        const auto identity = V::identity(offset);
        const V stage(Joined(identity, application));
        if (_has_stages) {
            _state = compose(stage, _state);
        } else {
            _state = stage;
            _has_stages = true;
        }
        _size += count;
        Vector<F> result(count);
        for (SizeType i = 0; i != count; ++i) {
            result[i] = F::coordinate(offset + i);
        }
        return result;
    }

    Vector<F> application(const FunctionApplication<Real>& app) {
        for (const auto& record: _scalar_apps) {
            if (identical(record.application, app)) {
                return record.outputs;
            }
        }
        const auto args = formulae(app.argument);
        Vector<F> outputs(1u);
        if (_preserve) {
            const V inner(EuclideanDomain(_size), args);
            const S scalar = compose(app.function, inner);
            outputs = append(V(InitializerList<S>{scalar}));
        } else {
            outputs[0] = app.function(args);
        }
        _scalar_apps.push_back({app, outputs});
        return outputs;
    }

    Vector<F> application(const FunctionApplication<RealVector>& app) {
        for (const auto& record: _vector_apps) {
            if (identical(record.application, app)) {
                return record.outputs;
            }
        }
        const auto args = formulae(app.argument);
        Vector<F> outputs(app.function.result_size());
        if (_preserve) {
            const V inner(EuclideanDomain(_size), args);
            outputs = append(compose(app.function, inner));
        } else {
            outputs = app.function(args);
        }
        _vector_apps.push_back({app, outputs});
        return outputs;
    }

    F convert(const Constant<Real>& e) {
        return F::constant(e.value());
    }

    F convert(const Variable<Real>& e) {
        return F::coordinate(_indices[e.name()]);
    }

    F convert(const UnaryExpressionNode<Real>& e) {
        return make_formula<Y>(e.op(), formula(e.arg()));
    }

    F convert(const BinaryExpressionNode<Real>& e) {
        const auto left = formula(e.arg1());
        const auto right = formula(e.arg2());
        return make_formula<Y>(e.op(), left, right);
    }

    F convert(const GradedExpressionNode<Real>& e) {
        return make_formula<Y>(e.op(), formula(e.arg()), e.num());
    }

    F convert(const FunctionApplication<Real>& app) {
        const auto outputs = application(app);
        return outputs[0];
    }

    F convert(const IndexExpressionNode<RealVector>& e) {
        if (const auto* app = std::get_if<FunctionApplication<RealVector>>(&e.vec().node_ref())) {
            const auto outputs = application(*app);
            return outputs[e.ind()];
        }
        return formula(simplify_component(e.vec(), e.ind()));
    }

  public:
    ExpressionCompiler(const Map<Identifier, SizeType>& indices, SizeType size, bool preserve)
        : _indices(indices), _preserve(preserve), _size(size) {}

    F formula(const Expression<Real>& e) {
        const auto* key = e.node_raw_ptr();
        auto it = _cache.find(key);
        if (it != _cache.end()) {
            return it->second;
        }
        // Hold even temporary expressions produced during component lowering.
        _owners.push_back(e);
        const auto value = e.node_ref().accept([this](auto node) { return convert(node); });
        return _cache.emplace(key, value).first->second;
    }

    Vector<F> formulae(const Vector<Expression<Real>>& e) {
        Vector<F> outputs(e.size());
        for (SizeType i = 0; i != e.size(); ++i) {
            outputs[i] = formula(e[i]);
        }
        return outputs;
    }

    Vector<F> formulae(const Expression<RealVector>& e) {
        if (const auto* app = std::get_if<FunctionApplication<RealVector>>(&e.node_ref())) {
            return application(*app);
        }
        Vector<F> outputs(e.size());
        for (SizeType i = 0; i != e.size(); ++i) {
            outputs[i] = formula(simplify_component(e, i));
        }
        return outputs;
    }

    S compile(const F& output) const {
        const S outer(EuclideanDomain(_size), output);
        return _has_stages ? compose(outer, _state) : outer;
    }

    V compile(const Vector<F>& outputs) const {
        const V outer(EuclideanDomain(_size), outputs);
        return _has_stages ? compose(outer, _state) : outer;
    }

    EffectiveScalarUnivariateFunction compile_univariate(const F& output) const {
        if (not _has_stages) {
            return EffectiveScalarUnivariateFunction(RealDomain(), output);
        }
        const EffectiveVectorUnivariateFunction input(InitializerList<EffectiveScalarUnivariateFunction>{EffectiveScalarUnivariateFunction::identity()});
        return compose(compile(output), input);
    }

    EffectiveVectorUnivariateFunction compile_univariate(const Vector<F>& outputs) const {
        if (not _has_stages) {
            return EffectiveVectorUnivariateFunction(RealDomain(), outputs);
        }
        const EffectiveVectorUnivariateFunction input(InitializerList<EffectiveScalarUnivariateFunction>{EffectiveScalarUnivariateFunction::identity()});
        return compose(compile(outputs), input);
    }
};

} // namespace

Formula<EffectiveNumber> make_formula(
    const Expression<Real>& e,
    const Map<Identifier, SizeType>& variable_indices) {
    ExpressionCompiler compiler(variable_indices, 0u, false);
    return compiler.formula(e);
}

Formula<EffectiveNumber> make_formula(const Expression<Real>& e, const Space<Real>& spc) {
    Map<Identifier, SizeType> variable_indices = spc.indices_from_names();
    return make_formula(e, variable_indices);
}

Formula<EffectiveNumber> make_formula(const Expression<Real>& e, const Variable<Real>& var) {
    return make_formula(e, Space<Real>({var}));
}

Vector<Formula<EffectiveNumber>> make_formula(const Vector<Expression<Real>>& e, const Variable<Real>& var) {
    return make_formula(e, Space<Real>({var}));
}

Vector<Formula<EffectiveNumber>> make_formula(const Vector<Expression<Real>>& e, const Space<Real>& spc) {
    ExpressionCompiler compiler(spc.indices_from_names(), dimension(spc), false);
    return compiler.formulae(e);
}

Formula<EffectiveNumber> make_formula(const Expression<Real>& e, const List<Variable<Real>>& vars) {
    return make_formula(e, Space<Real>(vars));
}

Formula<EffectiveNumber> make_formula(const Expression<Real>& out, const List<Assignment<Variable<Real>, Expression<Real>>>& aux, const Space<Real> spc) {
    return make_formula(substitute(out, aux), spc);
}

Vector<Formula<EffectiveNumber>> make_formula(const Vector<Expression<Real>>& out, const List<Assignment<Variable<Real>, Expression<Real>>>& aux, const Space<Real> spc) {
    return make_formula(substitute(out, aux), spc);
}

EffectiveScalarUnivariateFunction make_function(const Variable<Real>& var, const Expression<Real>& expr) {
    const Space<Real> space({var});
    ExpressionCompiler compiler(space.indices_from_names(), 1u, true);
    return compiler.compile_univariate(compiler.formula(expr));
}

EffectiveVectorUnivariateFunction make_function(const Variable<Real>& var, const Vector<Expression<Real>>& expr) {
    const Space<Real> space({var});
    ExpressionCompiler compiler(space.indices_from_names(), 1u, true);
    return compiler.compile_univariate(compiler.formulae(expr));
}

EffectiveVectorUnivariateFunction make_function(const Variable<Real>& var, const Expression<RealVector>& expr) {
    const Space<Real> space({var});
    ExpressionCompiler compiler(space.indices_from_names(), 1u, true);
    return compiler.compile_univariate(compiler.formulae(expr));
}

EffectiveScalarMultivariateFunction make_function(const Space<Real>& spc, const Expression<Real>& expr) {
    ExpressionCompiler compiler(spc.indices_from_names(), dimension(spc), true);
    return compiler.compile(compiler.formula(expr));
}

EffectiveVectorMultivariateFunction make_function(const Space<Real>& spc, const Vector<Expression<Real>>& expr) {
    ExpressionCompiler compiler(spc.indices_from_names(), dimension(spc), true);
    return compiler.compile(compiler.formulae(expr));
}

EffectiveVectorMultivariateFunction make_function(const Space<Real>& spc, const Expression<RealVector>& expr) {
    ExpressionCompiler compiler(spc.indices_from_names(), dimension(spc), true);
    return compiler.compile(compiler.formulae(expr));
}

Expression<Real> make_expression(const Formula<Real>& f, const Space<Real>& s) {
    const List<RealVariable>& vars = s.variables();
    typedef ElementaryAlgebra<Real> RealElementaryAlgebra;
    RealElementaryAlgebra az(RealExpression::constant(0));
    Vector<RealElementaryAlgebra> va(vars.size(), az);
    for (SizeType i = 0; i != va.size(); ++i) {
        va[i] = RealElementaryAlgebra(RealExpression(vars[i]));
    }
    RealElementaryAlgebra fa = evaluate(f, va);
    return fa.template extract<RealExpression>();
}

Expression<Real> make_expression(const ScalarMultivariateFunction<EffectiveTag>& f, const Space<Real>& s) {
    return make_expression(make_formula(f), s);
}

template OutputStream& OperationExpressionWriter::_write(OutputStream& os, const Expression<Real>& e) const;
template OutputStream& OperationExpressionWriter::_write(OutputStream& os, const Expression<Kleenean>& e) const;
template OutputStream& OperationExpressionWriter::_write(OutputStream& os, const Expression<Integer>& e) const;
template OutputStream& OperationExpressionWriter::_write(OutputStream& os, const Expression<String>& e) const;
template OutputStream& OperationExpressionWriter::_write(OutputStream& os, const Expression<Boolean>& e) const;

template OutputStream& OperatorExpressionWriter::_write(OutputStream& os, const Expression<Real>& e) const;
template OutputStream& OperatorExpressionWriter::_write(OutputStream& os, const Expression<Kleenean>& e) const;
template OutputStream& OperatorExpressionWriter::_write(OutputStream& os, const Expression<Integer>& e) const;
template OutputStream& OperatorExpressionWriter::_write(OutputStream& os, const Expression<String>& e) const;
template OutputStream& OperatorExpressionWriter::_write(OutputStream& os, const Expression<Boolean>& e) const;

template<>
String class_name<RealVariables>() { return "RealVariables"; }
template<>
String class_name<Expression<RealVector>>() { return "Expression<Vector<Real>>"; }

} // namespace Ariadne

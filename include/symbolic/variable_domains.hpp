/***************************************************************************
 *            symbolic/variable_domains.hpp
 *
 *  Copyright  2011-26  Pieter Collins, Luca Geretti
 *
 ****************************************************************************/

/** @file symbolic/variable_domains.hpp
 *  @brief Variable-indexed intervals, points and boxes independent of Expression Set.
 */

#ifndef ARIADNE_SYMBOLIC_VARIABLE_DOMAINS_HPP
#define ARIADNE_SYMBOLIC_VARIABLE_DOMAINS_HPP

#include "geometry/box.hpp"
#include "geometry/point.hpp"
#include "numeric/numeric.hpp"
#include "symbolic/space.hpp"
#include "utility/container.hpp"
#include "utility/macros.hpp"
#include "utility/stlio.hpp"

namespace Ariadne {

//! \ingroup SymbolicModule
//! \brief An interval range for a real variable.
template<class UB>
class VariableInterval {
    typedef decltype(-declval<UB>()) LB;

  public:
    typedef LB LowerBoundType;
    typedef UB UpperBoundType;
    typedef Interval<UB> IntervalType;

  public:
    template<class U>
        requires Constructible<UB, U>
    VariableInterval(const VariableInterval<U>& eivl)
        : VariableInterval(eivl.variable(), Interval<UB>(eivl.interval())) {}
    VariableInterval(const RealVariable& v, const IntervalType& ivl) : _variable(v), _ivl(ivl) {}
    VariableInterval(const LowerBoundType& l, const Variable<Real>& v, const UpperBoundType& u) : _variable(v), _ivl(l, u) {}
    const RealVariable& variable() const { return this->_variable; }
    const IntervalType interval() const { return this->_ivl; }
    const LowerBoundType lower_bound() const { return this->_ivl.lower_bound(); }
    const UpperBoundType upper_bound() const { return this->_ivl.upper_bound(); }
    friend OutputStream& operator<<(OutputStream& os, const VariableInterval<UB>& eivl) {
        // return os << eivl._variable << ".in(" << eivl._ivl << "\n"; }
        return os << eivl._ivl.lower_bound() << "<=" << eivl._variable << "<=" << eivl._ivl.upper_bound();
    }

  private:
    RealVariable _variable;
    IntervalType _ivl;
};

typedef VariableInterval<Real> RealVariableInterval;

//! \ingroup SymbolicModule
//! \brief An point defining values for a collection of real variables.
template<class X>
class VariablesPoint {
    Map<RealVariable, X> _vals;

  public:
    typedef X CoordinateType;
    typedef Point<X> PointType;
    typedef VariablesPoint<X> VariablesPointType;

    VariablesPoint() : _vals() {}
    VariablesPoint(const RealSpace& spc, const PointType& pt);
    VariablesPoint(const Map<RealVariable, CoordinateType>& vals) : _vals(vals) {}
    template<class XX>
        requires Constructible<X, XX>
    VariablesPoint(const VariablesPoint<XX>& ept) : _vals(ept.values()) {}
    Map<RealVariable, CoordinateType> values() const { return this->_vals; }
    Set<RealVariable> variables() const { return this->_vals.keys(); }
    const CoordinateType& operator[](const RealVariable& v) const { return this->_vals[v]; }
    PointType euclidean_set(const RealSpace& spc) const {
        return PointType(spc.dimension(), [this, &spc](SizeType i) {
            auto entry = this->_vals.find(spc[i]); ARIADNE_ASSERT_MSG(entry != this->_vals.end(),"Variable " << spc[i] << " not found in VariablesPoint."); return entry->second; });
    }
    friend OutputStream& operator<<(OutputStream& os, const VariablesPointType& ept) {
        return os << "VariablesPoint" << class_name<X>() << "( values=" << ept.values() << " )";
    }
};

template<class X>
VariablesPoint<X>::VariablesPoint(const RealSpace& spc, const Point<X>& pt) {
    ARIADNE_PRECONDITION(spc.dimension() == pt.dimension());
    for (SizeType i = 0; i != spc.dimension(); ++i) {
        this->_vals.insert(spc.variable(i), pt[i]);
    }
}

//! \ingroup SymbolicModule
//! \brief An box defining ranges for a collection of real variables.
template<class IVL>
class VariablesBox {
    typedef typename IVL::UpperBoundType UB;
    Map<RealVariable, IVL> _bnds;

  public:
    typedef IVL IntervalType;
    typedef VariableInterval<UB> VariableIntervalType;
    typedef Box<IVL> BoxType;
    typedef VariablesBox<IVL> VariablesBoxType;

    VariablesBox() : _bnds() {}
    VariablesBox(const RealSpace& spc, const Box<IVL>& bx);
    VariablesBox(const Map<RealVariable, IntervalType>& bnds) : _bnds(bnds) {}
    VariablesBox(const Set<VariableIntervalType>& bnds) : _bnds() {
        for (auto bnd: bnds) {
            this->_bnds.insert(bnd.variable(), bnd.interval());
        }
    }
    VariablesBox(const List<VariableIntervalType>& bnds) : _bnds() {
        for (auto bnd: bnds) {
            this->_bnds.insert(bnd.variable(), bnd.interval());
        }
    }
    VariablesBox(const InitializerList<VariableIntervalType>& lst) : VariablesBox(List<VariableIntervalType>(lst)) {}
    template<class I>
        requires Constructible<IVL, I>
    VariablesBox(const VariablesBox<I>& ebx) : _bnds(ebx.bounds()) {}
    const Map<RealVariable, IntervalType>& bounds() const { return this->_bnds; }
    Set<RealVariable> variables() const { return this->_bnds.keys(); }
    const IntervalType& operator[](const RealVariable& v) const { return this->_bnds[v]; }
    BoxType euclidean_set(const RealSpace& spc) const {
        return BoxType(spc.dimension(), [this, &spc](SizeType i) {auto entry = this->_bnds.find(spc[i]); ARIADNE_ASSERT_MSG(entry != this->_bnds.end(),"Variable " << spc[i] << " not found in VariablesBox."); return entry->second; });
    }
    decltype(auto) is_empty() const {
        using Result = decltype(declval<IntervalType>().is_empty());
        Result result = false;
        for (const auto& entry : _bnds) {
            result = result or entry.second.is_empty();
            if (definitely(result)) { return result; }
        }
        return result;
    }
    friend OutputStream& operator<<(OutputStream& os, const VariablesBoxType& ebx) {
        return os << "VariablesBox" << class_name<IVL>() << "( bounds=" << ebx.bounds() << " )";
    }
};

template<class IVL>
VariablesBox<IVL>::VariablesBox(const RealSpace& spc, const Box<IVL>& bx) {
    ARIADNE_PRECONDITION(spc.dimension() == bx.dimension());
    for (SizeType i = 0; i != spc.dimension(); ++i) {
        this->_bnds.insert(spc.variable(i), bx[i]);
    }
}

typedef VariablesBox<RealInterval> RealVariablesBox;
typedef VariablesBox<ExactIntervalType> ExactVariablesBoxType;

} // namespace Ariadne

#endif // ARIADNE_SYMBOLIC_VARIABLE_DOMAINS_HPP

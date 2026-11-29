from pyariadne_symbolic import *


def test_symbolic():
    x = RealVariable("x")
    y = RealVariable("y")
    expression = x * x + y

    derivative(expression, x)
    make_function([x, y], expression)
    # Predicate composition and variable bounds are both owned by Symbolic.
    predicate = (expression >= Real(0)) & (expression <= Real(1))
    assert str(predicate)


def test_sigmoid_softplus_expressions():
    x = RealVariable("x")
    expr = RealExpression(x)
    s = sigmoid(expr)
    p = softplus(expr)
    assert str(s) and str(p)
    assert identical(s, sigmoid(expr))
    assert identical(p, softplus(expr))
    assert str(simplify(derivative(s, x)))
    assert str(simplify(derivative(p, x)))


def test_symbolic_variable_domains():
    x = RealVariable("x")
    lower = Real(0) <= x
    upper = x <= Real(1)
    interval = lower & upper
    assert isinstance(interval, RealVariableInterval)
    assert str(interval.variable()) == str(x)
    assert str(ContinuousPredicate(lower))
    assert str(ContinuousPredicate(upper))
    assert str(RealVariablesBox({x: (0, 1)}))
    assert len(RealVariablesBox([interval])) == 1

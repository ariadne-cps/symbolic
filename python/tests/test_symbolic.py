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


def test_retained_function_application():
    x = RealVariable("x")
    y = RealVariable("y")
    scalar = make_function([x, y], x * x + 2 * y)
    arguments = RealVectorExpression([RealExpression(y) + 1, RealExpression(x)])
    expr = apply(scalar, arguments)
    assert expr.is_application()
    assert application_argument(expr) is not None
    assert identical(expr, apply(scalar, arguments))
    point = FloatDPApproximationVector([2, 3], dp)
    assert make_function([x, y], expr + 1)(point).raw().get_d() == 21
    assert make_function([x, y], derivative(expr, x))(point).raw().get_d() == 2
    assert make_function([x, y], derivative(expr, y))(point).raw().get_d() == 8

    vector = make_function([x, y], [x + y, x - y])
    result = apply(vector, RealVectorExpression([RealExpression(x), RealExpression(y)]))
    assert result.is_application() and len(result) == 2
    compiled = make_function([x, y], result)
    value = compiled(point)
    assert value[0].raw().get_d() == 5
    assert value[1].raw().get_d() == -1
    assert make_function([x, y], result[0] + result[1])(point).raw().get_d() == 4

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
    assert str(s) == "sigmoid(x)"
    assert str(p) == "softplus(x)"
    assert count_nodes(s) == count_nodes(p) == 2
    assert identical(s, sigmoid(expr))
    assert identical(p, softplus(expr))
    assert identical(simplify(derivative(s, x)), s * (1 - s))
    assert identical(simplify(derivative(p, x)), s)
    assert identical(simplify(sigmoid(expr + 0)), s)
    assert identical(simplify(softplus(expr + 0)), p)

    for precision, bounds, bounds_vector in (
        (DoublePrecision(), FloatDPBounds, FloatDPBoundsVector),
        (MultiplePrecision(128), FloatMPBounds, FloatMPBoundsVector),
    ):
        for operation, expression, slope_at_zero in (
            (tanh, tanh(expr), 1),
            (sigmoid, s, 0.25),
            (softplus, p, 0.5),
        ):
            function = make_function([x], expression)
            derived = make_function([x], simplify(derivative(expression, x)))
            for sample in (-1000, -1, 0, 1, 1000):
                value = bounds(sample, precision)
                point = bounds_vector(1, value)
                expected = operation(value)
                actual = function(point)
                assert type(actual) is bounds
                assert actual.lower().raw() == expected.lower().raw()
                assert actual.upper().raw() == expected.upper().raw()
            slope = derived(bounds_vector(1, bounds(0, precision)))
            exact_slope = bounds(exact(slope_at_zero), precision)
            assert slope.lower().raw() == exact_slope.lower().raw()
            assert slope.upper().raw() == exact_slope.upper().raw()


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

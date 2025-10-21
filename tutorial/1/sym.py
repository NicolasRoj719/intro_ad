from sympy import *

init_printing()
use_unicode = True


def example():
    x0, x1 = symbols("x0 x1")
    f = x0 * x1

    print(f"f: {f}")
    print(f"df_dx0: {diff(f, x0)}")
    print(f"df_dx1: {diff(f, x1)}")


def ex_1a():
    # TODO: Ex. 1a from "Calculus" section
    raise NotImplementedError("Implement Ex. 1a")


def ex_1b():
    # TODO: Ex. 1b from "Calculus" section
    raise NotImplementedError("Implement Ex. 1b")


if __name__ == "__main__":
    example()

    ex_1a()
    ex_1b()

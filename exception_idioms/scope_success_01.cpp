// model

void foo()
{
    operation_1();
    operation_2();
    operation_3();

    report_success();
}

void bar()
{
    operation_1();

    if (condition_1()) {
        report_success();
        return;
    }

    operation_2();

    if (condition_2()) {
        report_success();
        return;
    }

    operation_3();

    report_success();
}

void baz()
{
    ScopeSuccess guard{[]() noexcept {
        report_success();
    }};

    operation_1();

    if (condition_1())
        return;

    operation_2();

    if (condition_2())
        return;

    operation_3();
}

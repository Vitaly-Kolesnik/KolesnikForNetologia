#include "sql_query_builder.h"

#include <cassert>
#include <iostream>

using task3::AdvancedSqlSelectQueryBuilder;
using task3::SqlSelectQueryBuilder;

namespace {

void TestExampleFromTask() {
    AdvancedSqlSelectQueryBuilder query_builder;
    query_builder.AddColumns({"name", "phone"});
    query_builder.AddFrom("students");
    query_builder.AddWhereGreaterThan("id", "42");

    assert(query_builder.BuildQuery() == "SELECT name, phone FROM students WHERE id>42;");
}

void TestLessThan() {
    AdvancedSqlSelectQueryBuilder query_builder;
    query_builder.AddColumns({"name", "phone"});
    query_builder.AddFrom("students");
    query_builder.AddWhereLessThan("id", "42");

    assert(query_builder.BuildQuery() == "SELECT name, phone FROM students WHERE id<42;");
}

void TestMixedConditions() {
    // Обычные условия (=) из базового класса комбинируются с > и <.
    AdvancedSqlSelectQueryBuilder query_builder;
    query_builder.AddColumn("name");
    query_builder.AddFrom("students");
    query_builder.AddWhereGreaterThan("age", "18");
    query_builder.AddWhere("name", "John");
    query_builder.AddWhereLessThan("age", "60");

    assert(query_builder.BuildQuery() ==
           "SELECT name FROM students WHERE age>18 AND name=John AND age<60;");
}

void TestGreaterOrEqualAndLessOrEqual() {
    AdvancedSqlSelectQueryBuilder query_builder;
    query_builder.AddFrom("students");
    query_builder.AddWhereGreaterOrEqual("score", "90");
    query_builder.AddWhereLessOrEqual("score", "100");

    assert(query_builder.BuildQuery() == "SELECT * FROM students WHERE score>=90 AND score<=100;");
}

void TestBaseClassStillWorks() {
    // Базовый класс не сломан наследником.
    SqlSelectQueryBuilder query_builder;
    query_builder.AddColumns({"name", "phone"});
    query_builder.AddFrom("students");
    query_builder.AddWhere({{"name", "John"}, {"id", "42"}});

    assert(query_builder.BuildQuery() == "SELECT name, phone FROM students WHERE id=42 AND name=John;");
}

} // namespace

int main() {
    TestExampleFromTask();
    TestLessThan();
    TestMixedConditions();
    TestGreaterOrEqualAndLessOrEqual();
    TestBaseClassStillWorks();
    std::cout << "task3: all tests passed" << std::endl;
    return 0;
}

#include "sql_query_builder.h"

#include <cassert>
#include <iostream>

using task1::SqlSelectQueryBuilder;

namespace {

void TestExampleFromTask() {
    SqlSelectQueryBuilder query_builder;
    query_builder.AddColumn("name").AddColumn("phone");
    query_builder.AddFrom("students");
    query_builder.AddWhere("id", "42").AddWhere("name", "John");

    assert(query_builder.BuildQuery() == "SELECT name, phone FROM students WHERE id=42 AND name=John;");
}

void TestAnyCallOrder() {
    // Методы можно вызывать в любом порядке - запрос строится корректно.
    SqlSelectQueryBuilder query_builder;
    query_builder.AddWhere("id", "42");
    query_builder.AddFrom("students");
    query_builder.AddColumn("phone");
    query_builder.AddWhere("name", "John");
    query_builder.AddColumn("name");

    assert(query_builder.BuildQuery() == "SELECT phone, name FROM students WHERE id=42 AND name=John;");
}

void TestNoColumnsSelectsStar() {
    SqlSelectQueryBuilder query_builder;
    query_builder.AddFrom("students");
    query_builder.AddWhere("id", "42");

    assert(query_builder.BuildQuery() == "SELECT * FROM students WHERE id=42;");
}

void TestNoWhere() {
    SqlSelectQueryBuilder query_builder;
    query_builder.AddColumn("name").AddFrom("students");

    assert(query_builder.BuildQuery() == "SELECT name FROM students;");
}

void TestAddFromOverwritesTable() {
    SqlSelectQueryBuilder query_builder;
    query_builder.AddColumn("name");
    query_builder.AddFrom("students").AddFrom("teachers");

    assert(query_builder.BuildQuery() == "SELECT name FROM teachers;");
}

} // namespace

int main() {
    TestExampleFromTask();
    TestAnyCallOrder();
    TestNoColumnsSelectsStar();
    TestNoWhere();
    TestAddFromOverwritesTable();
    std::cout << "task1: all tests passed" << std::endl;
    return 0;
}

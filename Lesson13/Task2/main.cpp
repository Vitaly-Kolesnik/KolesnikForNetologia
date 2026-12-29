#include "sql_query_builder.h"

#include <cassert>
#include <iostream>

using task2::SqlSelectQueryBuilder;

namespace {

void TestExampleFromTask1() {
    SqlSelectQueryBuilder query_builder;
    query_builder.AddColumn("name").AddColumn("phone");
    query_builder.AddFrom("students");
    query_builder.AddWhere("id", "42").AddWhere("name", "John");

    assert(query_builder.BuildQuery() == "SELECT name, phone FROM students WHERE id=42 AND name=John;");
}

void TestAddColumnsVector() {
    SqlSelectQueryBuilder query_builder;
    query_builder.AddColumns({"name", "phone"});
    query_builder.AddFrom("students");
    query_builder.AddWhere("id", "42");

    assert(query_builder.BuildQuery() == "SELECT name, phone FROM students WHERE id=42;");
}

void TestAddWhereMap() {
    // std::map упорядочен по ключу, поэтому порядок условий детерминирован:
    // id идет перед name.
    SqlSelectQueryBuilder query_builder;
    query_builder.AddColumns({"name", "phone"});
    query_builder.AddFrom("students");
    query_builder.AddWhere({{"name", "John"}, {"id", "42"}});

    assert(query_builder.BuildQuery() == "SELECT name, phone FROM students WHERE id=42 AND name=John;");
}

void TestMixedWhereCalls() {
    // Одиночные AddWhere и AddWhere(map) можно комбинировать.
    SqlSelectQueryBuilder query_builder;
    query_builder.AddColumn("name");
    query_builder.AddFrom("students");
    query_builder.AddWhere("age", "20");
    query_builder.AddWhere({{"city", "Moscow"}, {"country", "RU"}});

    assert(query_builder.BuildQuery() ==
           "SELECT name FROM students WHERE age=20 AND city=Moscow AND country=RU;");
}

void TestAddColumnsMergesWithAddColumn() {
    SqlSelectQueryBuilder query_builder;
    query_builder.AddColumn("id");
    query_builder.AddColumns({"name", "phone"});
    query_builder.AddFrom("students");

    assert(query_builder.BuildQuery() == "SELECT id, name, phone FROM students;");
}

void TestNoColumnsSelectsStar() {
    SqlSelectQueryBuilder query_builder;
    query_builder.AddFrom("students");
    query_builder.AddWhere({{"id", "42"}});

    assert(query_builder.BuildQuery() == "SELECT * FROM students WHERE id=42;");
}

void TestAddFromOverwritesTable() {
    SqlSelectQueryBuilder query_builder;
    query_builder.AddColumn("name");
    query_builder.AddFrom("students").AddFrom("teachers");

    assert(query_builder.BuildQuery() == "SELECT name FROM teachers;");
}

} // namespace

int main() {
    TestExampleFromTask1();
    TestAddColumnsVector();
    TestAddWhereMap();
    TestMixedWhereCalls();
    TestAddColumnsMergesWithAddColumn();
    TestNoColumnsSelectsStar();
    TestAddFromOverwritesTable();
    std::cout << "task2: all tests passed" << std::endl;
    return 0;
}

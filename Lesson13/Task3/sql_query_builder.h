#pragma once

#include <map>
#include <string>
#include <utility>
#include <vector>

namespace task3 {

class SqlSelectQueryBuilder {
public:
    SqlSelectQueryBuilder &AddColumn(std::string column) noexcept {
        columns_.push_back(std::move(column));
        return *this;
    }

    SqlSelectQueryBuilder &AddColumns(const std::vector<std::string> &columns) noexcept {
        columns_.insert(columns_.end(), columns.begin(), columns.end());
        return *this;
    }

    SqlSelectQueryBuilder &AddFrom(std::string table) noexcept {
        table_ = std::move(table);
        return *this;
    }

    SqlSelectQueryBuilder &AddWhere(std::string key, std::string value) noexcept {
        conditions_.emplace_back(std::move(key) + "=" + std::move(value));
        return *this;
    }

    SqlSelectQueryBuilder &AddWhere(const std::map<std::string, std::string> &kv) noexcept {
        for (const auto &[key, value] : kv) {
            conditions_.emplace_back(key + "=" + value);
        }
        return *this;
    }

    std::string BuildQuery() const noexcept {
        std::string query = "SELECT ";
        if (columns_.empty()) {
            query += "*";
        } else {
            for (size_t i = 0; i < columns_.size(); ++i) {
                query += columns_[i];
                if (i + 1 != columns_.size()) {
                    query += ", ";
                }
            }
        }

        query += " FROM " + table_;

        if (!conditions_.empty()) {
            query += " WHERE ";
            for (size_t i = 0; i < conditions_.size(); ++i) {
                query += conditions_[i];
                if (i + 1 != conditions_.size()) {
                    query += " AND ";
                }
            }
        }

        query += ";";
        return query;
    }

protected:
    // Точка расширения для потомков: условие с произвольным оператором.
    void AddCondition(std::string key, std::string op, std::string value) noexcept {
        conditions_.emplace_back(std::move(key) + std::move(op) + std::move(value));
    }

private:
    std::vector<std::string> columns_;
    std::string table_;
    std::vector<std::string> conditions_;
};

class AdvancedSqlSelectQueryBuilder : public SqlSelectQueryBuilder {
public:
    AdvancedSqlSelectQueryBuilder &AddWhereGreaterThan(std::string key, std::string value) noexcept {
        AddCondition(std::move(key), ">", std::move(value));
        return *this;
    }

    AdvancedSqlSelectQueryBuilder &AddWhereLessThan(std::string key, std::string value) noexcept {
        AddCondition(std::move(key), "<", std::move(value));
        return *this;
    }

    AdvancedSqlSelectQueryBuilder &AddWhereGreaterOrEqual(std::string key, std::string value) noexcept {
        AddCondition(std::move(key), ">=", std::move(value));
        return *this;
    }

    AdvancedSqlSelectQueryBuilder &AddWhereLessOrEqual(std::string key, std::string value) noexcept {
        AddCondition(std::move(key), "<=", std::move(value));
        return *this;
    }
};

} // namespace task3

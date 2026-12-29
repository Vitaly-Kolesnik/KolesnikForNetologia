#pragma once

#include <map>
#include <string>
#include <utility>
#include <vector>

namespace task2 {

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
        conditions_.emplace_back(std::move(key), std::move(value));
        return *this;
    }

    SqlSelectQueryBuilder &AddWhere(const std::map<std::string, std::string> &kv) noexcept {
        conditions_.insert(conditions_.end(), kv.begin(), kv.end());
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
                query += conditions_[i].first + "=" + conditions_[i].second;
                if (i + 1 != conditions_.size()) {
                    query += " AND ";
                }
            }
        }

        query += ";";
        return query;
    }

private:
    std::vector<std::string> columns_;
    std::string table_;
    std::vector<std::pair<std::string, std::string>> conditions_;
};

} // namespace task2

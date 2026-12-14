#pragma once
// Tiny CSV writer. Usage:
//   CsvWriter csv("out/03_kf.csv", {"t", "x_true", "z", "x_est", "sigma"});
//   csv.row({t, x_true, z, x_est, sigma});
#include <filesystem>
#include <fstream>
#include <initializer_list>
#include <stdexcept>
#include <string>
#include <vector>

class CsvWriter {
public:
    CsvWriter(const std::string& path, const std::vector<std::string>& header)
        : cols_(header.size()) {
        const auto dir = std::filesystem::path(path).parent_path();
        if (!dir.empty()) std::filesystem::create_directories(dir);  // e.g. out/
        out_.open(path);
        if (!out_) throw std::runtime_error("cannot open " + path + " (run from the repo root)");
        out_.precision(10);
        for (size_t i = 0; i < header.size(); ++i) out_ << (i ? "," : "") << header[i];
        out_ << "\n";
    }

    void row(std::initializer_list<double> values) { row(std::vector<double>(values)); }

    void row(const std::vector<double>& values) {
        if (values.size() != cols_) throw std::runtime_error("CSV row has wrong number of columns");
        for (size_t i = 0; i < values.size(); ++i) out_ << (i ? "," : "") << values[i];
        out_ << "\n";
    }

private:
    std::ofstream out_;
    size_t cols_;
};

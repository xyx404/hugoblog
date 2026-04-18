#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <filesystem>
#include <regex>
#include <sstream>

namespace fs = std::filesystem;

// 判断一行是否为 Front Matter 分隔符 "---"
bool isSeparator(const std::string& line) {
    return line.find("---") == 0 && line.length() >= 3 && line.find_first_not_of('-') == std::string::npos;
}

// 去除行首尾空白
std::string trim(const std::string& str) {
    size_t first = str.find_first_not_of(" \t\r\n");
    if (first == std::string::npos) return "";
    size_t last = str.find_last_not_of(" \t\r\n");
    return str.substr(first, last - first + 1);
}

// 获取行的缩进空格数（假设只有空格，没有 tab）
size_t getIndent(const std::string& line) {
    size_t i = 0;
    while (i < line.length() && line[i] == ' ') ++i;
    return i;
}

// 处理 Front Matter 内容，返回转换后的行
std::vector<std::string> convertFrontMatter(const std::vector<std::string>& lines) {
    std::vector<std::string> result;
    size_t i = 0;
    const size_t n = lines.size();

    while (i < n) {
        std::string line = lines[i];
        std::string trimmed = trim(line);

        // 处理 tags: 或 categories: 的多行列表
        if (trimmed == "tags:" || trimmed == "categories:") {
            // 记录键行
            std::string keyLine = line; // 保留原始缩进
            size_t keyIndent = getIndent(line); // 键的缩进

            // 收集列表项
            std::vector<std::string> items;
            ++i; // 移到下一行

            while (i < n) {
                std::string nextLine = lines[i];
                size_t nextIndent = getIndent(nextLine);
                std::string nextTrimmed = trim(nextLine);

                // 列表项应该以 '-' 开头，且缩进至少比键多 2（或更复杂，这里简化判断）
                if (nextTrimmed.empty() || nextTrimmed[0] != '-') {
                    break; // 不是列表项，结束
                }
                // 简单要求：列表项至少比键多缩进 2 个空格（或者同一缩进级别？这里宽松处理）
                // 如果下一行缩进小于等于键缩进，可能不是该列表的子项，结束
                if (nextIndent <= keyIndent) {
                    break;
                }

                // 提取项目名称（去除开头的 '- ' 和首尾空格）
                std::string item = nextTrimmed.substr(1); // 去掉 '-'
                item = trim(item); // 去掉可能的前导空格
                if (!item.empty()) {
                    items.push_back(item);
                }
                ++i;
            }

            // 构造行内数组
            std::string arrayLine = keyLine + " [";
            for (size_t j = 0; j < items.size(); ++j) {
                if (j > 0) arrayLine += ", ";
                arrayLine += "\"" + items[j] + "\"";
            }
            arrayLine += "]";
            result.push_back(arrayLine);
            // 注意：此时 i 已经指向非列表项的第一行，继续循环处理
            continue;
        }

        // 其他行直接保留
        result.push_back(line);
        ++i;
    }
    return result;
}

// 处理单个文件
bool processFile(const fs::path& filePath) {
    std::cout << "Processing: " << filePath << std::endl;

    // 读取整个文件
    std::ifstream infile(filePath);
    if (!infile.is_open()) {
        std::cerr << "Failed to open file: " << filePath << std::endl;
        return false;
    }

    std::vector<std::string> allLines;
    std::string line;
    while (std::getline(infile, line)) {
        allLines.push_back(line);
    }
    infile.close();

    // 定位 Front Matter 区域（第一个 --- 和第二个 ---）
    size_t start = std::string::npos;
    size_t end = std::string::npos;
    for (size_t idx = 0; idx < allLines.size(); ++idx) {
        if (isSeparator(allLines[idx])) {
            if (start == std::string::npos) {
                start = idx;
            } else {
                end = idx;
                break;
            }
        }
    }

    if (start == std::string::npos || end == std::string::npos) {
        std::cout << "No Front Matter found, skipping." << std::endl;
        return true; // 没有 Front Matter，无需处理
    }

    // 提取 Front Matter 内容行（不包括分隔符）
    std::vector<std::string> fmLines(allLines.begin() + start + 1, allLines.begin() + end);

    // 转换
    std::vector<std::string> newFmLines = convertFrontMatter(fmLines);

    // 构建新文件内容
    std::vector<std::string> newAllLines;
    newAllLines.reserve(allLines.size());

    // 添加分隔符之前的内容
    newAllLines.insert(newAllLines.end(), allLines.begin(), allLines.begin() + start);

    // 添加开始分隔符
    newAllLines.push_back("---");

    // 添加转换后的 Front Matter
    newAllLines.insert(newAllLines.end(), newFmLines.begin(), newFmLines.end());

    // 添加结束分隔符
    newAllLines.push_back("---");

    // 添加分隔符之后的内容
    newAllLines.insert(newAllLines.end(), allLines.begin() + end + 1, allLines.end());

    // 写回文件
    std::ofstream outfile(filePath, std::ios::trunc);
    if (!outfile.is_open()) {
        std::cerr << "Failed to write file: " << filePath << std::endl;
        return false;
    }
    for (const auto& l : newAllLines) {
        outfile << l << "\n";
    }
    outfile.close();

    std::cout << "Updated: " << filePath << std::endl;
    return true;
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <directory> [directory2 ...]" << std::endl;
        std::cerr << "Recursively process all .md files in given directories." << std::endl;
        return 1;
    }

    for (int i = 1; i < argc; ++i) {
        fs::path root(argv[i]);
        if (!fs::exists(root) || !fs::is_directory(root)) {
            std::cerr << "Invalid directory: " << root << std::endl;
            continue;
        }

        // 递归遍历所有 .md 文件
        for (const auto& entry : fs::recursive_directory_iterator(root)) {
            if (entry.is_regular_file() && entry.path().extension() == ".md") {
                processFile(entry.path());
            }
        }
    }

    std::cout << "All done." << std::endl;
    return 0;
}
#include <iostream>
#include <fstream>
#include <string>
#include <filesystem>
#include <vector>
#include <regex>
#include <windows.h>
#include <urlmon.h>
#pragma comment(lib, "urlmon.lib")

namespace fs = std::filesystem;

// 判断文件是否存在
bool fileExists(const fs::path& p) {
    return fs::exists(p) && fs::is_regular_file(p);
}

// 判断目录中是否存在以 "featured" 为 stem 的文件
bool hasFeaturedImage(const fs::path& dir) {
    if (!fs::exists(dir) || !fs::is_directory(dir)) return false;
    for (const auto& entry : fs::directory_iterator(dir)) {
        if (entry.is_regular_file() && entry.path().stem() == "featured") {
            return true;
        }
    }
    return false;
}

// 从 URL 中提取文件名（扩展名）
std::string getExtensionFromUrl(const std::string& url) {
    std::size_t query_pos = url.find('?');
    std::string path = (query_pos == std::string::npos) ? url : url.substr(0, query_pos);
    std::size_t dot_pos = path.find_last_of('.');
    if (dot_pos != std::string::npos) {
        std::string ext = path.substr(dot_pos);
        std::size_t param_pos = ext.find('?');
        if (param_pos != std::string::npos) ext = ext.substr(0, param_pos);
        return ext;
    }
    return ".jpg"; // 默认扩展名
}

// 将 UTF-8 字符串转换为宽字符串
std::wstring utf8_to_wstring(const std::string& str) {
    if (str.empty()) return std::wstring();
    int size_needed = MultiByteToWideChar(CP_UTF8, 0, str.c_str(), (int)str.size(), NULL, 0);
    std::wstring wstrTo(size_needed, 0);
    MultiByteToWideChar(CP_UTF8, 0, str.c_str(), (int)str.size(), &wstrTo[0], size_needed);
    return wstrTo;
}

// 下载封面图片到指定目录，返回是否成功
bool downloadCover(const std::string& url, const fs::path& destDir) {
    std::string ext = getExtensionFromUrl(url);
    fs::path destPath = destDir / ("featured" + ext);

    std::wstring wurl = utf8_to_wstring(url);
    std::wstring wdest = destPath.wstring();

    HRESULT hr = URLDownloadToFileW(nullptr, wurl.c_str(), wdest.c_str(), 0, nullptr);
    if (SUCCEEDED(hr)) {
        std::cout << "下载成功: " << destPath.string() << std::endl;
        return true;
    } else {
        std::cerr << "下载失败: " << url << " (错误码: " << hr << ")" << std::endl;
        return false;
    }
}

// 处理单个 Markdown 文件：删除 cover: 行并可能下载图片
void processMarkdown(const fs::path& mdPath, const fs::path& articleDir) {
    std::ifstream inFile(mdPath);
    if (!inFile.is_open()) {
        std::cerr << "无法打开文件: " << mdPath.string() << std::endl;
        return;
    }

    std::vector<std::string> lines;
    std::string line;
    bool inFrontMatter = false;
    bool frontMatterEnded = false;
    std::string coverUrl;

    while (std::getline(inFile, line)) {
        if (!frontMatterEnded) {
            if (line == "---") {
                if (!inFrontMatter) {
                    inFrontMatter = true;
                } else {
                    inFrontMatter = false;
                    frontMatterEnded = true;
                }
            } else if (inFrontMatter) {
                std::regex coverRegex(R"(^\s*cover\s*:\s*(.+)\s*$)", std::regex::icase);
                std::smatch match;
                if (std::regex_match(line, match, coverRegex)) {
                    coverUrl = match[1].str();
                    continue; // 跳过这一行
                }
            }
        }
        lines.push_back(line);
    }
    inFile.close();

    if (!coverUrl.empty() && !hasFeaturedImage(articleDir)) {
        std::cout << "发现封面: " << coverUrl << " 在 " << mdPath.string() << std::endl;
        if (downloadCover(coverUrl, articleDir)) {
            std::ofstream outFile(mdPath);
            if (outFile.is_open()) {
                for (const auto& l : lines) outFile << l << '\n';
                outFile.close();
                std::cout << "已删除 cover 行: " << mdPath.string() << std::endl;
            } else {
                std::cerr << "无法写入文件: " << mdPath.string() << std::endl;
            }
        } else {
            std::cerr << "下载失败，保留原 cover 行。" << std::endl;
        }
    } else if (!coverUrl.empty()) {
        std::cout << "已存在 featured 图片，跳过 " << mdPath.string() << std::endl;
    } else {
        std::cout << "无 cover 设定，跳过 " << mdPath.string() << std::endl;
    }
}

// 处理一个文章目录
void processArticleDirectory(const fs::path& dir) {
    fs::path mdFile;
    for (const auto& entry : fs::directory_iterator(dir)) {
        if (entry.is_regular_file() && entry.path().extension() == ".md") {
            mdFile = entry.path();
            break;
        }
    }
    if (mdFile.empty()) {
        std::cerr << "目录中没有 Markdown 文件: " << dir.string() << std::endl;
        return;
    }

    fs::path targetPath = dir / "index.md";
    if (mdFile != targetPath) {
        fs::rename(mdFile, targetPath);
        std::cout << "重命名: " << mdFile.filename().string() << " -> index.md 于 " << dir.string() << std::endl;
    }

    processMarkdown(targetPath, dir);
}

// 处理单个 Markdown 文件（将其转换为文章目录）
void processMarkdownFile(const fs::path& mdPath) {
    fs::path parentDir = mdPath.parent_path();
    std::string stem = mdPath.stem().string();
    fs::path articleDir = parentDir / stem;

    if (!fs::exists(articleDir)) {
        fs::create_directory(articleDir);
        std::cout << "创建目录: " << articleDir.string() << std::endl;
    }

    fs::path newPath = articleDir / "index.md";
    fs::rename(mdPath, newPath);
    std::cout << "移动并重命名: " << mdPath.string() << " -> " << newPath.string() << std::endl;

    processMarkdown(newPath, articleDir);
}

int main() {
    // 设置控制台代码页为 UTF-8，以支持中文显示（若终端支持）
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    fs::path postsDir = fs::current_path() / "content" / "posts";
    if (!fs::exists(postsDir) || !fs::is_directory(postsDir)) {
        std::cerr << "错误: 找不到 content/posts/ 目录，请确保在正确的目录下运行。" << std::endl;
        return 1;
    }

    std::cout << "开始处理 " << postsDir.string() << " 下的文章..." << std::endl;

    for (const auto& entry : fs::directory_iterator(postsDir)) {
        if (entry.is_directory()) {
            std::cout << "\n处理目录: " << entry.path().string() << std::endl;
            processArticleDirectory(entry.path());
        } else if (entry.is_regular_file() && entry.path().extension() == ".md") {
            std::cout << "\n处理文件: " << entry.path().string() << std::endl;
            processMarkdownFile(entry.path());
        }
    }

    std::cout << "\n所有文章处理完毕。" << std::endl;
    return 0;
}
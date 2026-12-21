#include "Leaderboard.hpp"
#include <fstream>
#include <algorithm>

namespace tetris {

void Leaderboard::load(const std::string& path) {
    entries_.clear();
    std::ifstream in(path);
    if (!in) return;
    std::string name;
    int sc;
    while (in >> name >> sc) {
        entries_.push_back({name, sc});
    }
    std::sort(entries_.begin(), entries_.end(),
              [](auto& a, auto& b) { return a.score > b.score; });
    if (entries_.size() > 10) entries_.resize(10);
}

void Leaderboard::save(const std::string& path) const {
    std::ofstream out(path);
    for (auto& e : entries_) {
        out << e.name << " " << e.score << "\n";
    }
}

void Leaderboard::add(const std::string& name, int score) {
    entries_.push_back({name, score});
    std::sort(entries_.begin(), entries_.end(),
              [](auto& a, auto& b) { return a.score > b.score; });
    if (entries_.size() > 10) entries_.resize(10);
    save();
}

} // namespace tetris
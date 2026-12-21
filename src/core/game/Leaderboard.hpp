#pragma once
#include <vector>
#include <string>
#include "../core/Types.hpp"

namespace tetris {

class Leaderboard {
public:
    void load(const std::string& path = "leaderboard.txt");
    void save(const std::string& path = "leaderboard.txt") const;
    void add(const std::string& name, int score);
    const std::vector<LeaderboardEntry>& entries() const { return entries_; }
    bool empty() const { return entries_.empty(); }

private:
    std::vector<LeaderboardEntry> entries_;
};

} // namespace tetris
#include <vector>
#include <set>
#include <cassert>

class TimeInterval {
public:
    int start;
    int end;

    TimeInterval(int start, int end) : start(start), end(end) {}

    bool operator<(const TimeInterval& other) const {
        if (start != other.start) return start < other.start;
        return end < other.end;
    }
};

std::vector<TimeInterval> getNonOverlapingIntervals(const std::vector<TimeInterval>& intervals) {
    std::set<TimeInterval> result;
    for (const TimeInterval& interval : intervals) {
        // Overlap is not transitive, so it must be checked separately from operator<.
        auto next = result.lower_bound(interval);
        if (next != result.end() && next->start < interval.end) continue;
        if (next != result.begin()) {
            auto prev = next;
            --prev;
            if (prev->end > interval.start) continue;
        }
        result.insert(interval);
    }
    return std::vector<TimeInterval>(result.begin(), result.end());
}

int main() {
    std::vector<TimeInterval> intervals = {{60, 120}, {100, 180}, {200, 240}};
    auto result = getNonOverlapingIntervals(intervals);
    assert(result.size() == 2);
    assert(result[0].start == 60 && result[0].end == 120);
    assert(result[1].start == 200 && result[1].end == 240);

    result = getNonOverlapingIntervals({{200, 240}, {60, 120}, {100, 220}, {120, 200}});
    assert(result.size() == 3);
    assert(result[0].start == 60 && result[0].end == 120);
    assert(result[1].start == 120 && result[1].end == 200);
    assert(result[2].start == 200 && result[2].end == 240);

    result = getNonOverlapingIntervals({{60, 180}, {100, 120}, {60, 180}, {0, 200}});
    assert(result.size() == 1);
    assert(result[0].start == 60 && result[0].end == 180);

    result = getNonOverlapingIntervals({{100, 150}});
    assert(result.size() == 1);
    assert(getNonOverlapingIntervals({}).empty());
    return 0;
}

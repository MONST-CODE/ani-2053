#include <algorithm>
#include <iostream>
#include <map>
#include <string>
#include <vector>

struct Action {
    std::string type;
    std::string payload;
    long long frame = 0;
    int order = 0;
};

static std::vector<std::string> split(const std::string& text, char delimiter) {
    std::vector<std::string> result;
    std::size_t begin = 0;
    while (true) {
        const std::size_t end = text.find(delimiter, begin);
        if (end == std::string::npos) {
            result.push_back(text.substr(begin));
            break;
        }
        result.push_back(text.substr(begin, end - begin));
        begin = end + 1;
    }
    return result;
}

static bool integerValue(const std::string& text, long long& value) {
    if (text.empty()) return false;
    try {
        std::size_t used = 0;
        value = std::stoll(text, &used);
        return used == text.size();
    } catch (...) {
        return false;
    }
}

static bool numberValue(const std::string& text) {
    if (text.empty()) return false;
    try {
        std::size_t used = 0;
        (void)std::stod(text, &used);
        return used == text.size();
    } catch (...) {
        return false;
    }
}

static int actionPriority(const std::string& type) {
    if (type == "PAN") return 0;
    if (type == "ZOOM") return 1;
    if (type == "DEPOT") return 2;
    if (type == "CLIC") return 3;
    if (type == "MOVE") return 4;
    if (type == "RANGE") return 5;
    return 6; // GRILLE
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::vector<Action> actions;
    std::vector<long long> captures;
    long long exitFrame = 0;
    bool hasExit = false;
    long long ignored = 0;
    int inputOrder = 0;
    std::string line;

    while (std::getline(std::cin, line)) {
        if (line.empty()) continue;
        const std::size_t equal = line.find('=');
        if (equal == std::string::npos) {
            ++ignored;
            continue;
        }
        const std::string name = line.substr(0, equal);
        const std::string value = line.substr(equal + 1);

        if (name == "NK_AGENT_EXIT") {
            long long frame = 0;
            if (!integerValue(value, frame)) ++ignored;
            else { hasExit = true; exitFrame = frame; }
        } else if (name == "NK_AGENT_SHOT") {
            int kept = 0;
            for (const std::string& field : split(value, ',')) {
                long long frame = 0;
                if (!integerValue(field, frame)) {
                    ++ignored;
                } else if (kept >= 8) {
                    ++ignored;
                } else {
                    captures.push_back(frame);
                    ++kept;
                }
            }
        } else if (name == "NK_AGENT_PAN" || name == "NK_AGENT_MOVE" ||
                   name == "NK_AGENT_ZOOM" || name == "NK_AGENT_GRID" ||
                   name == "NK_AGENT_PACK") {
            const std::vector<std::string> fields = split(value, ':');
            std::size_t required = 3;
            if (name == "NK_AGENT_ZOOM") required = 4;
            if (name == "NK_AGENT_GRID") required = 2;
            if (name == "NK_AGENT_PACK") required = 1;
            if (fields.size() < required) {
                ++ignored;
                continue;
            }
            long long frame = 0;
            if (!integerValue(fields[0], frame)) {
                ++ignored;
                continue;
            }
            bool valid = true;
            for (std::size_t i = 1; i < required; ++i) {
                if (!numberValue(fields[i])) valid = false;
            }
            if (!valid) {
                ++ignored;
                continue;
            }

            std::string type;
            std::string payload;
            if (name == "NK_AGENT_PAN") {
                type = "PAN"; payload = fields[1] + " " + fields[2];
            } else if (name == "NK_AGENT_MOVE") {
                type = "MOVE"; payload = fields[1] + " " + fields[2];
            } else if (name == "NK_AGENT_ZOOM") {
                type = "ZOOM"; payload = fields[1] + " " + fields[2] + " " + fields[3];
            } else if (name == "NK_AGENT_GRID") {
                type = "GRILLE"; payload = fields[1];
            } else {
                type = "RANGE";
            }
            actions.push_back({type, payload, frame, inputOrder++});
        } else if (name == "NK_AGENT_DROP" || name == "NK_AGENT_CLICK") {
            int kept = 0;
            for (const std::string& item : split(value, ';')) {
                long long frame = 0;
                std::string type;
                std::string payload;
                if (name == "NK_AGENT_DROP") {
                    const std::size_t p1 = item.find(':');
                    const std::size_t p2 = p1 == std::string::npos ? p1 : item.find(':', p1 + 1);
                    const std::size_t p3 = p2 == std::string::npos ? p2 : item.find(':', p2 + 1);
                    if (p1 == std::string::npos || p2 == std::string::npos ||
                        p3 == std::string::npos || p3 + 1 >= item.size()) {
                        ++ignored;
                        continue;
                    }
                    const std::string f = item.substr(0, p1);
                    const std::string x = item.substr(p1 + 1, p2 - p1 - 1);
                    const std::string y = item.substr(p2 + 1, p3 - p2 - 1);
                    if (!integerValue(f, frame) || !numberValue(x) || !numberValue(y)) {
                        ++ignored;
                        continue;
                    }
                    type = "DEPOT";
                    payload = item.substr(p3 + 1) + " " + x + " " + y;
                } else {
                    const std::vector<std::string> fields = split(item, ':');
                    if (fields.size() < 3 || !integerValue(fields[0], frame) ||
                        !numberValue(fields[1]) || !numberValue(fields[2])) {
                        ++ignored;
                        continue;
                    }
                    type = "CLIC";
                    payload = fields[1] + " " + fields[2];
                }

                if (kept >= 8) {
                    ++ignored;
                    continue;
                }
                actions.push_back({type, payload, frame, inputOrder++});
                ++kept;
            }
        } else {
            ++ignored;
        }
    }

    std::sort(actions.begin(), actions.end(), [](const Action& a, const Action& b) {
        if (a.frame != b.frame) return a.frame < b.frame;
        const int pa = actionPriority(a.type);
        const int pb = actionPriority(b.type);
        if (pa != pb) return pa < pb;
        return a.order < b.order;
    });

    const bool stops = hasExit && exitFrame > 0;
    const long long lastTurn = stops
        ? exitFrame - 1
        : std::max(0LL, std::max(
            actions.empty() ? 0LL : std::max_element(actions.begin(), actions.end(),
                [](const Action& a, const Action& b) { return a.frame < b.frame; })->frame,
            captures.empty() ? 0LL : *std::max_element(captures.begin(), captures.end()) - 1));

    long long never = 0;
    for (const Action& action : actions) {
        if (action.frame <= 0 || (stops && action.frame >= exitFrame)) ++never;
    }
    for (long long frame : captures) {
        if (frame <= 0 || (stops && frame > exitFrame)) ++never;
    }

    std::map<long long, std::vector<Action>> actionsByFrame;
    for (const Action& action : actions) {
        if (action.frame > 0 && (!stops || action.frame < exitFrame)) {
            actionsByFrame[action.frame].push_back(action);
        }
    }
    std::map<long long, int> capturesByFrame;
    for (long long frame : captures) {
        if (frame > 0 && (!stops || frame <= exitFrame)) ++capturesByFrame[frame];
    }

    if (lastTurn >= 0 && (!actionsByFrame.empty() || !capturesByFrame.empty())) {
        for (long long turn = 0; turn <= lastTurn; ++turn) {
            const auto actionIt = actionsByFrame.find(turn);
            if (actionIt != actionsByFrame.end()) {
                for (const Action& action : actionIt->second) {
                    std::cout << "TOUR " << turn << ' ' << action.type;
                    if (!action.payload.empty()) std::cout << ' ' << action.payload;
                    std::cout << '\n';
                }
            }
            const long long afterIncrement = turn + 1;
            const auto captureIt = capturesByFrame.find(afterIncrement);
            if (captureIt != capturesByFrame.end()) {
                for (int i = 0; i < captureIt->second; ++i) {
                    std::cout << "TOUR " << turn << " CAPTURE\n";
                }
            }
        }
    }

    if (stops) std::cout << "ARRET " << (exitFrame - 1) << '\n';
    else std::cout << "SANS_ARRET\n";
    std::cout << "JAMAIS " << never << '\n'
              << "IGNORES " << ignored << '\n';
    return 0;
}

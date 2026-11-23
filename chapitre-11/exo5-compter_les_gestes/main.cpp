#include <algorithm>
#include <iomanip>
#include <iostream>
#include <string>

static void printClock(long long seconds) {
    std::cout << (seconds / 60) << ':' << std::setw(2) << std::setfill('0')
              << (seconds % 60) << std::setfill(' ');
}

struct Task {
    bool active = false;
    std::string name;
    long long minGestures = 0;
    long long perDay = 0;
    long long start = 0;
    long long gestures = 0;
    long long waiting = 0;
};

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    Task task;
    long long totalDaySeconds = 0;
    std::string operation;
    long long timestamp = 0;

    while (std::cin >> timestamp >> operation) {
        if (operation == "DEBUT") {
            task = Task{};
            task.active = true;
            task.start = timestamp;
            std::cin >> task.name >> task.minGestures >> task.perDay;
        } else if (operation == "FIN") {
            std::string name;
            std::cin >> name;
            if (task.active) {
                const long long extra = std::max(0LL, task.gestures - task.minGestures);
                const long long duration = timestamp - task.start;
                const long long daySeconds = (task.waiting * task.perDay) / 1000LL;
                std::cout << task.name << " GESTES " << task.gestures
                          << " EN_TROP " << extra
                          << " DUREE " << duration
                          << " ATTENTE " << task.waiting
                          << " JOUR ";
                printClock(daySeconds);
                std::cout << '\n';
                totalDaySeconds += daySeconds;
                task.active = false;
            }
        } else if (operation == "CLIC" || operation == "MOLETTE" || operation == "GLISSE") {
            if (task.active) ++task.gestures;
        } else if (operation == "TOUCHE") {
            char key = '\0';
            std::cin >> key;
            if (task.active) ++task.gestures;
        } else if (operation == "ATTENTE") {
            long long duration = 0;
            std::cin >> duration;
            if (task.active) task.waiting += duration;
        }
    }

    if (task.active) {
        std::cout << task.name << " INACHEVEE\n";
    }
    std::cout << "TOTAL_JOUR ";
    printClock(totalDaySeconds);
    std::cout << '\n';
    return 0;
}

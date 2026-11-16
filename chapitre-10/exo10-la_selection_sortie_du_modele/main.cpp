#include <algorithm>
#include <iostream>
#include <set>
#include <string>
#include <vector>

struct Item {
    std::string name;
    bool selected = false;
};
using Board = std::vector<Item>;

static bool validIndex(int index, const Board& board) {
    return index >= 0 && static_cast<std::size_t>(index) < board.size();
}

static std::vector<std::string> boardNames(const Board& board) {
    std::vector<std::string> names;
    for (const Item& item : board) names.push_back(item.name);
    return names;
}

static std::vector<std::string> selectionFromItem(const Board& board) {
    std::vector<std::string> names;
    for (const Item& item : board) if (item.selected) names.push_back(item.name);
    return names;
}

static std::vector<std::string> selectionFromIndices(const Board& board, const std::set<int>& selected) {
    std::vector<std::string> names;
    for (std::size_t i = 0; i < board.size(); ++i)
        if (selected.count(static_cast<int>(i)) != 0) names.push_back(board[i].name);
    return names;
}

static std::vector<std::string> selectionFromIds(const Board& board, const std::set<std::string>& selected) {
    std::vector<std::string> names;
    for (const Item& item : board)
        if (selected.count(item.name) != 0) names.push_back(item.name);
    return names;
}

static void printList(const std::string& prefix, const std::vector<std::string>& names) {
    std::cout << prefix;
    if (names.empty()) std::cout << " AUCUN";
    else for (const std::string& name : names) std::cout << ' ' << name;
    std::cout << '\n';
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    Board itemBoard, indexBoard, idBoard;
    std::set<int> indexSelection;
    std::set<std::string> idSelection;

    std::string command;
    while (std::cin >> command) {
        if (command == "AJOUTE") {
            std::string name;
            std::cin >> name;
            itemBoard.push_back({name, false});
            indexBoard.push_back({name, false});
            idBoard.push_back({name, false});
        } else if (command == "CLIC") {
            int index = 0;
            std::cin >> index;
            for (Item& item : itemBoard) item.selected = false;
            indexSelection.clear();
            idSelection.clear();
            if (validIndex(index, itemBoard)) itemBoard[static_cast<std::size_t>(index)].selected = true;
            if (validIndex(index, indexBoard)) indexSelection.insert(index);
            if (validIndex(index, idBoard)) idSelection.insert(idBoard[static_cast<std::size_t>(index)].name);
        } else if (command == "AJOUTE_SEL") {
            int index = 0;
            std::cin >> index;
            if (validIndex(index, itemBoard)) itemBoard[static_cast<std::size_t>(index)].selected = true;
            if (validIndex(index, indexBoard)) indexSelection.insert(index);
            if (validIndex(index, idBoard)) idSelection.insert(idBoard[static_cast<std::size_t>(index)].name);
        } else if (command == "ECHANGE") {
            int first = 0, second = 0;
            std::cin >> first >> second;
            if (validIndex(first, itemBoard) && validIndex(second, itemBoard))
                std::swap(itemBoard[static_cast<std::size_t>(first)], itemBoard[static_cast<std::size_t>(second)]);
            if (validIndex(first, indexBoard) && validIndex(second, indexBoard))
                std::swap(indexBoard[static_cast<std::size_t>(first)], indexBoard[static_cast<std::size_t>(second)]);
            if (validIndex(first, idBoard) && validIndex(second, idBoard))
                std::swap(idBoard[static_cast<std::size_t>(first)], idBoard[static_cast<std::size_t>(second)]);
        } else if (command == "RETIRE") {
            int index = 0;
            std::cin >> index;
            if (validIndex(index, itemBoard)) itemBoard.erase(itemBoard.begin() + index);
            if (validIndex(index, indexBoard)) indexBoard.erase(indexBoard.begin() + index);
            if (validIndex(index, idBoard)) idBoard.erase(idBoard.begin() + index);
            // Les sélections PAR_INDEX et PAR_ID sont volontairement conservées.
        } else if (command == "SUPPRIME") {
            std::vector<int> indices;
            for (std::size_t i = 0; i < itemBoard.size(); ++i)
                if (itemBoard[i].selected) indices.push_back(static_cast<int>(i));
            for (auto it = indices.rbegin(); it != indices.rend(); ++it)
                itemBoard.erase(itemBoard.begin() + *it);
            for (auto it = indexSelection.rbegin(); it != indexSelection.rend(); ++it)
                if (*it >= 0 && static_cast<std::size_t>(*it) < indexBoard.size())
                    indexBoard.erase(indexBoard.begin() + *it);
            indexSelection.clear();
            idBoard.erase(std::remove_if(idBoard.begin(), idBoard.end(), [&](const Item& item) {
                return idSelection.count(item.name) != 0;
            }), idBoard.end());
            idSelection.clear();
        }
    }

    const auto itemBoardNames = boardNames(itemBoard);
    const auto indexBoardNames = boardNames(indexBoard);
    const auto idBoardNames = boardNames(idBoard);
    const auto itemSelectedNames = selectionFromItem(itemBoard);
    const auto indexSelectedNames = selectionFromIndices(indexBoard, indexSelection);
    const auto idSelectedNames = selectionFromIds(idBoard, idSelection);

    printList("DANS_ITEM PLANCHE", itemBoardNames);
    printList("DANS_ITEM SELECTION", itemSelectedNames);
    printList("PAR_INDEX PLANCHE", indexBoardNames);
    printList("PAR_INDEX SELECTION", indexSelectedNames);
    printList("PAR_ID PLANCHE", idBoardNames);
    printList("PAR_ID SELECTION", idSelectedNames);

    std::vector<std::string> incorrect;
    if (indexBoardNames != itemBoardNames || indexSelectedNames != itemSelectedNames) incorrect.push_back("PAR_INDEX");
    if (idBoardNames != itemBoardNames || idSelectedNames != itemSelectedNames) incorrect.push_back("PAR_ID");
    std::cout << "FAUX";
    if (incorrect.empty()) std::cout << " AUCUN";
    else for (const std::string& name : incorrect) std::cout << ' ' << name;
    std::cout << '\n';
    return 0;
}

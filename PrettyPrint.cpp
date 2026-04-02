#include "PrettyPrint.h"
#include "Rubik.h"

#include <algorithm>
#include <iostream>
#include <regex>
#include <sstream>
#include <stack>

static std::string repeat(const std::string& s, int times) {
    std::string ret(s);
    for (int i=1; i<times; ++i) ret += s;
    return ret;
}

static std::string repeat(char c, int times) {
    std::string ret;
    for (int i=0; i<times; ++i) ret += c;
    return ret;
}

void pp::PrintView::addLine(std::string&& line) {
    if (line.size() > m_horizontalSize && line.find("‾") == std::string::npos) {
        m_horizontalSize = line.size();
    }
    m_lines.emplace_back(std::move(line));
}

namespace {

class LeftView : public pp::PrintView {
    public:
        LeftView(RubikCube& c, int verticalPadding = 5) {
            auto& cubids = c.getCubids();
            char f1 = RubikConstants::value(cubids[0][2][0].getColor(Position::front));
            char f2 = RubikConstants::value(cubids[1][2][0].getColor(Position::front));
            char f3 = RubikConstants::value(cubids[2][2][0].getColor(Position::front));
            char f4 = RubikConstants::value(cubids[0][1][0].getColor(Position::front));
            char f5 = RubikConstants::value(cubids[1][1][0].getColor(Position::front));
            char f6 = RubikConstants::value(cubids[2][1][0].getColor(Position::front));
            char f7 = RubikConstants::value(cubids[0][0][0].getColor(Position::front));
            char f8 = RubikConstants::value(cubids[1][0][0].getColor(Position::front));
            char f9 = RubikConstants::value(cubids[2][0][0].getColor(Position::front));

            char l1 = RubikConstants::value(cubids[0][2][2].getColor(Position::left));
            char l2 = RubikConstants::value(cubids[0][2][1].getColor(Position::left));
            char l3 = RubikConstants::value(cubids[0][2][0].getColor(Position::left));
            char l4 = RubikConstants::value(cubids[0][1][2].getColor(Position::left));
            char l5 = RubikConstants::value(cubids[0][1][1].getColor(Position::left));
            char l6 = RubikConstants::value(cubids[0][1][0].getColor(Position::left));
            char l7 = RubikConstants::value(cubids[0][0][2].getColor(Position::left));
            char l8 = RubikConstants::value(cubids[0][0][1].getColor(Position::left));
            char l9 = RubikConstants::value(cubids[0][0][0].getColor(Position::left));

            char d1 = RubikConstants::value(cubids[2][2][0].getColor(Position::down));
            char d2 = RubikConstants::value(cubids[1][2][0].getColor(Position::down));
            char d3 = RubikConstants::value(cubids[0][2][0].getColor(Position::down));
            char d4 = RubikConstants::value(cubids[2][2][1].getColor(Position::down));
            char d5 = RubikConstants::value(cubids[1][2][1].getColor(Position::down));
            char d6 = RubikConstants::value(cubids[0][2][1].getColor(Position::down));
            char d7 = RubikConstants::value(cubids[2][2][2].getColor(Position::down));
            char d8 = RubikConstants::value(cubids[1][2][2].getColor(Position::down));
            char d9 = RubikConstants::value(cubids[0][2][2].getColor(Position::down));

            for (int i=0; i<verticalPadding; ++i) addLine("");
            int fr = 6;
            int dr = 6;
            
            // Cirugia C++ puro (sin FMT)
            addLine("      _____________________");
            addLine("     /|" + repeat(f7, fr) + "|" + repeat(f8, fr) + "|" + repeat(f9, fr) + "|");
            addLine("    /" + std::string(1, l9) + "|" + repeat(f7, fr) + "|" + repeat(f8, fr) + "|" + repeat(f9, fr) + "|");
            addLine("   /|" + std::string(1, l9) + "|______|______|______|");
            addLine("  /" + std::string(1, l8) + "|/|" + repeat(f4, fr) + "|" + repeat(f5, fr) + "|" + repeat(f6, fr) + "|");
            addLine(" /|" + std::string(1, l8) + "/" + std::string(1, l6) + "|" + repeat(f4, fr) + "|" + repeat(f5, fr) + "|" + repeat(f6, fr) + "|");
            addLine("/" + std::string(1, l7) + "|/|" + std::string(1, l6) + "|______|______|______|");
            addLine("|" + std::string(1, l7) + "/" + std::string(1, l5) + "|/|" + repeat(f1, fr) + "|" + repeat(f2, fr) + "|" + repeat(f3, fr) + "|");
            addLine("|/|" + std::string(1, l5) + "/" + std::string(1, l3) + "|" + repeat(f1, fr) + "|" + repeat(f2, fr) + "|" + repeat(f3, fr) + "|");
            addLine("|" + std::string(1, l4) + "|/|" + std::string(1, l3) + "|______|______|______|");
            addLine("|" + std::string(1, l4) + "/" + std::string(1, l2) + "|/" + repeat(d3, dr) + "/" + repeat(d2, dr) + "/" + repeat(d1, dr) + "/");
            addLine("|/|" + std::string(1, l2) + "/______/______/______/");
            addLine("|" + std::string(1, l1) + "|/" + repeat(d6, dr) + "/" + repeat(d5, dr) + "/" + repeat(d4, dr) + "/");
            addLine("|" + std::string(1, l1) + "/------/------/------/");
            addLine("|/" + repeat(d9, dr) + "/" + repeat(d8, dr) + "/" + repeat(d7, dr) + "/");
            addLine(" ‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾");
        }
};

class MainView : public pp::PrintView {
    public:
        MainView(RubikCube& c) {
            auto& cubids = c.getCubids();
            char u1 = RubikConstants::value(cubids[0][0][0].getColor(Position::up));
            char u2 = RubikConstants::value(cubids[1][0][0].getColor(Position::up));
            char u3 = RubikConstants::value(cubids[2][0][0].getColor(Position::up));
            char u4 = RubikConstants::value(cubids[0][0][1].getColor(Position::up));
            char u5 = RubikConstants::value(cubids[1][0][1].getColor(Position::up));
            char u6 = RubikConstants::value(cubids[2][0][1].getColor(Position::up));
            char u7 = RubikConstants::value(cubids[0][0][2].getColor(Position::up));
            char u8 = RubikConstants::value(cubids[1][0][2].getColor(Position::up));
            char u9 = RubikConstants::value(cubids[2][0][2].getColor(Position::up));

            char r1 = RubikConstants::value(cubids[2][2][0].getColor(Position::right));
            char r2 = RubikConstants::value(cubids[2][2][1].getColor(Position::right));
            char r3 = RubikConstants::value(cubids[2][2][2].getColor(Position::right));
            char r4 = RubikConstants::value(cubids[2][1][0].getColor(Position::right));
            char r5 = RubikConstants::value(cubids[2][1][1].getColor(Position::right));
            char r6 = RubikConstants::value(cubids[2][1][2].getColor(Position::right));
            char r7 = RubikConstants::value(cubids[2][0][0].getColor(Position::right));
            char r8 = RubikConstants::value(cubids[2][0][1].getColor(Position::right));
            char r9 = RubikConstants::value(cubids[2][0][2].getColor(Position::right));

            char f1 = RubikConstants::value(cubids[0][2][0].getColor(Position::front));
            char f2 = RubikConstants::value(cubids[1][2][0].getColor(Position::front));
            char f3 = RubikConstants::value(cubids[2][2][0].getColor(Position::front));
            char f4 = RubikConstants::value(cubids[0][1][0].getColor(Position::front));
            char f5 = RubikConstants::value(cubids[1][1][0].getColor(Position::front));
            char f6 = RubikConstants::value(cubids[2][1][0].getColor(Position::front));
            char f7 = RubikConstants::value(cubids[0][0][0].getColor(Position::front));
            char f8 = RubikConstants::value(cubids[1][0][0].getColor(Position::front));
            char f9 = RubikConstants::value(cubids[2][0][0].getColor(Position::front));

            int fr = 6;
            int ur = 6;
            
            // Cirugia C++ puro (sin FMT)
            addLine("         _____________________");
            addLine("        /" + repeat(u7, ur) + "/" + repeat(u8, ur) + "/" + repeat(u9, ur) + "/|");
            addLine("       /" + repeat(u7, ur) + "/" + repeat(u8, ur) + "/" + repeat(u9, ur) + "/" + std::string(1, r9) + "|");
            addLine("      /______/______/______/" + repeat(std::string(1, r9), 2) + "|");
            addLine("     /" + repeat(u4, ur) + "/" + repeat(u5, ur) + "/" + repeat(u6, ur) + "/|" + repeat(std::string(1, r9), 2) + "|");
            addLine("    /" + repeat(u4, ur) + "/" + repeat(u5, ur) + "/" + repeat(u6, ur) + "/" + std::string(1, r8) + "|" + std::string(1, r9) + "/|");
            addLine("   /______/______/______/" + repeat(std::string(1, r8), 2) + "|/" + std::string(1, r6) + "|");
            addLine("  /" + repeat(u1, ur) + "/" + repeat(u2, ur) + "/" + repeat(u3, ur) + "/|" + repeat(std::string(1, r8), 2) + "|" + repeat(std::string(1, r6), 2) + "|");
            addLine(" /" + repeat(u1, ur) + "/" + repeat(u2, ur) + "/" + repeat(u3, ur) + "/" + std::string(1, r7) + "|" + std::string(1, r8) + "/|" + std::string(1, r6) + "/|");
            addLine("/______/______/______/" + repeat(std::string(1, r7), 2) + "|/" + std::string(1, r5) + "|/" + std::string(1, r3) + "|");
            addLine("|" + repeat(f7, fr) + "|" + repeat(f8, fr) + "|" + repeat(f9, fr) + "|" + repeat(std::string(1, r7), 2) + "|" + repeat(std::string(1, r5), 2) + "|" + repeat(std::string(1, r3), 2) + "|");
            addLine("|" + repeat(f7, fr) + "|" + repeat(f8, fr) + "|" + repeat(f9, fr) + "|" + std::string(1, r7) + "/|" + std::string(1, r5) + "/|" + std::string(1, r3) + "/");
            addLine("|______|______|______|/" + std::string(1, r4) + "|/" + std::string(1, r2) + "|/");
            addLine("|" + repeat(f4, fr) + "|" + repeat(f5, fr) + "|" + repeat(f6, fr) + "|" + repeat(std::string(1, r4), 2) + "|" + repeat(std::string(1, r2), 2) + "|");
            addLine("|" + repeat(f4, fr) + "|" + repeat(f5, fr) + "|" + repeat(f6, fr) + "|" + std::string(1, r4) + "/|" + std::string(1, r2) + "/");
            addLine("|______|______|______|/" + std::string(1, r1) + "|/");
            addLine("|" + repeat(f1, fr) + "|" + repeat(f2, fr) + "|" + repeat(f3, fr) + "|" + repeat(std::string(1, r1), 2) + "|");
            addLine("|" + repeat(f1, fr) + "|" + repeat(f2, fr) + "|" + repeat(f3, fr) + "|" + std::string(1, r1) + "/");
            addLine("|______|______|______|/");
        }
};

class CmdHelpView : public pp::PrintView {
    public:
        CmdHelpView(int verticalPadding = 0) {
            m_colorized = false;
            for (int i=0; i<verticalPadding; ++i) addLine("");
            addLine("Rotation Commands:");
            addLine("");
            addLine("[R] [-R] [L] [-L]");
            addLine("");
            addLine("[F] [-F] [B] [-B]");
            addLine("");
            addLine("[U] [-U] [D] [-D]");
            addLine("");
            addLine("  View Commands:");
            addLine("    [H] [-H]");
            addLine("    [V] [-V]");
        }
};

} // namespace

std::string pp::TerminalPrinter::colorize(const Color c, const std::string& str) {
    std::string retVal;
    switch (c) {
        case Color::blue: retVal = "\e[38;5;27m"; break;
        case Color::green: retVal = "\e[38;5;118m"; break;
        case Color::orange: retVal = "\e[38;5;208m"; break;
        case Color::red: retVal = "\e[38;5;196m"; break;
        case Color::yellow: retVal = "\e[38;5;226m"; break;
        case Color::white: retVal = "\e[1m"; break;
        case Color::none: retVal = "\e[38;5;165m"; break;
        default: break;
    }
    return retVal + str + "\e[0m";
}

std::string pp::TerminalPrinter::getColorizedViewString(const std::string& viewStr) {
    std::string colorized;
    std::stack<std::pair<std::regex, std::string>> regexStack;
    const std::string fullMatch = "$&";
    regexStack.push({std::regex(std::string(1,value(Color::red))+"+"), colorize(Color::red, fullMatch)});
    regexStack.push({std::regex(std::string(1,value(Color::blue))+"+"), colorize(Color::blue, fullMatch)});
    regexStack.push({std::regex(std::string(1,value(Color::yellow))+"+"), colorize(Color::yellow, fullMatch)});
    regexStack.push({std::regex(std::string(1,value(Color::green))+"+"), colorize(Color::green, fullMatch)});
    regexStack.push({std::regex(std::string(1,value(Color::orange))+"+"), colorize(Color::orange, fullMatch)});
    regexStack.push({std::regex(std::string(1,value(Color::white))+"+"), colorize(Color::white, fullMatch)});

    while (!regexStack.empty()) {
        auto pair = regexStack.top();
        regexStack.pop();
        const std::string& previous = colorized.empty() ? viewStr : colorized;
        colorized = std::regex_replace(previous, pair.first, pair.second);
    }
    return colorized;
}

void pp::TerminalPrinter::print(const std::list<const PrintView*>& viewList) {
    if (viewList.empty()) return;
    std::stringstream stream;
    auto gapSize = [&] (const PrintView& view, int lineNum) {
        return view.horizontalSize() - view.line(lineNum).size() + m_gapSize;
    };
    int maxLines = (*std::max_element(viewList.begin(), viewList.end(),
                                      [](const PrintView *v1, const PrintView *v2) {
                                          return v1->verticalSize() < v2->verticalSize();
                                      }))->verticalSize();
    for (int i=0; i<maxLines; ++i) {
        auto viewNumber = 0;
        for (const PrintView* v : viewList) {
            stream << (v->colorize() ? getColorizedViewString(v->line(i)) : v->line(i))
                   << (++viewNumber < viewList.size() ? repeat(" ", gapSize(*v, i)) : "");
        }
        stream << "\n";
    }
    m_outStream << stream.str() << std::flush;
}

void pp::TerminalPrinter::print() {
    int terminalHzSize = 120; // FIX PARA WINDOWS: Forzamos un ancho de consola en lugar de usar ioctl de Linux
    std::list<const PrintView*> all = m_views;
    while (!all.empty()) {
        std::list<const PrintView*> row;
        int currentSize = 0;
        while (!all.empty() && currentSize < terminalHzSize) {
            if (currentSize + all.front()->horizontalSize() < terminalHzSize) {
                row.emplace_back(all.front());
                all.pop_front();
            }
            currentSize += row.back()->horizontalSize();
        }
        print(row);
    }
}

void pp::printRubikCube(RubikCube& c) {
    LeftView lv(c, 4);
    MainView mv(c);
    CmdHelpView cmds;
    TerminalPrinter tp(std::cout, {&lv, &mv, &cmds});
    tp.print();
}
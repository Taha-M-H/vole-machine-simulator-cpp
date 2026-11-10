#ifndef GUI_COMMON_H
#define GUI_COMMON_H

#include <QColor>
#include <QString>
#include <cstdint>
#include "../Instruction.h"

namespace ui {

inline QString hex1(int v) { return QString::number(v & 0xF, 16).toUpper(); }
inline QString hex2(int v) { return QString::number(v & 0xFF, 16).rightJustified(2, '0').toUpper(); }
inline QString hex4(int v) { return QString::number(v & 0xFFFF, 16).rightJustified(4, '0').toUpper(); }

inline QColor mix(const QColor& a, const QColor& b, double t) {
    if (t < 0) t = 0;
    if (t > 1) t = 1;
    return QColor(int(a.red()   + (b.red()   - a.red())   * t),
                  int(a.green() + (b.green() - a.green()) * t),
                  int(a.blue()  + (b.blue()  - a.blue())  * t));
}

// Plain-English description of one instruction.
struct Desc {
    QString name;      // "Add"
    QString shortText; // "R1 <- R2 + R3"
    QString longText;  // full sentence
};

inline Desc describe(const Instruction& in) {
    const QString R = "R" + hex1(in.getR());
    const QString S = "R" + hex1(in.getS());
    const QString T = "R" + hex1(in.getT());
    const QString XY = hex2(in.getXY());
    switch (in.getOpcode()) {
    case Opcode::LOAD_MEM:
        return {"Load", R + " ← memory[" + XY + "]",
                "Copy the byte stored in memory cell " + XY + " into register " + R + "."};
    case Opcode::LOAD_VAL:
        return {"Set", R + " ← " + XY,
                "Put the number " + XY + " directly into register " + R + "."};
    case Opcode::STORE:
        if (in.getXY() == 0xFF)
            return {"Print", "screen ← " + R,
                    "Send the value of " + R + " to the screen (memory cell FF is the screen)."};
        return {"Store", "memory[" + XY + "] ← " + R,
                "Save the value of " + R + " into memory cell " + XY + "."};
    case Opcode::MOVE:
        return {"Move", S + " ← " + R, "Copy register " + R + " into register " + S + "."};
    case Opcode::ADD_INT:
        return {"Add", R + " ← " + S + " + " + T,
                "Add " + S + " and " + T + " as whole numbers and put the result in " + R + "."};
    case Opcode::ADD_FLOAT:
        return {"Add float", R + " ← " + S + " + " + T,
                "Add " + S + " and " + T + " as floating-point numbers and put the result in " + R + "."};
    case Opcode::BIT_OR:
        return {"OR", R + " ← " + S + " OR " + T,
                "Combine the bits of " + S + " and " + T + " with OR and put the result in " + R + "."};
    case Opcode::BIT_AND:
        return {"AND", R + " ← " + S + " AND " + T,
                "Combine the bits of " + S + " and " + T + " with AND and put the result in " + R + "."};
    case Opcode::BIT_XOR:
        return {"XOR", R + " ← " + S + " XOR " + T,
                "Combine the bits of " + S + " and " + T + " with XOR and put the result in " + R + "."};
    case Opcode::ROTATE: {
        const int n = in.getXY() & 0xF;
        return {"Rotate", R + " rotate right " + QString::number(n),
                "Rotate the bits of " + R + " to the right by " + QString::number(n) + " step(s)."};
    }
    case Opcode::JUMP:
        return {"Jump", "if " + R + " = R0 → go to " + XY,
                "If " + R + " equals R0, continue from address " + XY +
                ". Otherwise just carry on with the next instruction."};
    case Opcode::HALT:
        return {"Halt", "stop", "Stop the machine. The program is finished."};
    default:
        return {"Invalid", "not an instruction",
                "The code " + hex4(in.getRaw()) + " is not a valid instruction, so the machine cannot run it."};
    }
}

// The four hex digits of an instruction, each labelled with its role.
inline QString fieldsHtml(const Instruction& in) {
    const uint16_t raw = in.getRaw();
    const int n[4] = {(raw >> 12) & 0xF, (raw >> 8) & 0xF, (raw >> 4) & 0xF, raw & 0xF};
    QString lab[4] = {"opcode", "", "", ""};
    bool mergeXY = false;
    switch (in.getOpcode()) {
    case Opcode::LOAD_MEM: case Opcode::LOAD_VAL: case Opcode::STORE: case Opcode::JUMP:
        lab[1] = "register R"; lab[2] = "address / value XY"; mergeXY = true; break;
    case Opcode::MOVE:
        lab[1] = "unused"; lab[2] = "from R"; lab[3] = "to S"; break;
    case Opcode::ROTATE:
        lab[1] = "register R"; lab[2] = "unused"; lab[3] = "steps"; break;
    case Opcode::HALT:
        lab[1] = lab[2] = lab[3] = "unused"; break;
    case Opcode::INVALID:
        lab[0] = "bad opcode"; break;
    default:
        lab[1] = "result R"; lab[2] = "source S"; lab[3] = "source T"; break;
    }
    const char* colors[4] = {"#b48cff", "#4dd0c8", "#ffb454", "#ffb454"};
    auto cell = [&](const QString& digits, const QString& label, const char* color, int span) {
        return QString("<td colspan='%1' align='center' style='padding:2px 10px;'>"
                       "<span style='font-size:24px;font-weight:700;color:%2;'>%3</span><br>"
                       "<span style='font-size:10px;color:#6b7385;'>%4</span></td>")
            .arg(span).arg(color).arg(digits).arg(label);
    };
    QString html = "<table cellspacing='4'><tr>";
    html += cell(hex1(n[0]), lab[0], colors[0], 1);
    html += cell(hex1(n[1]), lab[1], colors[1], 1);
    if (mergeXY) html += cell(hex1(n[2]) + hex1(n[3]), lab[2], colors[2], 2);
    else { html += cell(hex1(n[2]), lab[2], colors[2], 1); html += cell(hex1(n[3]), lab[3], colors[3], 1); }
    html += "</tr></table>";
    return html;
}

} // namespace ui

#endif

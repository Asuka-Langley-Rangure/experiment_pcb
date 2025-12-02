#include "core/CommandStack.h"

void CommandStack::push(const Command& command) {
    command.redo();
    m_undo.push(command);
    m_redo = {};
}

void CommandStack::undo() {
    if (m_undo.empty()) return;
    auto cmd = m_undo.top();
    m_undo.pop();
    cmd.undo();
    m_redo.push(cmd);
}

void CommandStack::redo() {
    if (m_redo.empty()) return;
    auto cmd = m_redo.top();
    m_redo.pop();
    cmd.redo();
    m_undo.push(cmd);
}

bool CommandStack::canUndo() const { return !m_undo.empty(); }
bool CommandStack::canRedo() const { return !m_redo.empty(); }





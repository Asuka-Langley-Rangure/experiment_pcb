#pragma once

#include <functional>
#include <stack>

class CommandStack {
public:
    struct Command {
        std::function<void()> redo;
        std::function<void()> undo;
    };

    void push(const Command& command);
    void undo();
    void redo();

    bool canUndo() const;
    bool canRedo() const;

private:
    std::stack<Command> m_undo;
    std::stack<Command> m_redo;
};





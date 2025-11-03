#include "virtualkeyboard.h"

VirtualKeyboard::VirtualKeyboard(QWidget *parent) : QWidget(parent)
{
    //setWindowFlags(Qt::Dialog | Qt::FramelessWindowHint);

    QGridLayout *grid = new QGridLayout(this);

    // Row 0 (QWERTY + numbers)
    addButton(grid, "Q", 0, 0, 1, 1);
    addButton(grid, "W", 0, 1, 1, 1);
    addButton(grid, "E", 0, 2, 1, 1);
    addButton(grid, "R", 0, 3, 1, 1);
    addButton(grid, "T", 0, 4, 1, 1);
    addButton(grid, "Y", 0, 5, 1, 1);
    addButton(grid, "U", 0, 6, 1, 1);
    addButton(grid, "I", 0, 7, 1, 1);
    addButton(grid, "O", 0, 8, 1, 1);
    addButton(grid, "P", 0, 9, 1, 1);
    //grid->addItem(new QSpacerItem(20, 20), 0, 10); // blank column
    addButton(grid, "", 0, 10, 1, 1); //DISABLE THIS BUTTON
    addButton(grid, "7", 0, 11, 1, 1);
    addButton(grid, "8", 0, 12, 1, 1);
    addButton(grid, "9", 0, 13, 1, 1);

    // Row 1 (ASDF + numbers)
    addButton(grid, "A", 1, 0, 1, 1);
    addButton(grid, "S", 1, 1, 1, 1);
    addButton(grid, "D", 1, 2, 1, 1);
    addButton(grid, "F", 1, 3, 1, 1);
    addButton(grid, "G", 1, 4, 1, 1);
    addButton(grid, "H", 1, 5, 1, 1);
    addButton(grid, "J", 1, 6, 1, 1);
    addButton(grid, "K", 1, 7, 1, 1);
    addButton(grid, "L", 1, 8, 1, 1);
    addButton(grid, "q", 1, 9, 1, 1); // extra q
    //grid->addItem(new QSpacerItem(20, 20), 1, 10);
    addButton(grid, "", 1, 10, 1, 1); // extra q
    addButton(grid, "4", 1, 11, 1, 1);
    addButton(grid, "5", 1, 12, 1, 1);
    addButton(grid, "6", 1, 13, 1, 1);

    // Row 2 (ZXCV + numbers)
    addButton(grid, "Z", 2, 0, 1, 1);
    addButton(grid, "X", 2, 1, 1, 1);
    addButton(grid, "C", 2, 2, 1, 1);
    addButton(grid, "V", 2, 3, 1, 1);
    addButton(grid, "B", 2, 4, 1, 1);
    addButton(grid, "N", 2, 5, 1, 1);
    addButton(grid, "M", 2, 6, 1, 1);
    addButton(grid, ",", 2, 7, 1, 1);
    addButton(grid, ".", 2, 8, 1, 1);
    addButton(grid, "/", 2, 9, 1, 1);
    //grid->addItem(new QSpacerItem(20, 20), 2, 10);
    addButton(grid, "", 2, 10, 1, 1);
    addButton(grid, "1", 2, 11, 1, 1);
    addButton(grid, "2", 2, 12, 1, 1);
    addButton(grid, "3", 2, 13, 1, 1);

    // Row 3 (Shift, Space, Backspace, 0, Enter)
    addButton(grid, "Shift", 3, 0, 1, 2);
    addButton(grid, "Space", 3, 2, 1, 6);
    addButton(grid, "←", 3, 9, 1, 2);
    //grid->addItem(new QSpacerItem(20, 20), 3, 10);
    addButton(grid, "", 3, 10, 1, 1);
    addButton(grid, "0", 3, 11, 1, 1);
    addButton(grid, "Enter", 3, 12, 1, 2);

    grid->setSpacing(0);
    grid->setContentsMargins(0,0,0,0);
}

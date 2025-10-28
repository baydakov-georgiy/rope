#include "Rope.h"

int main() {
    string text;
    getline(cin, text);

    int insertIndex;
    string insertText;
    cin >> insertIndex;
    cin.ignore();
    getline(cin, insertText);

    int deleteIndex, deleteLength;
    cin >> deleteIndex >> deleteLength;

    Rope rope1(text);
    rope1.print();

    Rope rope2 = rope1.insert(insertIndex, insertText);
    rope2.print();

    Rope rope3 = rope2.deleteSubstring(deleteIndex,  deleteLength);
    rope3.print();

    return 0;
}

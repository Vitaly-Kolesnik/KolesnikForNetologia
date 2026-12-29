#include <iostream>

#include "text.hpp"

int main() {
    std::cout << "=== Lecture example: Italic + Bold ===" << std::endl;
    auto italic_bold = new ItalicText(new BoldText(new Text()));
    italic_bold->render("Hello world");
    std::cout << std::endl;
    delete italic_bold;

    std::cout << "=== Paragraph ===" << std::endl;
    auto paragraph = new Paragraph(new Text());
    paragraph->render("Hello world");
    std::cout << std::endl;
    delete paragraph;

    std::cout << "=== Reversed ===" << std::endl;
    auto reversed = new Reversed(new Text());
    reversed->render("Hello world");
    std::cout << std::endl;
    delete reversed;

    std::cout << "=== Link ===" << std::endl;
    auto link = new Link(new Text());
    link->render("netology.ru", "Hello world");
    std::cout << std::endl;
    delete link;

    std::cout << "=== Composition: Paragraph(Bold(Reversed)) ===" << std::endl;
    auto composed = new Paragraph(new BoldText(new Reversed(new Text())));
    composed->render("Hello world");
    std::cout << std::endl;
    delete composed;

    return 0;
}
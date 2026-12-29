#include "text.hpp"

#include <algorithm>
#include <iostream>

void Text::render(const std::string& data) const {
    std::cout << data;
}

DecoratedText::DecoratedText(Text* text) : text_(text) {}

DecoratedText::~DecoratedText() {
    delete text_;
}

ItalicText::ItalicText(Text* text) : DecoratedText(text) {}

void ItalicText::render(const std::string& data) const {
    std::cout << "<i>";
    text_->render(data);
    std::cout << "</i>";
}

BoldText::BoldText(Text* text) : DecoratedText(text) {}

void BoldText::render(const std::string& data) const {
    std::cout << "<b>";
    text_->render(data);
    std::cout << "</b>";
}

Paragraph::Paragraph(Text* text) : DecoratedText(text) {}

void Paragraph::render(const std::string& data) const {
    std::cout << "<p>";
    text_->render(data);
    std::cout << "</p>";
}

Reversed::Reversed(Text* text) : DecoratedText(text) {}

void Reversed::render(const std::string& data) const {
    std::string reversed(data);
    std::reverse(reversed.begin(), reversed.end());
    text_->render(reversed);
}

Link::Link(Text* text) : DecoratedText(text) {}

void Link::render(const std::string& url, const std::string& data) const {
    std::cout << "<a href=" << url << ">";
    text_->render(data);
    std::cout << "</a>";
}

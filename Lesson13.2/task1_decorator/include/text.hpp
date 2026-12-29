#pragma once

#include <string>

class Text {
public:
    virtual ~Text() = default;
    virtual void render(const std::string& data) const;
};

class DecoratedText : public Text {
public:
    explicit DecoratedText(Text* text);
    ~DecoratedText() override;

protected:
    Text* text_;
};

class ItalicText : public DecoratedText {
public:
    explicit ItalicText(Text* text);
    void render(const std::string& data) const override;
};

class BoldText : public DecoratedText {
public:
    explicit BoldText(Text* text);
    void render(const std::string& data) const override;
};

class Paragraph : public DecoratedText {
public:
    explicit Paragraph(Text* text);
    void render(const std::string& data) const override;
};

class Reversed : public DecoratedText {
public:
    explicit Reversed(Text* text);
    void render(const std::string& data) const override;
};

class Link : public DecoratedText {
public:
    explicit Link(Text* text);
    using DecoratedText::render;
    void render(const std::string& url, const std::string& data) const;
};

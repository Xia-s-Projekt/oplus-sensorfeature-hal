// hand-reconstructed
//
// Json.cpp - the minimal JSON reader/writer the sensor feature service needs.
//
// See Json.h for why the reconstruction carries its own JSON code instead of
// linking the donor's jsoncpp.

#include "oplusSensor/Json.h"

#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <sstream>

namespace oplusSensorJson {
namespace {

const JsonValue& nullValue() {
    static const JsonValue kNull;
    return kNull;
}

void appendEscaped(std::string* out, const std::string& value) {
    out->push_back('"');
    for (const char c : value) {
        switch (c) {
            case '"':
                *out += "\\\"";
                break;
            case '\\':
                *out += "\\\\";
                break;
            case '\b':
                *out += "\\b";
                break;
            case '\f':
                *out += "\\f";
                break;
            case '\n':
                *out += "\\n";
                break;
            case '\r':
                *out += "\\r";
                break;
            case '\t':
                *out += "\\t";
                break;
            default:
                if (static_cast<unsigned char>(c) < 0x20) {
                    char buf[8];
                    snprintf(buf, sizeof(buf), "\\u%04x", static_cast<unsigned char>(c));
                    *out += buf;
                } else {
                    out->push_back(c);
                }
                break;
        }
    }
    out->push_back('"');
}

class Parser {
public:
    Parser(const std::string& text) : text_(text) {}

    bool parse(JsonValue* out) {
        skipWhitespace();
        if (!parseValue(out)) {
            return false;
        }
        skipWhitespace();
        if (pos_ != text_.size()) {
            error_ = "trailing content after JSON value";
            return false;
        }
        return true;
    }

    const std::string& error() const { return error_; }

private:
    void skipWhitespace() {
        while (pos_ < text_.size()) {
            const char c = text_[pos_];
            if (c == ' ' || c == '\t' || c == '\n' || c == '\r') {
                pos_++;
            } else {
                break;
            }
        }
    }

    bool literal(const char* word) {
        const size_t len = strlen(word);
        if (text_.compare(pos_, len, word) != 0) {
            error_ = std::string("expected ") + word;
            return false;
        }
        pos_ += len;
        return true;
    }

    bool parseValue(JsonValue* out) {
        if (pos_ >= text_.size()) {
            error_ = "unexpected end of input";
            return false;
        }
        switch (text_[pos_]) {
            case '{':
                return parseObject(out);
            case '[':
                return parseArray(out);
            case '"': {
                std::string value;
                if (!parseString(&value)) {
                    return false;
                }
                *out = JsonValue(std::move(value));
                return true;
            }
            case 't':
                if (!literal("true")) {
                    return false;
                }
                *out = JsonValue(true);
                return true;
            case 'f':
                if (!literal("false")) {
                    return false;
                }
                *out = JsonValue(false);
                return true;
            case 'n':
                if (!literal("null")) {
                    return false;
                }
                *out = JsonValue();
                return true;
            default:
                return parseNumber(out);
        }
    }

    bool parseObject(JsonValue* out) {
        pos_++;  // '{'
        JsonObject object;
        skipWhitespace();
        if (pos_ < text_.size() && text_[pos_] == '}') {
            pos_++;
            *out = JsonValue(std::move(object));
            return true;
        }
        while (true) {
            skipWhitespace();
            if (pos_ >= text_.size() || text_[pos_] != '"') {
                error_ = "expected object key";
                return false;
            }
            std::string key;
            if (!parseString(&key)) {
                return false;
            }
            skipWhitespace();
            if (pos_ >= text_.size() || text_[pos_] != ':') {
                error_ = "expected ':' after object key";
                return false;
            }
            pos_++;
            skipWhitespace();
            JsonValue value;
            if (!parseValue(&value)) {
                return false;
            }
            object[key] = std::move(value);
            skipWhitespace();
            if (pos_ >= text_.size()) {
                error_ = "unterminated object";
                return false;
            }
            if (text_[pos_] == ',') {
                pos_++;
                continue;
            }
            if (text_[pos_] == '}') {
                pos_++;
                break;
            }
            error_ = "expected ',' or '}' in object";
            return false;
        }
        *out = JsonValue(std::move(object));
        return true;
    }

    bool parseArray(JsonValue* out) {
        pos_++;  // '['
        JsonArray array;
        skipWhitespace();
        if (pos_ < text_.size() && text_[pos_] == ']') {
            pos_++;
            *out = JsonValue(std::move(array));
            return true;
        }
        while (true) {
            skipWhitespace();
            JsonValue value;
            if (!parseValue(&value)) {
                return false;
            }
            array.push_back(std::move(value));
            skipWhitespace();
            if (pos_ >= text_.size()) {
                error_ = "unterminated array";
                return false;
            }
            if (text_[pos_] == ',') {
                pos_++;
                continue;
            }
            if (text_[pos_] == ']') {
                pos_++;
                break;
            }
            error_ = "expected ',' or ']' in array";
            return false;
        }
        *out = JsonValue(std::move(array));
        return true;
    }

    bool parseString(std::string* out) {
        pos_++;  // opening quote
        std::string value;
        while (pos_ < text_.size()) {
            const char c = text_[pos_++];
            if (c == '"') {
                *out = std::move(value);
                return true;
            }
            if (c != '\\') {
                value.push_back(c);
                continue;
            }
            if (pos_ >= text_.size()) {
                break;
            }
            const char esc = text_[pos_++];
            switch (esc) {
                case '"':
                    value.push_back('"');
                    break;
                case '\\':
                    value.push_back('\\');
                    break;
                case '/':
                    value.push_back('/');
                    break;
                case 'b':
                    value.push_back('\b');
                    break;
                case 'f':
                    value.push_back('\f');
                    break;
                case 'n':
                    value.push_back('\n');
                    break;
                case 'r':
                    value.push_back('\r');
                    break;
                case 't':
                    value.push_back('\t');
                    break;
                case 'u': {
                    if (pos_ + 4 > text_.size()) {
                        error_ = "truncated \\u escape";
                        return false;
                    }
                    const std::string hex = text_.substr(pos_, 4);
                    pos_ += 4;
                    const unsigned long code = strtoul(hex.c_str(), nullptr, 16);
                    // The service's documents are ASCII; a code point above 0x7f is
                    // emitted as the UTF-8 encoding of the code point.
                    if (code < 0x80) {
                        value.push_back(static_cast<char>(code));
                    } else if (code < 0x800) {
                        value.push_back(static_cast<char>(0xc0 | (code >> 6)));
                        value.push_back(static_cast<char>(0x80 | (code & 0x3f)));
                    } else {
                        value.push_back(static_cast<char>(0xe0 | (code >> 12)));
                        value.push_back(static_cast<char>(0x80 | ((code >> 6) & 0x3f)));
                        value.push_back(static_cast<char>(0x80 | (code & 0x3f)));
                    }
                    break;
                }
                default:
                    error_ = "unknown escape sequence";
                    return false;
            }
        }
        error_ = "unterminated string";
        return false;
    }

    bool parseNumber(JsonValue* out) {
        const size_t start = pos_;
        if (pos_ < text_.size() && (text_[pos_] == '-' || text_[pos_] == '+')) {
            pos_++;
        }
        bool isDouble = false;
        while (pos_ < text_.size()) {
            const char c = text_[pos_];
            if (c >= '0' && c <= '9') {
                pos_++;
            } else if (c == '.' || c == 'e' || c == 'E' || c == '-' || c == '+') {
                isDouble = true;
                pos_++;
            } else {
                break;
            }
        }
        if (pos_ == start) {
            error_ = "expected a value";
            return false;
        }
        const std::string token = text_.substr(start, pos_ - start);
        if (isDouble) {
            *out = JsonValue(strtod(token.c_str(), nullptr));
        } else {
            *out = JsonValue(static_cast<int64_t>(strtoll(token.c_str(), nullptr, 10)));
        }
        return true;
    }

    const std::string& text_;
    size_t pos_ = 0;
    std::string error_;
};

}  // namespace

const JsonValue& JsonValue::operator[](const std::string& key) const {
    if (type_ != kObject) {
        return nullValue();
    }
    const auto it = object_.find(key);
    return it == object_.end() ? nullValue() : it->second;
}

JsonValue& JsonValue::operator[](const std::string& key) {
    type_ = kObject;
    return object_[key];
}

void JsonValue::set(const std::string& key, JsonValue value) {
    type_ = kObject;
    object_[key] = std::move(value);
}

const JsonValue& JsonValue::at(size_t index) const {
    if (type_ != kArray || index >= array_.size()) {
        return nullValue();
    }
    return array_[index];
}

void JsonValue::append(JsonValue value) {
    type_ = kArray;
    array_.push_back(std::move(value));
}

bool JsonValue::asBool(bool fallback) const {
    switch (type_) {
        case kBool:
            return bool_;
        case kInt:
            return int_ != 0;
        case kDouble:
            return double_ != 0.0;
        default:
            return fallback;
    }
}

int64_t JsonValue::asInt(int64_t fallback) const {
    switch (type_) {
        case kBool:
            return bool_ ? 1 : 0;
        case kInt:
            return int_;
        case kDouble:
            return static_cast<int64_t>(double_);
        default:
            return fallback;
    }
}

double JsonValue::asDouble(double fallback) const {
    switch (type_) {
        case kBool:
            return bool_ ? 1.0 : 0.0;
        case kInt:
            return static_cast<double>(int_);
        case kDouble:
            return double_;
        default:
            return fallback;
    }
}

std::string JsonValue::asString(const std::string& fallback) const {
    switch (type_) {
        case kString:
            return string_;
        case kBool:
            return bool_ ? "true" : "false";
        case kInt: {
            std::ostringstream os;
            os << int_;
            return os.str();
        }
        case kDouble: {
            std::ostringstream os;
            os << double_;
            return os.str();
        }
        default:
            return fallback;
    }
}

void JsonValue::dumpTo(std::string* out) const {
    switch (type_) {
        case kNull:
            *out += "null";
            break;
        case kBool:
            *out += bool_ ? "true" : "false";
            break;
        case kInt: {
            std::ostringstream os;
            os << int_;
            *out += os.str();
            break;
        }
        case kDouble: {
            std::ostringstream os;
            if (std::isfinite(double_)) {
                os << double_;
            } else {
                os << "null";
            }
            *out += os.str();
            break;
        }
        case kString:
            appendEscaped(out, string_);
            break;
        case kArray: {
            out->push_back('[');
            bool first = true;
            for (const JsonValue& item : array_) {
                if (!first) {
                    out->push_back(',');
                }
                first = false;
                item.dumpTo(out);
            }
            out->push_back(']');
            break;
        }
        case kObject: {
            out->push_back('{');
            bool first = true;
            for (const auto& entry : object_) {
                if (!first) {
                    out->push_back(',');
                }
                first = false;
                appendEscaped(out, entry.first);
                out->push_back(':');
                entry.second.dumpTo(out);
            }
            out->push_back('}');
            break;
        }
    }
}

std::string JsonValue::dump() const {
    std::string out;
    dumpTo(&out);
    return out;
}

bool JsonValue::parse(const std::string& text, JsonValue* out, std::string* error) {
    Parser parser(text);
    if (parser.parse(out)) {
        return true;
    }
    if (error != nullptr) {
        *error = parser.error();
    }
    return false;
}

std::string jsonQuote(const std::string& value) {
    std::string out;
    appendEscaped(&out, value);
    return out;
}

}  // namespace oplusSensorJson

// hand-reconstructed
//
// Json.h - the minimal JSON reader/writer the sensor feature service needs.
//
// The donor linked jsoncpp, but it did so statically: its NEEDED list carries no
// libjsoncpp and its dynamic symbol table exports no Json:: symbol, while .rodata
// still holds ten jsoncpp assertion strings. The only jsoncpp in the port is
// /system/lib64/libjsoncpp.so, and a vendor HAL may not link a system library, so
// the reconstruction carries its own reader and writer instead.
//
// The service only needs to read /odm/etc/sensor/sensor_config.json and to emit
// small flat calibration objects, so this covers objects, arrays, strings, numbers,
// booleans and null - which is everything the donor's use of jsoncpp reached.

#ifndef OPLUS_SENSORFEATURE_JSON_H
#define OPLUS_SENSORFEATURE_JSON_H

#include <map>
#include <memory>
#include <string>
#include <vector>

namespace oplusSensorJson {

class JsonValue;
using JsonObject = std::map<std::string, JsonValue>;
using JsonArray = std::vector<JsonValue>;

class JsonValue {
public:
    enum Type { kNull, kBool, kInt, kDouble, kString, kArray, kObject };

    JsonValue() = default;
    JsonValue(bool value) : type_(kBool), bool_(value) {}
    JsonValue(int32_t value) : type_(kInt), int_(value) {}
    JsonValue(int64_t value) : type_(kInt), int_(value) {}
    JsonValue(double value) : type_(kDouble), double_(value) {}
    JsonValue(const char* value) : type_(kString), string_(value) {}
    explicit JsonValue(std::string value) : type_(kString), string_(std::move(value)) {}
    explicit JsonValue(JsonArray value) : type_(kArray), array_(std::move(value)) {}
    explicit JsonValue(JsonObject value) : type_(kObject), object_(std::move(value)) {}

    Type type() const { return type_; }
    bool isNull() const { return type_ == kNull; }
    bool isObject() const { return type_ == kObject; }
    bool isArray() const { return type_ == kArray; }

    // Object member access. A missing key yields a null value rather than throwing.
    const JsonValue& operator[](const std::string& key) const;

    // Assigning through operator[] creates the member when it is absent, which is
    // how the calibration objects are built.
    JsonValue& operator[](const std::string& key);
    void set(const std::string& key, JsonValue value);

    // Array element access. An out-of-range index yields a null value.
    const JsonValue& at(size_t index) const;
    void append(JsonValue value);

    bool asBool(bool fallback = false) const;
    int64_t asInt(int64_t fallback = 0) const;
    double asDouble(double fallback = 0.0) const;
    std::string asString(const std::string& fallback = std::string()) const;

    const JsonObject& object() const { return object_; }
    const JsonArray& array() const { return array_; }

    // Serialises the value. Compact form, no indentation, matching the donor's output.
    std::string dump() const;

    // Parses a document. Returns false and fills `error` when the text is not valid
    // JSON or does not hold a single complete value.
    static bool parse(const std::string& text, JsonValue* out, std::string* error);

private:
    void dumpTo(std::string* out) const;

    Type type_ = kNull;
    bool bool_ = false;
    int64_t int_ = 0;
    double double_ = 0.0;
    std::string string_;
    JsonArray array_;
    JsonObject object_;
};

// Escapes a string as a JSON string literal, including the surrounding quotes.
std::string jsonQuote(const std::string& value);

}  // namespace oplusSensorJson

#endif  // OPLUS_SENSORFEATURE_JSON_H

#include <chrono>
#include <cctype>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <map>
#include <memory>
#include <optional>
#include <regex>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

#ifdef _WIN32
#include <fcntl.h>
#include <io.h>
#endif

namespace {

struct Json {
    enum class Kind { Null, Bool, Number, String, Array, Object };
    Kind kind = Kind::Null;
    bool boolean = false;
    double number = 0;
    std::string string;
    std::vector<std::shared_ptr<Json>> array;
    std::map<std::string, std::shared_ptr<Json>> object;

    static std::shared_ptr<Json> null() {
        return std::make_shared<Json>();
    }
    static std::shared_ptr<Json> booleanValue(bool value) {
        auto json = std::make_shared<Json>();
        json->kind = Kind::Bool;
        json->boolean = value;
        return json;
    }
    static std::shared_ptr<Json> numberValue(double value) {
        auto json = std::make_shared<Json>();
        json->kind = Kind::Number;
        json->number = value;
        return json;
    }
    static std::shared_ptr<Json> stringValue(const std::string& value) {
        auto json = std::make_shared<Json>();
        json->kind = Kind::String;
        json->string = value;
        return json;
    }
    static std::shared_ptr<Json> arrayValue(
        std::vector<std::shared_ptr<Json>> value = {}) {
        auto json = std::make_shared<Json>();
        json->kind = Kind::Array;
        json->array = std::move(value);
        return json;
    }
    static std::shared_ptr<Json> objectValue(
        std::map<std::string, std::shared_ptr<Json>> value = {}) {
        auto json = std::make_shared<Json>();
        json->kind = Kind::Object;
        json->object = std::move(value);
        return json;
    }
};

class JsonParser {
public:
    explicit JsonParser(const std::string& text) : text_(text) {}

    std::shared_ptr<Json> parse() {
        skipWhitespace();
        auto value = parseValue();
        skipWhitespace();
        if (position_ != text_.size()) throw std::runtime_error("trailing JSON");
        return value;
    }

private:
    const std::string& text_;
    std::size_t position_ = 0;

    void skipWhitespace() {
        while (position_ < text_.size() &&
               std::isspace(static_cast<unsigned char>(text_[position_]))) {
            ++position_;
        }
    }
    char peek() const {
        return position_ < text_.size() ? text_[position_] : '\0';
    }
    char take() { return position_ < text_.size() ? text_[position_++] : '\0'; }
    bool consume(char value) {
        if (peek() != value) return false;
        ++position_;
        return true;
    }
    std::shared_ptr<Json> parseValue() {
        skipWhitespace();
        if (consume('n')) {
            if (text_.compare(position_, 3, "ull") != 0) throw std::runtime_error("invalid null");
            position_ += 3;
            return Json::null();
        }
        if (consume('t')) {
            if (text_.compare(position_, 3, "rue") != 0) throw std::runtime_error("invalid true");
            position_ += 3;
            return Json::booleanValue(true);
        }
        if (consume('f')) {
            if (text_.compare(position_, 4, "alse") != 0) throw std::runtime_error("invalid false");
            position_ += 4;
            return Json::booleanValue(false);
        }
        if (peek() == '"') return Json::stringValue(parseString());
        if (peek() == '[') return parseArray();
        if (peek() == '{') return parseObject();
        if (peek() == '-' || std::isdigit(static_cast<unsigned char>(peek()))) {
            return parseNumber();
        }
        throw std::runtime_error("invalid JSON value");
    }
    std::string parseString() {
        if (!consume('"')) throw std::runtime_error("expected string");
        std::string value;
        while (position_ < text_.size()) {
            const char current = take();
            if (current == '"') return value;
            if (current != '\\') {
                value += current;
                continue;
            }
            const char escaped = take();
            switch (escaped) {
            case '"': value += '"'; break;
            case '\\': value += '\\'; break;
            case '/': value += '/'; break;
            case 'b': value += '\b'; break;
            case 'f': value += '\f'; break;
            case 'n': value += '\n'; break;
            case 'r': value += '\r'; break;
            case 't': value += '\t'; break;
            case 'u': {
                std::string hex;
                for (int i = 0; i < 4; ++i) hex += take();
                unsigned code = 0;
                std::stringstream stream(hex);
                stream >> std::hex >> code;
                if (code <= 0x7f) value += static_cast<char>(code);
                else value += '?';
                break;
            }
            default: throw std::runtime_error("invalid escape");
            }
        }
        throw std::runtime_error("unterminated string");
    }
    std::shared_ptr<Json> parseArray() {
        consume('[');
        std::vector<std::shared_ptr<Json>> values;
        skipWhitespace();
        if (consume(']')) return Json::arrayValue(std::move(values));
        while (true) {
            values.push_back(parseValue());
            skipWhitespace();
            if (consume(']')) break;
            if (!consume(',')) throw std::runtime_error("expected comma");
        }
        return Json::arrayValue(std::move(values));
    }
    std::shared_ptr<Json> parseObject() {
        consume('{');
        std::map<std::string, std::shared_ptr<Json>> values;
        skipWhitespace();
        if (consume('}')) return Json::objectValue(std::move(values));
        while (true) {
            skipWhitespace();
            std::string key = parseString();
            skipWhitespace();
            if (!consume(':')) throw std::runtime_error("expected colon");
            values[key] = parseValue();
            skipWhitespace();
            if (consume('}')) break;
            if (!consume(',')) throw std::runtime_error("expected comma");
        }
        return Json::objectValue(std::move(values));
    }
    std::shared_ptr<Json> parseNumber() {
        const std::size_t start = position_;
        if (consume('-')) {}
        while (std::isdigit(static_cast<unsigned char>(peek()))) ++position_;
        if (consume('.')) {
            while (std::isdigit(static_cast<unsigned char>(peek()))) ++position_;
        }
        if (peek() == 'e' || peek() == 'E') {
            ++position_;
            if (peek() == '+' || peek() == '-') ++position_;
            while (std::isdigit(static_cast<unsigned char>(peek()))) ++position_;
        }
        return Json::numberValue(std::stod(text_.substr(start, position_ - start)));
    }
};

std::shared_ptr<Json> get(const std::shared_ptr<Json>& json,
                          const std::string& key) {
    if (!json || json->kind != Json::Kind::Object) return {};
    const auto found = json->object.find(key);
    return found == json->object.end() ? std::shared_ptr<Json>() : found->second;
}
std::string stringValue(const std::shared_ptr<Json>& json,
                        const std::string& fallback = "") {
    return json && json->kind == Json::Kind::String ? json->string : fallback;
}
double numberValue(const std::shared_ptr<Json>& json, double fallback = 0) {
    return json && json->kind == Json::Kind::Number ? json->number : fallback;
}

std::string jsonEscape(const std::string& text) {
    std::ostringstream output;
    for (unsigned char value : text) {
        switch (value) {
        case '"': output << "\\\""; break;
        case '\\': output << "\\\\"; break;
        case '\b': output << "\\b"; break;
        case '\f': output << "\\f"; break;
        case '\n': output << "\\n"; break;
        case '\r': output << "\\r"; break;
        case '\t': output << "\\t"; break;
        default:
            if (value < 0x20) {
                output << "\\u" << std::hex << static_cast<int>(value) << std::dec;
            } else {
                output << value;
            }
        }
    }
    return output.str();
}
std::string jsonString(const std::shared_ptr<Json>& json) {
    if (!json) return "null";
    if (json->kind == Json::Kind::String) return "\"" + jsonEscape(json->string) + "\"";
    if (json->kind == Json::Kind::Number) {
        std::ostringstream output;
        output << json->number;
        return output.str();
    }
    if (json->kind == Json::Kind::Bool) return json->boolean ? "true" : "false";
    return "null";
}
std::string jsonSerialize(const std::shared_ptr<Json>& json) {
    if (!json) return "null";
    if (json->kind == Json::Kind::Object) {
        std::string result = "{";
        bool first = true;
        for (const auto& entry : json->object) {
            if (!first) result += ",";
            first = false;
            result += "\"" + jsonEscape(entry.first) + "\":" +
                      jsonSerialize(entry.second);
        }
        return result + "}";
    }
    if (json->kind == Json::Kind::Array) {
        std::string result = "[";
        for (std::size_t i = 0; i < json->array.size(); ++i) {
            if (i) result += ",";
            result += jsonSerialize(json->array[i]);
        }
        return result + "]";
    }
    return jsonString(json);
}
void writeMessage(const std::string& body) {
    std::cout << "Content-Length: " << body.size() << "\r\n\r\n" << body;
    std::cout.flush();
}
void writeResponse(const std::shared_ptr<Json>& id,
                   const std::shared_ptr<Json>& result) {
    writeMessage("{\"jsonrpc\":\"2.0\",\"id\":" + jsonString(id) +
                 ",\"result\":" + jsonSerialize(result) + "}");
}
void writeNotification(const std::string& method,
                       const std::string& paramsJson) {
    writeMessage("{\"jsonrpc\":\"2.0\",\"method\":\"" + method +
                 "\",\"params\":" + paramsJson + "}");
}

std::string readMessage() {
    std::string header;
    std::size_t contentLength = 0;
    while (std::getline(std::cin, header)) {
        if (!header.empty() && header.back() == '\r') header.pop_back();
        if (header.empty()) break;
        const std::string prefix = "Content-Length:";
        if (header.compare(0, prefix.size(), prefix) == 0) {
            contentLength = std::stoull(header.substr(prefix.size()));
        }
    }
    if (contentLength == 0) return {};
    std::string body(contentLength, '\0');
    std::cin.read(&body[0], static_cast<std::streamsize>(contentLength));
    return body;
}

struct Document {
    std::string uri;
    std::string text;
};
struct Symbol {
    std::string name;
    std::size_t line;
    std::size_t character;
};

std::vector<Symbol> identifiers(const std::string& text) {
    std::vector<Symbol> result;
    std::size_t line = 0, character = 0;
    for (std::size_t i = 0; i < text.size();) {
        const char current = text[i];
        if (current == '\n') {
            ++line;
            character = 0;
            ++i;
            continue;
        }
        if (current == '"') {
            ++i;
            ++character;
            while (i < text.size() && text[i] != '"') {
                if (text[i] == '\\' && i + 1 < text.size()) {
                    i += 2;
                    character += 2;
                } else {
                    ++i;
                    ++character;
                }
            }
            if (i < text.size()) {
                ++i;
                ++character;
            }
            continue;
        }
        if (std::isalpha(static_cast<unsigned char>(current)) || current == '_') {
            const std::size_t start = i;
            const std::size_t startCharacter = character;
            while (i < text.size() &&
                   (std::isalnum(static_cast<unsigned char>(text[i])) ||
                    text[i] == '_')) {
                ++i;
                ++character;
            }
            result.push_back({text.substr(start, i - start), line, startCharacter});
            continue;
        }
        ++i;
        ++character;
    }
    return result;
}

std::optional<Symbol> findDefinition(const std::string& text,
                                     std::size_t line,
                                     std::size_t character) {
    const auto symbols = identifiers(text);
    const Symbol* current = nullptr;
    for (const auto& symbol : symbols) {
        if (symbol.line == line && character >= symbol.character &&
            character <= symbol.character + symbol.name.size()) {
            current = &symbol;
            break;
        }
    }
    if (!current) return {};
    std::unordered_map<std::string, Symbol> declarations;
    std::unordered_map<std::string, Symbol> functions;
    for (std::size_t i = 0; i < symbols.size(); ++i) {
        const auto& symbol = symbols[i];
        if (i + 1 < symbols.size() && symbol.name == "kriya" &&
            symbols[i + 1].line == symbol.line) {
            const auto& next = symbols[i + 1];
            functions[next.name] = next;
            declarations[next.name] = next;
        }
        const bool type = symbol.name == "nijama" || symbol.name == "ankhe" ||
                          symbol.name == "baagam" || symbol.name == "pedda_baagam" ||
                          symbol.name == "akshar" || symbol.name == "padam" ||
                          symbol.name == "khaali";
        if (type && i + 1 < symbols.size() &&
            symbols[i + 1].line == symbol.line) {
            const auto& next = symbols[i + 1];
            if (next.name != "length" && next.name != "contains" &&
                next.name != "substring") declarations[next.name] = next;
        }
    }
    for (const auto& symbol : symbols) {
        if (symbol.name == current->name &&
            declarations.find(symbol.name) == declarations.end()) {
            declarations[symbol.name] = symbol;
        }
    }
    if (functions.find(current->name) != functions.end()) {
        return functions[current->name];
    }
    if (declarations.find(current->name) != declarations.end()) {
        return declarations[current->name];
    }
    return {};
}

std::string shellCommand(const std::string& interpreter,
                         const std::string& source,
                         const std::string& output,
                         const std::string& error) {
#ifdef _WIN32
    return "cmd.exe /d /c \"\"" + interpreter + "\" run \"" + source +
           "\" > \"" + output + "\" 2> \"" + error + "\"\"";
#else
    return "\"" + interpreter + "\" run \"" + source + "\" > \"" + output +
           "\" 2> \"" + error + "\"";
#endif
}

class Server {
public:
    explicit Server(std::string interpreter) : interpreter_(std::move(interpreter)) {}

    void run() {
        while (true) {
            const std::string body = readMessage();
            if (body.empty()) break;
            try {
                auto request = JsonParser(body).parse();
                handle(request);
            } catch (const std::exception& error) {
                std::cerr << "BABU-LSP JSON error: " << error.what() << '\n';
            }
        }
    }

private:
    std::string interpreter_;
    std::unordered_map<std::string, Document> documents_;

    void handle(const std::shared_ptr<Json>& request) {
        const auto method = stringValue(get(request, "method"));
        const auto id = get(request, "id");
        const auto params = get(request, "params");
        if (method == "initialize") {
            const std::string result =
                "{\"textDocumentSync\":1,\"completionProvider\":{\"triggerCharacters\":[\".\"]},"
                "\"hoverProvider\":true,\"definitionProvider\":true}";
            writeMessage("{\"jsonrpc\":\"2.0\",\"id\":" + jsonString(id) +
                         ",\"result\":" + result + "}");
            return;
        }
        if (method == "shutdown") {
            writeResponse(id, Json::null());
            return;
        }
        if (method == "exit") std::exit(0);
        if (method == "textDocument/didOpen") {
            const auto td = get(params, "textDocument");
            const std::string uri = stringValue(get(td, "uri"));
            documents_[uri] = {uri, stringValue(get(td, "text"))};
            publishDiagnostics(uri);
            return;
        }
        if (method == "textDocument/didChange") {
            const auto td = get(params, "textDocument");
            const std::string uri = stringValue(get(td, "uri"));
            const auto changes = get(params, "contentChanges");
            if (changes && changes->kind == Json::Kind::Array &&
                !changes->array.empty()) {
                documents_[uri].text =
                    stringValue(get(changes->array.back(), "text"));
                documents_[uri].uri = uri;
                publishDiagnostics(uri);
            }
            return;
        }
        if (method == "textDocument/didSave") {
            const auto td = get(params, "textDocument");
            publishDiagnostics(stringValue(get(td, "uri")));
            return;
        }
        if (method == "textDocument/didClose") {
            const auto td = get(params, "textDocument");
            documents_.erase(stringValue(get(td, "uri")));
            return;
        }
        if (method == "textDocument/completion") {
            writeResponse(id, completion());
            return;
        }
        if (method == "textDocument/hover") {
            const auto td = get(params, "textDocument");
            const std::string uri = stringValue(get(td, "uri"));
            const auto position = get(params, "position");
            const std::size_t line = static_cast<std::size_t>(numberValue(get(position, "line")));
            const std::size_t character =
                static_cast<std::size_t>(numberValue(get(position, "character")));
            writeResponse(id, hover(documents_[uri].text, line, character));
            return;
        }
        if (method == "textDocument/definition") {
            const auto td = get(params, "textDocument");
            const std::string uri = stringValue(get(td, "uri"));
            const auto position = get(params, "position");
            const std::size_t line = static_cast<std::size_t>(numberValue(get(position, "line")));
            const std::size_t character =
                static_cast<std::size_t>(numberValue(get(position, "character")));
            writeResponse(id, definition(uri, documents_[uri].text, line, character));
            return;
        }
    }

    std::shared_ptr<Json> completion() {
        const std::vector<std::string> labels = {
            "nijama", "ankhe", "baagam", "pedda_baagam", "akshar", "padam",
            "khaali", "nijam", "abaddham", "sunyam", "stiram", "aite",
            "kakapothe", "unnanta_varaku", "cheyi", "prati", "aapu",
            "konasaagu", "ennuko", "sandarbham", "saadharanam", "kriya",
            "ivvu", "chupi", "pampu", "read_line", "to_ankhe", "to_baagam",
            "to_pedda_baagam", "to_padam", "length", "substring", "contains",
            "game_open", "game_next_frame", "key_down", "clear",
            "draw_rect", "draw_text", "present"};
        std::vector<std::shared_ptr<Json>> items;
        for (const auto& label : labels) {
            std::map<std::string, std::shared_ptr<Json>> item;
            item["label"] = Json::stringValue(label);
            item["kind"] = Json::numberValue(
                label=="chupi"||label=="game_open"||label=="game_next_frame"||
                label=="key_down"||label=="clear"||label=="draw_rect"||
                label=="draw_text"||label=="present" ? 3 : 14);
            item["detail"] = Json::stringValue(
                label == "chupi" ? "V1 built-in output" :
                label=="game_open"||label=="game_next_frame"||
                label=="key_down"||label=="clear"||label=="draw_rect"||
                label=="draw_text"||label=="present"
                    ? "Native SDL3 graphics function" :
                label == "read_line" || label == "to_ankhe" ||
                label == "to_baagam" || label == "to_pedda_baagam" ||
                label == "to_padam" || label == "length" ||
                label == "substring" || label == "contains"
                    ? "V1 standard-library built-in" :
                label == "nijama" || label == "ankhe" || label == "baagam" ||
                label == "pedda_baagam" || label == "akshar" ||
                label == "padam" || label == "khaali"
                    ? "V1 type" : "V1 keyword");
            items.push_back(Json::objectValue(std::move(item)));
        }
        return Json::arrayValue(std::move(items));
    }

    std::shared_ptr<Json> hover(const std::string& text,
                                std::size_t line,
                                std::size_t character) {
        const auto symbols = identifiers(text);
        std::string word;
        for (const auto& symbol : symbols) {
            if (symbol.line == line && character >= symbol.character &&
                character <= symbol.character + symbol.name.size()) {
                word = symbol.name;
                break;
            }
        }
        std::map<std::string, std::string> help = {
            {"nijama", "V1 boolean type."}, {"ankhe", "V1 signed 64-bit integer type."},
            {"baagam", "V1 single-precision floating type."},
            {"pedda_baagam", "V1 double-precision floating type."},
            {"akshar", "V1 Unicode character type."}, {"padam", "V1 UTF-8 string type."},
            {"khaali", "V1 no-value function return type."},
            {"nijam", "V1 boolean true."}, {"abaddham", "V1 boolean false."},
            {"stiram", "V1 immutable location modifier."},
            {"aite", "V1 if statement."}, {"kakapothe", "V1 else statement."},
            {"unnanta_varaku", "V1 while loop."}, {"cheyi", "V1 do loop."},
            {"prati", "V1 C-style for loop."}, {"aapu", "V1 break."},
            {"konasaagu", "V1 continue."}, {"ennuko", "V1 switch."},
            {"sandarbham", "V1 switch case."}, {"saadharanam", "V1 switch default."},
            {"kriya", "V1 function declaration."}, {"ivvu", "V1 return."},
            {"chupi", "V1 built-in output."},
            {"pampu", "V1 reserved export keyword; not a return keyword."},
            {"read_line", "V1 standard-library input."},
            {"to_ankhe", "V1 string-to-integer conversion."},
            {"to_baagam", "V1 string-to-single conversion."},
            {"to_pedda_baagam", "V1 string-to-double conversion."},
            {"to_padam", "V1 printable-value-to-string conversion."},
            {"length", "V1 Unicode string length."},
            {"substring", "V1 Unicode substring."},
            {"contains", "V1 exact string containment."},
            {"game_open", "Native SDL3 window open."},
            {"game_next_frame", "Native SDL3 event/frame update."},
            {"key_down", "Native SDL3 keyboard state."},
            {"clear", "Native SDL3 clear screen."},
            {"draw_rect", "Native SDL3 rectangle draw."},
            {"draw_text", "Native SDL3 debug text draw."},
            {"present", "Native SDL3 present frame."}};
        const auto found = help.find(word);
        if (found == help.end()) return Json::null();
        const std::string contents =
            "{\"kind\":\"markdown\",\"value\":\"" + jsonEscape(found->second) + "\"}";
        return JsonParser("{\"contents\":" + contents + "}").parse();
    }

    std::shared_ptr<Json> definition(const std::string& uri,
                                     const std::string& text,
                                     std::size_t line,
                                     std::size_t character) {
        const auto target = findDefinition(text, line, character);
        if (!target) return Json::null();
        const std::string range =
            "{\"start\":{\"line\":" + std::to_string(target->line) +
            ",\"character\":" + std::to_string(target->character) +
            "},\"end\":{\"line\":" + std::to_string(target->line) +
            ",\"character\":" + std::to_string(target->character +
                                                target->name.size()) + "}}";
        return JsonParser("{\"uri\":\"" + jsonEscape(uri) +
                          "\",\"range\":" + range + "}").parse();
    }

    void publishDiagnostics(const std::string& uri) {
        const auto found = documents_.find(uri);
        if (found == documents_.end()) return;
        const std::string source =
            (std::filesystem::current_path() /
             ("babu-lsp-" + std::to_string(std::chrono::steady_clock::now().time_since_epoch().count()) +
              ".babu")).string();
        const std::string output = source + ".out";
        const std::string error = source + ".err";
        {
            std::ofstream file(source, std::ios::binary);
            file << found->second.text;
        }
        const std::string command =
            shellCommand(interpreter_, source, output, error);
        std::cerr << "BABU-LSP interpreter command: " << command << '\n';
        const int commandResult = std::system(command.c_str());
        std::cerr << "BABU-LSP interpreter exit: " << commandResult << '\n';
        std::ifstream errorFile(error, std::ios::binary);
        std::stringstream errorText;
        errorText << errorFile.rdbuf();
        std::remove(source.c_str());
        std::remove(output.c_str());
        std::remove(error.c_str());
        std::vector<std::shared_ptr<Json>> diagnostics;
        const std::regex location(":(\\d+):(\\d+): లోపం\\[([A-Z0-9]+)\\]: (.*)");
        std::smatch match;
        const std::string errors = errorText.str();
        std::cerr << "BABU-LSP interpreter stderr: " << errors << '\n';
        if (std::regex_search(errors, match, location)) {
            const std::size_t line = std::stoull(match[1].str()) - 1;
            const std::size_t character = std::stoull(match[2].str()) - 1;
            const std::string code = match[3].str();
            const std::string message = match[4].str();
            const std::string range =
                "{\"start\":{\"line\":" + std::to_string(line) +
                ",\"character\":" + std::to_string(character) +
                "},\"end\":{\"line\":" + std::to_string(line) +
                ",\"character\":" + std::to_string(character + 1) + "}}";
            const std::string diagnostic =
                "{\"range\":" + range + ",\"severity\":1,\"source\":\"babu\","
                "\"code\":\"" + jsonEscape(code) + "\","
                "\"message\":\"" + jsonEscape(message) + "\"}";
            diagnostics.push_back(JsonParser(diagnostic).parse());
        } else if (!errors.empty()) {
            const std::string diagnostic =
                "{\"range\":{\"start\":{\"line\":0,\"character\":0},"
                "\"end\":{\"line\":0,\"character\":1}},\"severity\":1,"
                "\"source\":\"babu\",\"message\":\"" + jsonEscape(errors) + "\"}";
            diagnostics.push_back(JsonParser(diagnostic).parse());
        }
        std::string diagnosticsJson = "[";
        for (std::size_t i = 0; i < diagnostics.size(); ++i) {
            if (i) diagnosticsJson += ",";
            diagnosticsJson += jsonSerialize(diagnostics[i]);
        }
        diagnosticsJson += "]";
        writeNotification("textDocument/publishDiagnostics",
                          "{\"uri\":\"" + jsonEscape(uri) +
                          "\",\"diagnostics\":" + diagnosticsJson + "}");
    }
};

} // namespace

int main(int argc, char** argv) {
#ifdef _WIN32
    _setmode(_fileno(stdin), _O_BINARY);
    _setmode(_fileno(stdout), _O_BINARY);
#endif
    std::string interpreter;
    for (int i = 1; i < argc; ++i) {
        if (std::string(argv[i]) == "--interpreter" && i + 1 < argc) {
            interpreter = argv[++i];
        }
    }
    if (interpreter.empty()) {
#ifdef _WIN32
        interpreter = "babu.exe";
#else
        interpreter = "babu";
#endif
    }
    Server(interpreter).run();
    return 0;
}

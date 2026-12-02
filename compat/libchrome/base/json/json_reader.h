#ifndef ECCOMPAT_LIBCHROME_JSON_READER_H_
#define ECCOMPAT_LIBCHROME_JSON_READER_H_

#include <cctype>
#include <cstddef>
#include <cstdlib>
#include <cstring>
#include <memory>
#include <optional>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace base {

inline constexpr int JSON_PARSE_RFC = 0;

struct JsonNode;

class Value {
 public:
  class Dict;
  class List;

  Value() = default;
  explicit Value(std::shared_ptr<JsonNode> node) : node_(std::move(node)) {}

  Dict* GetIfDict() const;
  List* GetIfList() const;
  const std::string* GetIfString() const;

 private:
  std::shared_ptr<JsonNode> node_;
};

class Value::Dict {
 public:
  Dict() = default;
  explicit Dict(std::shared_ptr<JsonNode> node) : node_(std::move(node)) {}
  Dict(const Dict&) = delete;
  Dict& operator=(const Dict&) = delete;

  std::string* FindString(std::string_view key) const;
  std::optional<int> FindInt(std::string_view key) const;
  Dict* FindDict(std::string_view key) const;
  List* FindList(std::string_view key) const;

  class const_iterator {
   public:
    using iterator_category = std::forward_iterator_tag;
    using value_type = std::pair<std::string, Value>;
    using difference_type = std::ptrdiff_t;
    using pointer = const value_type*;
    using reference = const value_type&;

    const_iterator() = default;
    const_iterator(const std::vector<std::pair<std::string, std::shared_ptr<JsonNode>>>* entries,
                   std::size_t index)
        : entries_(entries), index_(index) {}

    value_type operator*() const;
    const_iterator& operator++() { ++index_; return *this; }
    const_iterator operator++(int) { const_iterator copy = *this; ++*this; return copy; }
    bool operator==(const const_iterator& other) const { return index_ == other.index_; }
    bool operator!=(const const_iterator& other) const { return !(*this == other); }

   private:
    const std::vector<std::pair<std::string, std::shared_ptr<JsonNode>>>* entries_ = nullptr;
    std::size_t index_ = 0;
  };

  const_iterator begin() const;
  const_iterator end() const;

 private:
  std::shared_ptr<JsonNode> node_;
};

class Value::List {
 public:
  List() = default;
  explicit List(std::shared_ptr<JsonNode> node) : node_(std::move(node)) {}
  List(const List&) = delete;
  List& operator=(const List&) = delete;

  std::size_t size() const;
  Value operator[](std::size_t index) const;

 private:
  std::shared_ptr<JsonNode> node_;
};

struct JsonNode {
  enum class Type { kNull, kBool, kInt, kString, kArray, kObject };

  Type type = Type::kNull;
  bool boolean = false;
  int integer = 0;
  std::string string;
  std::vector<std::shared_ptr<JsonNode>> array;
  std::vector<std::pair<std::string, std::shared_ptr<JsonNode>>> object;
  mutable std::shared_ptr<Value::Dict> dict_cache;
  mutable std::shared_ptr<Value::List> list_cache;
};

inline Value::Dict* Value::GetIfDict() const {
  if (!node_ || node_->type != JsonNode::Type::kObject) return nullptr;
  if (!node_->dict_cache) node_->dict_cache = std::make_shared<Value::Dict>(node_);
  return node_->dict_cache.get();
}

inline Value::List* Value::GetIfList() const {
  if (!node_ || node_->type != JsonNode::Type::kArray) return nullptr;
  if (!node_->list_cache) node_->list_cache = std::make_shared<Value::List>(node_);
  return node_->list_cache.get();
}

inline const std::string* Value::GetIfString() const {
  if (!node_ || node_->type != JsonNode::Type::kString) return nullptr;
  return &node_->string;
}

inline std::string* Value::Dict::FindString(std::string_view key) const {
  if (!node_) return nullptr;
  for (const auto& entry : node_->object) {
    if (entry.first == key) {
      if (entry.second->type != JsonNode::Type::kString) return nullptr;
      return &entry.second->string;
    }
  }
  return nullptr;
}

inline std::optional<int> Value::Dict::FindInt(std::string_view key) const {
  if (!node_) return std::nullopt;
  for (const auto& entry : node_->object) {
    if (entry.first == key) {
      if (entry.second->type != JsonNode::Type::kInt) return std::nullopt;
      return entry.second->integer;
    }
  }
  return std::nullopt;
}

inline Value::Dict* Value::Dict::FindDict(std::string_view key) const {
  if (!node_) return nullptr;
  for (const auto& entry : node_->object) {
    if (entry.first == key) {
      Value value(entry.second);
      return value.GetIfDict();
    }
  }
  return nullptr;
}

inline Value::List* Value::Dict::FindList(std::string_view key) const {
  if (!node_) return nullptr;
  for (const auto& entry : node_->object) {
    if (entry.first == key) {
      Value value(entry.second);
      return value.GetIfList();
    }
  }
  return nullptr;
}

inline Value::Dict::const_iterator Value::Dict::begin() const {
  return const_iterator(node_ ? &node_->object : nullptr, 0);
}

inline Value::Dict::const_iterator Value::Dict::end() const {
  return const_iterator(node_ ? &node_->object : nullptr, node_ ? node_->object.size() : 0);
}

inline Value::Dict::const_iterator::value_type Value::Dict::const_iterator::operator*() const {
  return value_type(entries_->at(index_).first, Value(entries_->at(index_).second));
}

inline std::size_t Value::List::size() const {
  return node_ ? node_->array.size() : 0;
}

inline Value Value::List::operator[](std::size_t index) const {
  if (!node_ || index >= node_->array.size()) return Value();
  return Value(node_->array[index]);
}

class JsonParser {
 public:
  explicit JsonParser(const std::string& text) : text_(text) {}

  std::shared_ptr<JsonNode> Parse() {
    SkipWhitespace();
    std::shared_ptr<JsonNode> node = ParseValue();
    if (!node) return nullptr;
    SkipWhitespace();
    if (position_ != text_.size()) return nullptr;
    return node;
  }

 private:
  void SkipWhitespace() {
    while (position_ < text_.size() &&
           (text_[position_] == ' ' || text_[position_] == '\t' ||
            text_[position_] == '\n' || text_[position_] == '\r')) {
      ++position_;
    }
  }

  bool Consume(char expected) {
    if (position_ < text_.size() && text_[position_] == expected) {
      ++position_;
      return true;
    }
    return false;
  }

  std::shared_ptr<JsonNode> ParseValue() {
    if (position_ >= text_.size()) return nullptr;
    switch (text_[position_]) {
      case '{': return ParseObject();
      case '[': return ParseArray();
      case '"': return ParseStringNode();
      case 't': return ParseLiteral("true", true);
      case 'f': return ParseLiteral("false", false);
      case 'n': return ParseLiteral("null", false);
      default: return ParseNumber();
    }
  }

  std::shared_ptr<JsonNode> ParseLiteral(const char* literal, bool boolean) {
    const std::size_t length = std::strlen(literal);
    if (text_.compare(position_, length, literal) != 0) return nullptr;
    position_ += length;
    if (std::strcmp(literal, "null") == 0) return std::make_shared<JsonNode>();
    auto node = std::make_shared<JsonNode>();
    node->type = JsonNode::Type::kBool;
    node->boolean = boolean;
    return node;
  }

  std::shared_ptr<JsonNode> ParseNumber() {
    std::size_t start = position_;
    if (position_ < text_.size() && (text_[position_] == '-' || text_[position_] == '+')) ++position_;
    bool has_digits = false;
    while (position_ < text_.size() && std::isdigit(static_cast<unsigned char>(text_[position_]))) {
      ++position_;
      has_digits = true;
    }
    bool is_integer = true;
    if (position_ < text_.size() && text_[position_] == '.') {
      is_integer = false;
      ++position_;
      while (position_ < text_.size() && std::isdigit(static_cast<unsigned char>(text_[position_]))) ++position_;
    }
    if (position_ < text_.size() && (text_[position_] == 'e' || text_[position_] == 'E')) {
      is_integer = false;
      ++position_;
      if (position_ < text_.size() && (text_[position_] == '-' || text_[position_] == '+')) ++position_;
      while (position_ < text_.size() && std::isdigit(static_cast<unsigned char>(text_[position_]))) ++position_;
    }
    if (!has_digits) return nullptr;
    auto node = std::make_shared<JsonNode>();
    node->type = JsonNode::Type::kInt;
    const std::string token = text_.substr(start, position_ - start);
    if (is_integer) {
      node->integer = static_cast<int>(std::strtoll(token.c_str(), nullptr, 10));
    } else {
      node->integer = static_cast<int>(std::strtod(token.c_str(), nullptr));
    }
    return node;
  }

  std::shared_ptr<JsonNode> ParseStringNode() {
    auto node = std::make_shared<JsonNode>();
    node->type = JsonNode::Type::kString;
    if (!ParseStringContent(&node->string)) return nullptr;
    return node;
  }

  bool ParseStringContent(std::string* output) {
    if (!Consume('"')) return false;
    while (position_ < text_.size()) {
      char character = text_[position_++];
      if (character == '"') return true;
      if (character == '\\') {
        if (position_ >= text_.size()) return false;
        char escaped = text_[position_++];
        switch (escaped) {
          case '"': output->push_back('"'); break;
          case '\\': output->push_back('\\'); break;
          case '/': output->push_back('/'); break;
          case 'b': output->push_back('\b'); break;
          case 'f': output->push_back('\f'); break;
          case 'n': output->push_back('\n'); break;
          case 'r': output->push_back('\r'); break;
          case 't': output->push_back('\t'); break;
          case 'u': {
            if (position_ + 4 > text_.size()) return false;
            const std::string hex = text_.substr(position_, 4);
            position_ += 4;
            output->push_back(static_cast<char>(std::strtol(hex.c_str(), nullptr, 16)));
            break;
          }
          default: return false;
        }
      } else {
        output->push_back(character);
      }
    }
    return false;
  }

  std::shared_ptr<JsonNode> ParseObject() {
    if (!Consume('{')) return nullptr;
    auto node = std::make_shared<JsonNode>();
    node->type = JsonNode::Type::kObject;
    SkipWhitespace();
    if (Consume('}')) return node;
    while (true) {
      SkipWhitespace();
      std::string key;
      if (!ParseStringContent(&key)) return nullptr;
      SkipWhitespace();
      if (!Consume(':')) return nullptr;
      SkipWhitespace();
      auto value = ParseValue();
      if (!value) return nullptr;
      node->object.emplace_back(std::move(key), std::move(value));
      SkipWhitespace();
      if (Consume(',')) continue;
      if (Consume('}')) return node;
      return nullptr;
    }
  }

  std::shared_ptr<JsonNode> ParseArray() {
    if (!Consume('[')) return nullptr;
    auto node = std::make_shared<JsonNode>();
    node->type = JsonNode::Type::kArray;
    SkipWhitespace();
    if (Consume(']')) return node;
    while (true) {
      SkipWhitespace();
      auto value = ParseValue();
      if (!value) return nullptr;
      node->array.push_back(std::move(value));
      SkipWhitespace();
      if (Consume(',')) continue;
      if (Consume(']')) return node;
      return nullptr;
    }
  }

  const std::string& text_;
  std::size_t position_ = 0;
};

class JSONReader {
 public:
  static std::optional<Value> Read(const char* json, int /*options*/ = JSON_PARSE_RFC) {
    if (json == nullptr) return std::nullopt;
    const std::string text(json);
    JsonParser parser(text);
    std::shared_ptr<JsonNode> node = parser.Parse();
    if (!node) return std::nullopt;
    return Value(std::move(node));
  }
};

}

#endif

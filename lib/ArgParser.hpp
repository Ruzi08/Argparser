#pragma once
#include <map>
#include <sstream>
#include <string>
#include <vector>
#include <iostream>
namespace ArgumentParser {

class ArgParser;

class Argument {
   public:
    enum class Status { Free, Default, Defined };
    Status GetStatus() { return status; }
    void SetStatus(Status status) { this->status = status; }
    ArgParser* parser = nullptr;
    Argument(char short_name, const char* full_name = "", const char* desc = "") : short_name(short_name), full_name(full_name), desc(desc) {}
    Argument(const char* full_name = "", const char* desc = "") : full_name(full_name), desc(desc) {}
    virtual bool SetValue(const std::string& value) = 0;
    const char GetShortName() { return short_name; }
    std::string_view GetFullName() { return full_name; }
    std::string_view GetDesc() { return desc; }
    const bool GetMulti() { return multi; }
    int GetMultiValue() {return multivalue; }
    virtual bool CheckStatus() = 0;
    virtual bool IsFlag() { return 0; }
    virtual ~Argument() = default;
    Argument(const Argument&) = delete;
    Argument& operator=(const Argument&) = delete;
   protected:
    bool value_new = 0;
    char short_name = '\0';
    const char* full_name = "";
    const char* desc = "";

    bool multi = false;
    int multivalue = 0;
    Status status = Status::Free;
};

class IntArgument : public Argument {
    int* value = nullptr;
    std::vector<int>* values = nullptr;

   public:
    using Argument::Argument;

    ~IntArgument() {
        if (!value_new) {
            return;
        }
        if (multi) {
            delete values;
        } else {
            delete value;
        }
    }

    bool SetValue(const std::string& value) override;
    const int GetValue();
    bool CheckStatus() override;
    const std::vector<int>& GetValues();
    IntArgument& Default(int value);
    IntArgument& MultiValue(int value = 0);
    IntArgument& Positional();
    IntArgument& StoreValue(int& value);
    IntArgument& StoreValues(std::vector<int>& values);
};

class StringArgument : public Argument {
    std::string* value = nullptr;
    std::vector<std::string>* values = nullptr;

   public:
    using Argument::Argument;

    ~StringArgument() {
        if (!value_new) {
            return;
        }
        if (multi) {
            delete values;
        } else {
            delete value;
        }
    }

    bool SetValue(const std::string& value) override;
    const std::string& GetValue();
    bool CheckStatus() override;
    const std::vector<std::string>& GetValues();
    StringArgument& Default(const char* value);
    StringArgument& MultiValue(int value = 0);
    StringArgument& Positional();
    StringArgument& StoreValue(std::string& value);
    StringArgument& StoreValues(std::vector<std::string>& values);
};

class FlagArgument : public Argument {
    bool* value = nullptr;
    std::vector<bool>* values = nullptr;

   public:
    FlagArgument(char short_name, const char* full_name = "", const char* desc = "") : Argument(short_name, full_name, desc) {
        status = Status::Default;
    }
    FlagArgument(const char* full_name = "", const char* desc = "") : Argument(full_name, desc) {
        status = Status::Default;
    }
    ~FlagArgument() {
        if (!value_new) {
            return;
        }
        if (multi) {
            delete values;
        } else {
            delete value;
        }
    }
    bool SetValue(const std::string& value) override;
    const bool GetValue();
    bool CheckStatus() override;
    const std::vector<bool>& GetValues();
    FlagArgument& Default(bool value);
    FlagArgument& MultiValue(int value = 0);
    FlagArgument& Positional();
    FlagArgument& StoreValue(bool& value);
    FlagArgument& StoreValues(std::vector<bool>& values);
    bool IsFlag() override { return 1; }
};

class HelpArgument : public Argument {
   public:
    using Argument::Argument;
    bool SetValue(const std::string& value) override;
    void Enable() { status = Status::Defined; }
    bool CheckStatus() override {
      return status != Status::Free;
    }
};

class ArgParser {
   private:
    std::string name;
    std::vector<Argument*> all_arguments;
    std::map<char, Argument*> short_name_arguments;
    std::map<std::string, Argument*> full_name_arguments;

    Argument* Find(char short_name);
    Argument* Find(const std::string& full_name);
    HelpArgument* help_argument = nullptr;
    bool CheckStatus();
   public:
    Argument* positional_argument = nullptr;
    ArgParser(const char* program_name) { name = program_name; }
    IntArgument& AddIntArgument(char short_name, const char* full_name = "", const char* desc = "");
    StringArgument& AddStringArgument(char short_name, const char* full_name = "", const char* desc = "");
    FlagArgument& AddFlag(char short_name, const char* full_name = "", const char* desc = "");
    void AddHelp(char short_name, const char* full_name = "", const char* desc = "");

    IntArgument& AddIntArgument(const char* full_name, const char* desc = "");
    StringArgument& AddStringArgument(const char* full_name, const char* desc = "");
    FlagArgument& AddFlag(const char* full_name, const char* desc = "");
    void AddHelp(const char* full_name, const char* desc = "");
    const int GetIntValue(char short_name, int index = -1);
    const std::string& GetStringValue(char short_name, int index = -1);
    const bool GetFlag(char short_name, int index = -1);

    const int GetIntValue(const char* full_name, int index = -1);
    const std::string& GetStringValue(const char* full_name, int index = -1);
    const bool GetFlag(const char* full_name, int index = -1);

    bool Parse(std::vector<std::string> argv);
    bool Parse(int argc, char** argv);
    bool Help();
    std::string HelpDescription();

    ~ArgParser() {
        for (Argument* argument : all_arguments) {
            delete argument;
        }
        if (help_argument) {
            delete help_argument;
        }
    }
    ArgParser(const ArgParser&) = delete;
    ArgParser& operator=(const ArgParser&) = delete;
};

}  // namespace ArgumentParser

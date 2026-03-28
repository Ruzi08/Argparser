#include "ArgParser.hpp"
#include <string>
using namespace ArgumentParser;


IntArgument& ArgParser::AddIntArgument(char short_name, const char* full_name, const char* desc) {
    Argument* value = new IntArgument(short_name, full_name, desc);
    value->parser = this;
    all_arguments.push_back(value);
    if (full_name != std::string("")) {
        full_name_arguments[full_name] = value;
    }
    short_name_arguments[short_name] = value;
    return *static_cast<IntArgument*>(value);
}

StringArgument& ArgParser::AddStringArgument(char short_name, const char* full_name, const char* desc) {
    Argument* value = new StringArgument(short_name, full_name, desc);
    value->parser = this;
    all_arguments.push_back(value);
    if (full_name != std::string("")) {
        full_name_arguments[full_name] = value;
    }
    short_name_arguments[short_name] = value;
    return *static_cast<StringArgument*>(value);
}

FlagArgument& ArgParser::AddFlag(char short_name, const char* full_name, const char* desc) {
    Argument* value = new FlagArgument(short_name, full_name, desc);
    value->parser = this;
    all_arguments.push_back(value);
    if (full_name != std::string("")) {
        full_name_arguments[full_name] = value;
    }
    short_name_arguments[short_name] = value;
    return *static_cast<FlagArgument*>(value);
}

IntArgument& ArgParser::AddIntArgument(const char* full_name, const char* desc) {
    Argument* value = new IntArgument(full_name, desc);
    value->parser = this;
    all_arguments.push_back(value);
    if (full_name != std::string("")) {
        full_name_arguments[full_name] = value;
    }
    return *static_cast<IntArgument*>(value);
}

StringArgument& ArgParser::AddStringArgument(const char* full_name, const char* desc) {
    Argument* value = new StringArgument(full_name, desc);
    value->parser = this;
    all_arguments.push_back(value);
    if (full_name != std::string("")) {
        full_name_arguments[full_name] = value;
    }
    return *static_cast<StringArgument*>(value);
}

FlagArgument& ArgParser::AddFlag(const char* full_name, const char* desc) {
    Argument* value = new FlagArgument(full_name, desc);
    value->parser = this;
    all_arguments.push_back(value);
    if (full_name != std::string("")) {
        full_name_arguments[full_name] = value;
    }
    return *static_cast<FlagArgument*>(value);
}

void ArgParser::AddHelp(char short_name, const char* full_name, const char* desc) { help_argument = new HelpArgument(short_name, full_name, desc); }

void ArgParser::AddHelp(const char* full_name, const char* desc) { help_argument = new HelpArgument(full_name, desc); }


Argument* ArgParser::Find(const std::string& full_name) {
    Argument* argument = nullptr;
    if (full_name_arguments.find(full_name) != full_name_arguments.end()) {
        argument = full_name_arguments[full_name];
    }
    return argument;
}

Argument* ArgParser::Find(char short_name) {
    Argument* argument = nullptr;
    if (short_name_arguments.find(short_name) != short_name_arguments.end()) {
        argument = short_name_arguments[short_name];
    }
    return argument;
}

const int ArgParser::GetIntValue(char short_name, int index) {
    IntArgument* argument = dynamic_cast<IntArgument*>(Find(short_name));
    if (argument == nullptr) {
        return 0;
    }
    if (!argument->GetMulti()) {
        return argument->GetValue();
    }
    if (index < 0 || index >= argument->GetValues().size()) {
        return 0;
    }
    return argument->GetValues().at(index);
}
const std::string& ArgParser::GetStringValue(char short_name, int index) {
    StringArgument* argument = dynamic_cast<StringArgument*>(Find(short_name));
    static const std::string empty = "";
    if (argument == nullptr) {
        return empty;
    }
    if (!argument->GetMulti()) {
        return argument->GetValue();
    }
    if (index < 0 || index >= argument->GetValues().size()) {
        return empty;
    }
    return argument->GetValues().at(index);
}
const bool ArgParser::GetFlag(char short_name, int index) {
    FlagArgument* argument = dynamic_cast<FlagArgument*>(Find(short_name));
    if (argument == nullptr) {
        return 0;
    }
    if (!argument->GetMulti()) {
        return argument->GetValue();
    }
    if (index < 0 || index >= argument->GetValues().size()) {
        return -1;
    }
    return argument->GetValues().at(index);
}

const int ArgParser::GetIntValue(const char* full_name, int index) {
    IntArgument* argument = dynamic_cast<IntArgument*>(Find(full_name));
    if (argument == nullptr) {
        return -1;
    }
    if (!argument->GetMulti()) {
        return argument->GetValue();
    }
    if (index < 0 || index >= argument->GetValues().size()) {
        return -1;
    }
    return argument->GetValues().at(index);
}
const std::string& ArgParser::GetStringValue(const char* full_name, int index) {
    StringArgument* argument = dynamic_cast<StringArgument*>(Find(full_name));
    static const std::string empty = "";
    if (argument == nullptr) {
        return empty;
    }
    if (!argument->GetMulti()) {
        return argument->GetValue();
    }
    if (index < 0 || index >= argument->GetValues().size()) {
        return empty;
    }
    return argument->GetValues().at(index);
}
const bool ArgParser::GetFlag(const char* full_name, int index) {
    FlagArgument* argument = dynamic_cast<FlagArgument*>(Find(full_name));
    if (argument == nullptr) {
        return 0;
    }
    if (!argument->GetMulti()) {
        return argument->GetValue();
    }
    if (index < 0 || index >= argument->GetValues().size()) {
        return 0;
    }
    return argument->GetValues().at(index);
}

bool ArgParser::Parse(std::vector<std::string> commands) {
    bool flag = 0;
    for (size_t i = 1; i < commands.size(); ++i) {
        std::string& word = commands[i];
        if (word.length() < 1) {
            continue;
        }
        if (word.length() >= 2 && word[0] == '-') {
            bool is_full_name = (word.length() > 2 && word[1] == '-');
            int iter = word.find('=');
            size_t word_start = 1 + is_full_name;
            if (iter == -1) {
                std::string arg_name = word.substr(word_start, word.length() - word_start);
                bool is_flag;
                if (help_argument && help_argument->GetFullName() == arg_name) {
                    help_argument->Enable();
                    continue;
                }
                if (is_full_name) {
                    Argument* argument = Find(arg_name);
                    if (argument == nullptr) continue;
                    bool is_flag = argument->IsFlag();
                    if (!is_flag && i + 1 < commands.size()) {
                        argument->SetValue(commands[i + 1]);
                        i++;
                    } else {
                        argument->SetValue("");
                    }
                } else {
                    if (arg_name.length() == 1) {
                        Argument* argument = Find(arg_name[0]);
                        if (argument == nullptr) continue;
                        bool is_flag = argument->IsFlag();
                        if (!is_flag && i + 1 < commands.size()) {
                            argument->SetValue(commands[i + 1]);
                            i++;
                        } else {
                            argument->SetValue("true");
                        }
                    } else {
                        for (int i = 0; i < arg_name.length(); ++i) {
                            Argument* argument = Find(arg_name[i]);
                            if (argument == nullptr) continue;
                            argument->SetValue("");
                        }
                    }
                }
            } else {
                std::string arg_name = word.substr(word_start, iter - word_start);
                std::string value = word.substr(iter + 1, word.length() - iter - 1);
                if (is_full_name) {
                    Argument* argument = Find(arg_name);
                    if (argument == nullptr) continue;
                    argument->SetValue(value);
                } else {
                    Argument* argument = Find(arg_name[0]);
                    if (argument == nullptr) continue;
                    argument->SetValue(value);
                }
            }
        } else if (positional_argument) {
            positional_argument->SetValue(word);
        }
    }
    return CheckStatus();
}
bool ArgParser::Parse(int argc, char** argv) {
    std::vector<std::string> commands(argc);
    for (int i = 0; i < argc; ++i) {
        commands[i] = static_cast<std::string>(argv[i]);
    }
    return Parse(commands);
}

bool ArgParser::Help() { return help_argument ? help_argument->CheckStatus() : 0; }

bool ArgParser::CheckStatus() {
    if (help_argument && this->help_argument->GetStatus() != Argument::Status::Free) {
        std::cout << HelpDescription();
        return 1;
    }
    for (Argument* argument : all_arguments) {
        if (!argument->CheckStatus()) {
            return 0;
        }
    }
    return 1;
}

std::string ArgParser::HelpDescription() {
    std::stringstream out;
    out << name << '\n';
    out << "Some Description about program\n";
    out << '\n';
    for (Argument* argument : all_arguments) {
        if (argument->GetShortName()) {
            out << '-';
            out << argument->GetShortName() << ", ";
        } else {
            out << "    ";
        }
        if (argument->GetFullName() != "") {
            out << "--";
            out << argument->GetFullName() << ", ";
        }
        out << argument->GetDesc() << '\n';
    }
    out << '\n';
    if (help_argument->GetShortName()) {
        out << '-';
        out << help_argument->GetShortName() << ", ";
    } else {
        out << "    ";
    }
    if (help_argument->GetFullName() != "") {
        out << "--";
        out << help_argument->GetFullName() << ", ";
    }
    out << help_argument->GetDesc() << '\n';
    return out.str();
}

bool IntArgument::SetValue(const std::string& value) {
    if (status == Status::Defined || value == "") {
        return false;
    }
    if (multi) {
        if (!this->values) {
            this->values = new std::vector<int>;
            this->value_new = 1;
        }
        this->values->push_back(std::stoi(value));
        status = Status::Default;
    } else {
        if (!this->value) {
            this->value = new int(std::stoi(value));
            this->value_new = 1;
        }
        *this->value = std::stoi(value);
        status = Status::Defined;
    }
    return true;
}

const int IntArgument::GetValue() {
    if (this->value) {
        return *this->value;
    } else {
        return 0;
    }
}

bool IntArgument::CheckStatus() { return (status != Status::Free) && (!multi || (values && multivalue <= values->size())); }

const std::vector<int>& IntArgument::GetValues() {
    if (this->values) {
        return *this->values;
    } else {
        static const std::vector<int> empty;
        return empty;
    }
}

IntArgument& IntArgument::Default(int value) {
    status = Status::Default;
    this->value = new int{value};
    this->value_new = 1;
    return *this;
}
IntArgument& IntArgument::MultiValue(int value) {
    multi = true;
    multivalue = value;
    return *this;
}
IntArgument& IntArgument::Positional() {
    if (!this->parser->positional_argument) {
        this->parser->positional_argument = this;
    }
    return *this;
}
IntArgument& IntArgument::StoreValue(int& value) {
    if (!multi) {
        this->value = &value;
    }
    return *this;
}
IntArgument& IntArgument::StoreValues(std::vector<int>& values) {
    if (multi) {
        this->values = &values;
    }
    return *this;
}

bool StringArgument::SetValue(const std::string& value) {
    if (status == Status::Defined) {
        return false;
    }
    if (multi) {
        if (!this->values) {
            this->values = new std::vector<std::string>;
            this->value_new = 1;
        }
        this->values->push_back(value);
        status = Status::Default;
    } else {
        if (!this->value) {
            this->value = new std::string(value);
            this->value_new = 1;
        }
        *this->value = value;
        status = Status::Defined;
    }
    return true;
}

const std::string& StringArgument::GetValue() {
    if (this->value) {
        return *this->value;
    } else {
        static const std::string empty = "";
        return empty;
    }
}

bool StringArgument::CheckStatus() { return (status != Status::Free) && (!multi || (values && multivalue <= values->size())); }

const std::vector<std::string>& StringArgument::GetValues() {
    if (this->values) {
        return *this->values;
    } else {
        static const std::vector<std::string> empty;
        return empty;
    }
}

StringArgument& StringArgument::Default(const char* value) {
    status = Status::Default;
    this->value = new std::string(value);
    this->value_new = 1;
    return *this;
}
StringArgument& StringArgument::MultiValue(int value) {
    multi = true;
    multivalue = value;
    return *this;
}
StringArgument& StringArgument::Positional() {
    if (!this->parser->positional_argument) {
        this->parser->positional_argument = this;
    }
    return *this;
}
StringArgument& StringArgument::StoreValue(std::string& value) {
    if (!multi) {
        this->value = &value;
    }
    return *this;
}
StringArgument& StringArgument::StoreValues(std::vector<std::string>& values) {
    if (multi) {
        this->values = &values;
    }
    return *this;
}

bool FlagArgument::SetValue(const std::string& value) {
    if (status == Status::Defined) {
        return false;
    }
    if (multi) {
        if (!this->values) {
            this->values = new std::vector<bool>;
            this->value_new = 1;
        }
        this->values->push_back(value != "false" || value != "False");
        status = Status::Default;
    } else {
        if (!this->value) {
            this->value = new bool(value != "false" || value != "False");
            this->value_new = 1;
        }
        *this->value = true;
        status = Status::Defined;
    }
    return true;
}

const bool FlagArgument::GetValue() {
    if (this->value) {
        return *this->value;
    } else {
        return 0;
    }
}

bool FlagArgument::CheckStatus() { return (status != Status::Free) && (!multi || (values && multivalue <= values->size())); }

const std::vector<bool>& FlagArgument::GetValues() {
    if (this->values) {
        return *this->values;
    } else {
        static const std::vector<bool> empty;
        return empty;
    }
}

FlagArgument& FlagArgument::Default(bool value) {
    status = Status::Default;
    this->value = new bool(value);
    this->value_new = 1;
    return *this;
}
FlagArgument& FlagArgument::MultiValue(int value) {
    multi = true;
    multivalue = value;
    return *this;
}
FlagArgument& FlagArgument::Positional() {
    if (!this->parser->positional_argument) {
        this->parser->positional_argument = this;
    }
    return *this;
}
FlagArgument& FlagArgument::StoreValue(bool& value) {
    if (!multi) {
        this->value = &value;
    }
    return *this;
}
FlagArgument& FlagArgument::StoreValues(std::vector<bool>& values) {
    if (multi) {
        this->values = &values;
    }
    return *this;
}

bool HelpArgument::SetValue(const std::string& value) { return false; }

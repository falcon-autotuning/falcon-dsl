%{
#include "parser.tab.hpp"

static std::string unescape_string(const std::string& s)
{
    std::string result;
    result.reserve(s.size());

    for (size_t i = 0; i < s.size(); ++i) {

        if (s[i] != '\\' || i + 1 >= s.size()) {
            result.push_back(s[i]);
            continue;
        }

        ++i;

        switch (s[i]) {

        case '"':
            result.push_back('"');
            break;

        case '\\':
            result.push_back('\\');
            break;

        case 'n':
            result.push_back('\n');
            break;

        case 't':
            result.push_back('\t');
            break;

        case 'r':
            result.push_back('\r');
            break;

        case 'a':
            result.push_back('\a');
            break;

        case 'b':
            result.push_back('\b');
            break;

        case 'f':
            result.push_back('\f');
            break;

        case 'v':
            result.push_back('\v');
            break;

        case 'x': {
            // Hexadecimal escape: \x1B
            unsigned int value = 0;
            int digits = 0;

            while (i + 1 < s.size() && digits < 2) {
                char c = s[i + 1];
                int digit = -1;

                if (c >= '0' && c <= '9')
                    digit = c - '0';
                else if (c >= 'a' && c <= 'f')
                    digit = c - 'a' + 10;
                else if (c >= 'A' && c <= 'F')
                    digit = c - 'A' + 10;

                if (digit < 0)
                    break;

                value = value * 16 + digit;
                ++i;
                ++digits;
            }

            if (digits == 0) {
                result.push_back('\\');
                result.push_back('x');
            } else {
                result.push_back(static_cast<char>(value));
            }

            break;
        }

        default: {
            // Octal escape: \033
            if (s[i] >= '0' && s[i] <= '7') {

                unsigned int value = s[i] - '0';
                int digits = 1;

                while (i + 1 < s.size() &&
                       digits < 3 &&
                       s[i + 1] >= '0' &&
                       s[i + 1] <= '7') {

                    value = value * 8 + (s[++i] - '0');
                    ++digits;
                }

                if (value > 255) {
                    throw std::runtime_error(
                        "Octal escape sequence exceeds byte range"
                    );
                }

                result.push_back(static_cast<char>(value));

            } else {
                // Preserve unknown escapes rather than silently
                // discarding their backslash.
                result.push_back('\\');
                result.push_back(s[i]);
            }

            break;
        }

        }
    }

    return result;
}

#undef YY_DECL
#define YY_DECL falcon::atc::Parser::symbol_type yylex(falcon::atc::Parser::location_type *loc)

int yycolumn = 1;

#define YY_USER_ACTION \
  loc->begin.line = loc->end.line = yylineno; \
  loc->begin.column = yycolumn; \
  loc->end.column = yycolumn + yyleng - 1; \
  yycolumn += yyleng;

#undef yyterminate
#define yyterminate() return falcon::atc::Parser::make_YYEOF(*loc)

using namespace falcon::atc;
%}

%option noyywrap
%option yylineno

%%

"mock"          { return Parser::make_MOCK(*loc); }
"autotuner"     { return Parser::make_AUTOTUNER(*loc); }
"routine"       { return Parser::make_ROUTINE(*loc); }
"state"         { return Parser::make_STATE(*loc); }
"import"        { return Parser::make_IMPORT(*loc); }
"ffimport"      { return Parser::make_FFIMPORT(*loc); }
"start"         { return Parser::make_START(*loc); }
"terminal"      { return Parser::make_TERMINAL(*loc); }
"if"            { return Parser::make_IF(*loc); }
"elif"          { return Parser::make_ELIF(*loc); }
"else"          { return Parser::make_ELSE(*loc); }
"for"           { return Parser::make_FOR(*loc); }
"in"            { return Parser::make_IN(*loc); }
"true"          { return Parser::make_TRUE(*loc); }
"false"         { return Parser::make_FALSE(*loc); }
"nil"           { return Parser::make_NIL(*loc); }
"struct"        { return Parser::make_STRUCT(*loc); }
"this"          { return Parser::make_THIS(*loc); }

"float"         { return Parser::make_FLOAT_KW(*loc); }
"int"           { return Parser::make_INT_KW(*loc); }
"bool"          { return Parser::make_BOOL_KW(*loc); }
"string"        { return Parser::make_STRING_KW(*loc); }
"Error"         { return Parser::make_ERROR_KW(*loc); }

"->"            { return Parser::make_ARROW(*loc); }
"["             { return Parser::make_LBRACKET(*loc); }
"]"             { return Parser::make_RBRACKET(*loc); }
"{"             { return Parser::make_LBRACE(*loc); }
"}"             { return Parser::make_RBRACE(*loc); }
"("             { return Parser::make_LPAREN(*loc); }
")"             { return Parser::make_RPAREN(*loc); }
"="             { return Parser::make_ASSIGN(*loc); }
","             { return Parser::make_COMMA(*loc); }
";"             { return Parser::make_SEMICOLON(*loc); }
"::"            { return Parser::make_COLONCOLON(*loc); }
":"             { return Parser::make_COLON(*loc); }
"."             { return Parser::make_DOT(*loc); }
"+"             { return Parser::make_PLUS(*loc); }
"-"             { return Parser::make_MINUS(*loc); }
"*"             { return Parser::make_MUL(*loc); }
"/"             { return Parser::make_DIV(*loc); }
"=="            { return Parser::make_EQ(*loc); }
"!="            { return Parser::make_NE(*loc); }
"<"             { return Parser::make_LL(*loc); }
">"             { return Parser::make_GG(*loc); }
"<="            { return Parser::make_LE(*loc); }
">="            { return Parser::make_GE(*loc); }
"&&"            { return Parser::make_AND(*loc); }
"||"            { return Parser::make_OR(*loc); }
"!"             { return Parser::make_NOT(*loc); }

([0-9]+(\.[0-9]*)?|\.[0-9]+)[eE][+-]?[0-9]+  { return Parser::make_DOUBLE(yytext, *loc); }
[0-9]+\.[0-9]*|\.[0-9]+                     { return Parser::make_DOUBLE(yytext, *loc); }
[0-9]+                                      { return Parser::make_INTEGER(yytext, *loc); }
\"([^"\\]|\\.)*\" {
    return Parser::make_STRING(
        unescape_string(
            std::string(
                yytext + 1,
                yyleng - 2
            )
        ),
        *loc
    );
}
[a-zA-Z_][a-zA-Z0-9_]* { return Parser::make_IDENTIFIER(yytext, *loc); }

[ \t\r]+        { /* skip whitespace */ }
\n              { yycolumn = 1; }
"//"[^\n]*      { /* skip comments */ }

.               { std::cerr << "Unknown character at line " << yylineno 
                            << ", col " << yycolumn << ": " << yytext << std::endl; }

%%

namespace falcon::atc {
  static Parser::location_type current_location;
  
  Parser::symbol_type yylex() {
    return ::yylex(&current_location);
  }
}

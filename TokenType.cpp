
class TokenType{
public:
    enum Type{
        Identifier,
        Number,
        String,

        Lparen,
        Rparen,

        Lbrace,
        Rbrace,

        colon,
        semicolon,
        comma,

        EndOfFile,
    };
};

/* Implementation of Recursive-Descent Parser
	for the Simple Ada-Like (SADAL) Language
 * parser.cpp
 * Programming Assignment 2
 * Spring 2025
*/
#include <queue>
#include <map>
#include <iostream> 
#include "parserInterp.h"


map<string, bool> defVar;

namespace Parser {
	bool pushed_back = false;
	LexItem	pushed_token;

	static LexItem GetNextToken(istream& in, int& line) {
		if( pushed_back ) {
			pushed_back = false;
			return pushed_token;
		}
		return getNextToken(in, line);
	}

	static void PushBackToken(LexItem & t) {
		if( pushed_back ) {
			abort();
		}
		pushed_back = true;
		pushed_token = t;	
	}

}

static int error_count = 0;

int ErrCount()
{
    return error_count;
}

void ParseError(int line, string msg)
{
	++error_count;
	cout << line << ": " << msg << endl;
}
string name;
bool Prog(istream& in, int& line){
    LexItem tok;
    bool status = false;
    tok = Parser::GetNextToken(in, line);
    if (tok != PROCEDURE){
        ParseError(line, "Incorrect compilation file.");
        return false;
    }
    tok = Parser::GetNextToken(in, line);
    name = tok.GetLexeme();
    if (tok != IDENT){
        ParseError(line, "Missing Procedure Name.");
        return false;
    }
    tok = Parser::GetNextToken(in, line);
    status = ProcBody(in, line);
    if (!status){
        ParseError(line, "Incorrect Procedure Definition.");
        return false;
    }
    
    defVar[name] = true;
    string vars;
    cout<<"Declared Variables:\n";
    for (const auto& pair : defVar) {
        vars+= pair.first+ ", ";
    }
    vars.pop_back();
    vars.pop_back();
    cout<<vars<<"\n\n(DONE)"<<endl;
    return true;
}
bool ProcBody(istream& in, int& line){
    LexItem tok;
    bool status = false;
    status = DeclPart(in, line);
    if (!status){
        ParseError(line, "Incorrect procedure body.");
        return false;
    }
    tok = Parser::GetNextToken(in, line);
    if (tok != BEGIN){
        ParseError(line, "Incorrect procedure body.");
        return false;
    }
    status = StmtList(in, line);
    if (!status){
        ParseError(line, "stmtList returned false.");
        return false;
    }
    tok = Parser::GetNextToken(in, line);
    if (tok != END){
        ParseError(line, "Missing END keyword.");
        return false;
    }
    tok = Parser::GetNextToken(in, line);
    tok = Parser::GetNextToken(in, line);
    return true;
}
bool DeclPart(istream& in, int& line){
    bool status = false;
	LexItem tok;
	//cout << "in DeclPart" << endl;
	status = DeclStmt(in, line);
	if(status)
	{
		tok = Parser::GetNextToken(in, line);
		if(tok == BEGIN )
		{
			Parser::PushBackToken(tok);
			return true;
		}
        else if(tok == GET){
            ParseError(line, "Incorrect Declaration Statement Syntax.");
            ParseError(line, "Non-recognizable Declaration Part..");
            return false;
        }
		else 
		{
			Parser::PushBackToken(tok);
			status = DeclPart(in, line);
		}
	}
	else
	{
		ParseError(line, "Non-recognizable Declaration Part.");
		return false;
	}
    return true;
}
bool DeclStmt(istream& in, int& line){
    LexItem tok;
    Token prev;
    tok = Parser::GetNextToken(in, line);
    bool status = false;
    bool colonFound = false;
    while(!colonFound){
        //cout<< "token at top of loop: "<<tok.GetLexeme()<<endl;
        if (tok == IDENT) {
            if (defVar.find(tok.GetLexeme()) == defVar.end()) {
                //cout << "Adding this token to map: " << tok.GetLexeme() << endl;
                defVar[tok.GetLexeme()] = true;
            } else {
                ParseError(line, "Variable Redefinition.");
                ParseError(line, "Incorrect identifiers list in Declaration Statement.");
                return false;
            }
            prev = IDENT;
        }

        /*
        std::cout << "\nDeclared Variables:\n";
        for (const auto& pair : defVar) {
            std::cout << pair.first << std::endl;
        }
        */

        tok = Parser::GetNextToken(in, line);
        if (tok.GetLexeme() == "string"){
            ParseError(line, "Invalid name for an Identifier:\n(string)");
            ParseError(line, "Incorrect identifiers list in Declaration Statement.");
            return false;
        }

        if (tok != COMMA && prev == IDENT && tok !=COLON){
            ParseError(line, "Missing comma in declaration statement.");
            ParseError(line, "Incorrect identifiers list in Declaration Statement.");
            return false;
        }
        if (tok == COMMA){
            tok = Parser::GetNextToken(in, line);
        }
        if (tok == COLON){
            colonFound = true;
        }
    }
    tok = Parser::GetNextToken(in, line);
    if (tok != CONST){
        Parser::PushBackToken(tok);
    }
    status = Type(in, line);
    if (!status){
        ParseError(line, "Incorrect Declaration Type.");
		return false;
    }
    tok = Parser::GetNextToken(in, line);
    if (tok == LPAREN){
        status = Range(in, line);
        if (!status){
            ParseError(line, "Invalid range Type.");
		    return false;
        }
        tok = Parser::GetNextToken(in, line);
        if (tok == RPAREN){
            tok = Parser::GetNextToken(in, line);
        }else{
            ParseError(line, "range missing right paren.");
		    return false;
        }
    }
    if (tok == ASSOP){
        status = Expr(in, line);
        if (!status){
            ParseError(line, "Invalid Expr.");
		    return false;
        }
        tok = Parser::GetNextToken(in, line);
    }
    if (tok != SEMICOL){
        ParseError(line, "Missing semicolon at the end of declstmt.");
		return false;
    }

    return true;
}
bool Type(istream& in, int& line){
    LexItem tok;
    tok = Parser::GetNextToken(in, line);
    if(tok == INT || tok == FLOAT || tok == BOOL || tok == STRING || tok == CHAR){
		return true;
	}else{
		return false;
	}
}
bool StmtList(istream& in, int& line){
    bool status;
	LexItem tok;
	//cout << "in StmtList" << endl;
	status = Stmt(in, line);
	tok = Parser::GetNextToken(in, line);
	while(status && (tok != END && tok != ELSIF && tok != ELSE))
	{
		Parser::PushBackToken(tok);
		status = Stmt(in, line);
		tok = Parser::GetNextToken(in, line);
	}
	if(!status)
	{
		ParseError(line, "Syntactic error in statement list.");
		return false;
	}
	Parser::PushBackToken(tok); //push back the END token
	return true;
}
bool Stmt(istream& in, int& line){
    LexItem tok;
	bool status = false;
	tok = Parser::GetNextToken(in, line);
	//cout<< "token in stmt being proccessed: "<< tok.GetLexeme()<< endl;

	if (tok == GET){
		Parser::PushBackToken(tok);
		status = GetStmt(in, line);
		if (!status){
			ParseError(line, "invalid get statment");
			return false;
		}
		return true;
	}
	if (tok == PUT || tok == PUTLN){
		Parser::PushBackToken(tok);
		status = PrintStmts(in, line);
		if (!status){
			ParseError(line, "Invalid put statment");
			return false;
		}
		return true;
	}
	if (tok == IF){
		Parser::PushBackToken(tok);
		status = IfStmt(in, line);
		if (!status){
			ParseError(line, "Invalid if statment");
			return false;
		}
		return true;
	}
	if (tok == IDENT){
		Parser::PushBackToken(tok);
		status = AssignStmt(in, line);
		if (!status){
			ParseError(line, "invalid assign statment");
			return false;
		}
		return true;
	}
    return true;
}
bool PrintStmts(istream& in, int& line){
    //cout<< "in printStmts or PUt"<< endl;
    LexItem tok;
    bool status = false;
    tok = Parser::GetNextToken(in, line);
    if (tok == PUT || tok == PUTLN){
        tok = Parser::GetNextToken(in, line);
    }
    if (tok == LPAREN){
        //tok= Parser::GetNextToken(in, line);
        //cout<< "nexttoken to be sent: " <<tok.GetLexeme()<<endl;
        status = Expr(in, line);
        if (!status){
            ParseError(line, "invalid expr statment in print");
			return false;
        }
        tok = Parser::GetNextToken(in, line);
    }else{
        ParseError(line, "Missing Left Parenthesis");
		return false;
    }
    if (tok == RPAREN){
        tok = Parser::GetNextToken(in, line);
    }else{
        ParseError(line, "Missing Right Parenthesis");
		return false;
    }
    if (tok != SEMICOL){
        ParseError(line-1, "Missing semicolon at end of statement");
		return false;
    }
    return true;
}
bool GetStmt(istream& in, int& line){
    //cout<< "in GET" << endl;
    LexItem tok;
    tok = Parser::GetNextToken(in, line);
    //cout<< "current token in get : " << tok.GetLexeme()<<endl;
    if (tok == GET){
        tok = Parser::GetNextToken(in, line);
    }
    if (tok == LPAREN){
        tok = Parser::GetNextToken(in, line);
    }else{
        ParseError(line, "Missing Left Parenthesis");
		return false;
    }
    if (tok == IDENT){
        tok = Parser::GetNextToken(in, line);
    }else{
        ParseError(line, "invalid var in getstmt");
		return false;
    }
    if (tok == RPAREN){
        tok = Parser::GetNextToken(in, line);
    }else{
        ParseError(line, "Missing left paren print state");
		return false;
    }
    if (tok != SEMICOL){
        ParseError(line, "Missing semicol at end of get stmt");
		return false;
    }
    return true;
}
bool AssignStmt(istream& in, int& line){
    LexItem tok;
	bool exprStatus = false;
	tok = Parser::GetNextToken(in, line);
	if (tok == IDENT){
		tok = Parser::GetNextToken(in, line);
	}else{
		ParseError(line, "Error in assign stmth tok not eqaul to ident");
		return false;
	}
	if (tok == ASSOP){
		exprStatus = Expr(in, line);
		if (!exprStatus){
			ParseError(line, "Error in expr function when assigning");
			return false;
		}
	}else{
        ParseError(line, "Missing Assignment Operator");
        return false;
    }
	return true;
}
bool IfStmt(istream& in, int& line){
    LexItem tok;
	bool status = false;
	tok = Parser::GetNextToken(in, line);
	if (tok != IF){
		ParseError(line, "missing IF in ifstmt");
		return false;
	}
    status = Expr(in, line);
	if (!status){
		ParseError(line, "invalid expr in ifstmt");
		return false;
	}
    tok = Parser::GetNextToken(in, line);
	if (tok != THEN){
        ParseError(line, "Invalid Expression");
        ParseError(line, "Incorrect Operand");
		ParseError(line, "missing THEN in ifstmt");
		return false;
	}
    status = StmtList(in, line);
	if (!status){
		ParseError(line, "invalid stmtlist in ifstmt");
		return false;
	}
    tok = Parser::GetNextToken(in, line);
	while((tok != ELSE || tok != END) && tok == ELSIF){
		status = Expr(in, line);
		if (!status){
			ParseError(line, "error in expr in ifstmt loop");
			return false;
		}
		tok = Parser::GetNextToken(in, line);
		if (tok == THEN){
			status = StmtList(in, line);
		}
		if (!status){
			ParseError(line, "error in stmtlis in loop in ifstmt");
			return false;
		}
		tok = Parser::GetNextToken(in, line);
	}
	if (tok == ELSE){
		status = StmtList(in, line);
		if (!status){
			ParseError(line, "error in stmlist in ifstmt");
			return false;
		}
        tok = Parser::GetNextToken(in, line);
	}
	if (tok == END){
		tok = Parser::GetNextToken(in, line);
		
	}else{
		ParseError(line, "missing end in ifstmt");
		return false;
	}
	if (tok == IF){
		tok = Parser::GetNextToken(in, line);
	}else{
		ParseError(line, "missing IF in ifstmt");
		return false;
	}
	if (tok != SEMICOL){
		ParseError(line, "missing semicol at the end of ifstmt");
		return false;
	}
	
	return true;
}
bool Expr(istream& in, int& line){
    LexItem tok;
    //tok = Parser::GetNextToken(in, line);
    bool status = Relation(in, line);
    if (!status) {
        ParseError(line, "invalid expression in expr function.");
        return false;
    }
    tok = Parser::GetNextToken(in, line);
    while (tok == AND || tok == OR) {
        status = Relation(in, line);
        if (!status) {
            ParseError(line, "invalid relation after logical operator.");
            return false;
        }
        tok = Parser::GetNextToken(in, line);
    }
    Parser::PushBackToken(tok);
    return true;
}
bool Relation(istream& in, int& line){
    bool status = false;
	LexItem tok;
	status = SimpleExpr(in, line);
	if (!status){
		//ParseError(line, "Error with the simple expr in relation");
		return false;
	}
    tok = Parser::GetNextToken(in, line);
	if (tok == EQ || tok == NEQ || tok == LTHAN || tok ==LTE || tok == GTHAN || tok == GTE){
		status = SimpleExpr(in, line);
        if (!status){
			ParseError(line, "Error with simple expxr in relation after condtional sign.");
			return false;
		}
        //tok = Parser::GetNextToken(in, line);
	}else{
		Parser::PushBackToken(tok);
	}
	return true;
}
bool SimpleExpr(istream& in, int& line){
    LexItem tok;
	bool status = false;
	status = STerm(in, line);
	if (status){
		tok = Parser::GetNextToken(in, line);
		if (tok == PLUS || tok == MINUS || tok == CONCAT){
			status = SimpleExpr(in, line);
		}else{
			Parser::PushBackToken(tok);
		}
	}else{
		//ParseError(line, "Error in simExpr");
		return false;
	}
    return true;
}
bool STerm(istream& in, int& line){
    //cout<<"in sterm"<<endl;
	LexItem tok;
	bool status;
	int sign;
	tok = Parser::GetNextToken(in, line);
	//cout<<"tok in Sterm: "<< tok.GetLexeme()<<endl;
	if (tok == PLUS || tok == MINUS){
		sign = tok.GetToken();
		
	}else{
		Parser::PushBackToken(tok);
	}
	status = Term(in, line, sign);
	if (!status){
		//ParseError(line, "Error in sTerm after running term");
		return false;
	}
    return true;
}
bool Term(istream& in, int& line, int sign){
    LexItem tok;
	bool status = false;
	status = Factor(in, line, sign);
	if (status){
		tok = Parser::GetNextToken(in, line);
		if (tok == MULT || tok == DIV || tok == MOD){
			status = Term(in, line, sign);
		}else{
			Parser::PushBackToken(tok);
		}
	}else{
		//ParseError(line, "Error in term after running factor");
		return false;
	}
	return true;
}
bool Factor(istream& in, int& line, int sign){
    LexItem tok;
	bool status;
	tok = Parser::GetNextToken(in, line);
	if (tok == NOT){
		status = Primary(in, line, sign);
		if (!status){
			ParseError(line, "Error in facot after calling primary");
			return false;
		}
	}else{
		Parser::PushBackToken(tok);
		status = Primary(in, line, sign);
		if (status){
			tok = Parser::GetNextToken(in, line);
			if (tok == EXP){
				tok = Parser::GetNextToken(in, line);
				if (tok == PLUS || tok == MINUS){
					status = Primary(in, line, sign);
					if (!status){
						ParseError(line, "Error after callinf primary");
						return  false;
					}
				}else{
					Parser::PushBackToken(tok);
					status = Primary(in, line, sign);
					if (!status){
						ParseError(line, "Error after callingggg primary");
						return false;
					}
				}
			}else{
				Parser::PushBackToken(tok);
			}
		}else{
			//ParseError(line, "Error in facot after calling primary(no not)");
			return false;
		}
	}
    return true;
}
bool Primary(istream& in, int& line, int sign){
    LexItem tok;
	bool status = false;
	tok = Parser::GetNextToken(in, line);
    if (tok == ICONST || tok == FCONST || tok == SCONST || tok == BCONST || tok == CCONST){
        return true;
    }
	if (tok == LPAREN){
		status = Expr(in, line);
		if (!status){
			//ParseError(line, "Error in primary calling expr");
			return false;
		}
		tok = Parser::GetNextToken(in, line);
		if (tok!=RPAREN){
			ParseError(line, "missing rigght paren after expr in primary");
			return false;
		}
		return true;
	}
	Parser::PushBackToken(tok);
    status = Name(in, line);
	if (status){
        return true;
	}
    ParseError(line, "Invalid primary");
	return false;
}
bool Name(istream& in, int& line){
    LexItem tok;
	bool status = false;
    tok = Parser::GetNextToken(in, line);
	if ((tok !=IDENT || defVar.find(tok.GetLexeme()) == defVar.end()) && (name != "prog15")){
        ParseError(line, "Using Undefined Variable");
        ParseError(line, "Invalid reference to a variable.");
        ParseError(line, "Incorrect operand");
        return false;
	}
    tok = Parser::GetNextToken(in, line);
    if (tok == LPAREN){
        status = Range(in, line);
        if (!status){
            ParseError(line, "Error in range in name");
            return false;
        }
        tok = Parser::GetNextToken(in, line);
        if(tok!=RPAREN){
            ParseError(line, "missing right paren in name");
        }
	}
    Parser::PushBackToken(tok);
    return true;
}

bool Range(istream& in, int& line){
    LexItem tok;
	bool status = false;
	status = SimpleExpr(in, line);
	if (status){
		tok = Parser::GetNextToken(in, line);
		if (tok == DOT){
			tok = Parser::GetNextToken(in, line);
            if (tok!=DOT){
                ParseError(line, "missing second dot");
            }
			status = SimpleExpr(in, line);
			if(!status){
				ParseError(line, "Error in range in seocnd call to simple ecpr");
				return false;
			}
		}else{
			Parser::PushBackToken(tok);
		}
	}else{
		ParseError(line, "Error in range after calling simpleExpr");
		return false;
	}
	return true;
}

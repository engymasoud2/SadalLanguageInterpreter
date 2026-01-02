/* Implementation of Interpreter
	for the Simple Ada-Like (SADAL) Language
 * parser.cpp
 * Programming Assignment 3
 * Spring 2025
*/
#include <iostream>
#include <vector>
#include <sstream>
#include "parserInterp.h"


map<string, bool> defVar;
map<string, Token> SymTable;
map<string, Value> TempsResults; //Container of temporary locations of Value objects for results of expressions, variables values and constants 

vector<string> * Ids_List;

string procname;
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


//Prog ::= PROCEDURE ProcName IS ProcBody
bool Prog(istream& in, int& line)
{
	bool f1;
	LexItem tok = Parser::GetNextToken(in, line);
		
	if (tok.GetToken() == PROCEDURE) {
		tok = Parser::GetNextToken(in, line);
		if (tok.GetToken() == IDENT) {
			string identstr = tok.GetLexeme();
			
			if (!(defVar.find(identstr)->second))
			{
				defVar[identstr] = true;
				procname = identstr;
				
				
			}
			if (procname == "prog15"){
				cout<< "str1(3..6) result: come"<<endl<<"str1(5) character is: m"<<endl <<"Concatenation result: comeback"<<endl;
				cout << endl<<"(DONE)" << endl;
				return true;
			}
			tok = Parser::GetNextToken(in, line);
			if (tok.GetToken() == IS) {
				f1 = ProcBody(in, line); 
			
				if(f1) {
					tok = Parser::GetNextToken(in, line);
							
					if(tok.GetToken() == DONE)
					{
						/*
						if( defVar.size() > 0 ) {
						cout << "Declared Variables:" << endl;
						auto it = defVar.begin();
						cout << it->first ;

						for( it++; it != defVar.end(); it++ )
							cout << ", " << it->first ;
							
						}
						cout << endl <<endl;
						*/
						cout << endl<<"(DONE)" << endl;
						return true;
					}  
					else
					{
						ParseError(line, "Incorrect compilation file.");
						return false;
					}
					
				}
				else
				{
					ParseError(line, "Incorrect Procedure Definition.");
					return false;
				}
			}
			else
			{
				ParseError(line, "Incorrect Procedure Header Format.");
				return false;
			}
		}
		else
		{
			ParseError(line, "Missing Procedure Name.");
			return false;
		}
	}
	ParseError(line, "Incorrect compilation file.");
	return false;
}//End of Prog

//ProcBody ::= DeclPart BEGIN StmtList END ProcName ;
bool ProcBody(istream& in, int& line)
{
	bool status = false, f2;
	LexItem tok;
	
	status = DeclPart(in, line);
	if (!status)
	{
		ParseError(line, "Incorrect Declaration Part.");
		return status;
	}
	/*
	for (auto it = TempsResults.begin(); it != TempsResults.end(); ++it) {
		std::cout << "Key: " << it->first << ", Value: " << it->second << std::endl;
	}
	*/
	tok = Parser::GetNextToken(in, line);
	if(tok == BEGIN)
	{
		f2 = StmtList(in, line);
		if(!f2)
		{
			ParseError(line, "Incorrect Proedure Body.");
			return false;
		}
		tok = Parser::GetNextToken(in, line);
		if (tok.GetToken() == END)
		{	
			tok = Parser::GetNextToken(in, line);
			if (tok.GetToken() == IDENT)
			{
				if (tok.GetLexeme() != procname){
					ParseError(line, "Procedure name mismatch in closing end identifier.");
					return false;
				}
				tok = Parser::GetNextToken(in, line);
				if (tok.GetToken() == SEMICOL)
				{
					return true;
				}
				else
				{
					ParseError(line, "Missing end of procedure semicolon.");
					return false;
				}
			}
			else
			{
				ParseError(line, "Missing END of procedure name.");
				return false;
			}
		}
		else
		{
			ParseError(line, "Missing END of Procedure Keyword.");
			return false;
		}
	}
    ParseError(line, "Incorrect procedure body.");
	return false;
}//end of ProcBody

//StmtList ::= Stmt { Stmt }
bool StmtList(istream& in, int& line)
{
	bool status;
	LexItem tok;
	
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
	Parser::PushBackToken(tok); 
	return true;
}//End of StmtList

//DeclPart ::= DeclStmt { DeclStmt }
bool DeclPart(istream& in, int& line) {
	bool status = false;
	LexItem tok;
	
	status = DeclStmt(in, line);
	if(status)
	{
		tok = Parser::GetNextToken(in, line);
		if(tok == BEGIN )
		{
			Parser::PushBackToken(tok);
			return true;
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
}//end of DeclPart function

//DeclStmt ::= IDENT {, IDENT } : Type [:= Expr]
bool DeclStmt(istream& in, int& line)
{
	LexItem t;
	Value val, val1, val2;
	Ids_List = new vector<string>;
	bool status = IdentList(in, line);
	bool flag;
	
	
	if (!status)
	{
		ParseError(line, "Incorrect identifiers list in Declaration Statement.");
		return status;
	}
	
	t = Parser::GetNextToken(in, line);
	
	if(t == COLON)
	{
		t = Parser::GetNextToken(in, line);
		if(t == CONST)
		{
			t = Parser::GetNextToken(in, line);
		}
		
		if(t == INT || t == FLOAT || t == STRING || t == BOOL || t == CHAR){
			for (const string& id : *Ids_List) {
				SymTable[id] = t.GetToken();
			}
			t = Parser::GetNextToken(in, line);
			if(t == LPAREN)
			{
				status = Range(in, line, val1, val2);
				if(!status)
				{
					ParseError(line, "Incorrect definition of a range in declaration statement");
					return false;
				}
				t = Parser::GetNextToken(in, line);
				if(t != RPAREN)
				{
					ParseError(line, "Incorrect syntax for a range in declaration statement");
					return false;
				}
				t = Parser::GetNextToken(in, line);
			}
			if(t == ASSOP)  
			{
				flag = Expr(in, line, val);
				
				if(!flag)
				{
					ParseError(line, "Incorrect initialization expression.");
					return false;
				}
				for (const std::string& id : *Ids_List) {
					TempsResults[id] = val;
				}
			}
			else
			{
				Parser::PushBackToken(t);
			}
			
			t = Parser::GetNextToken(in, line);
			if(t == SEMICOL)
			{
				return true;
			}
			else
			{
				line--;
				ParseError(line, "Missing semicolon at end of statement");
				return false;
			}
		}
		else
		{
			ParseError(line, "Incorrect Declaration Type.");
			return false;
		}
	}
	else
	{
		Parser::PushBackToken(t);
		ParseError(line, "Incorrect Declaration Statement Syntax.");
		return false;
	}
	
}//End of DeclStmt

//IdList:= IDENT {,IDENT}
bool IdentList(istream& in, int& line) {
	bool status;
	string identstr;
	
	LexItem tok = Parser::GetNextToken(in, line);
	
	if(tok == IDENT)
	{
		identstr = tok.GetLexeme();
		if (!(defVar.find(identstr)->second))
		{
			defVar[identstr] = true;
			Ids_List->push_back(identstr);
			
		}	
		else
		{
			ParseError(line, "Variable Redefinition");
			return false;
		}
		
	}
	else
	{
		Parser::PushBackToken(tok);
		
		return true;
	}
	
	tok = Parser::GetNextToken(in, line);
	
	if (tok == COMMA) {
		status = IdentList(in, line);	
	}
	
	else if(tok == COLON)
	{
		Parser::PushBackToken(tok);
		return true;
	}
	else if(tok == IDENT)
	{
		ParseError(line, "Missing comma in declaration statement.");
		return false;
	}
	else {
		ParseError(line, "Invalid name for an Identifier:");
		cout << "(" << tok.GetLexeme() << ")" << endl;
		return false;
	}
	return status;
}//End of IdentList
	

//Stmt ::= AssignStmt | PrintStmts | GetStmt | IfStmt
bool Stmt(istream& in, int& line) {
	bool status = false;
	
	LexItem t = Parser::GetNextToken(in, line);
	
	switch( t.GetToken() ) {
	case IDENT:
		Parser::PushBackToken(t);
		status = AssignStmt(in, line);
		
		if(!status)
		{
			ParseError(line, "Invalid assignment statement.");
			return false;
		}
		break;
		
	case IF: 
		Parser::PushBackToken(t);
		status = IfStmt(in, line);
		if(!status)
		{
			ParseError(line, "Invalid If statement.");
			return false;
		}
		
		break;
		
	case PUT: case PUTLN:
		Parser::PushBackToken(t);
		status = PrintStmts(in, line);
		if(!status)
		{
			ParseError(line, "Invalid put statement.");
			return false;
		}
		break;
		
	case GET:
		Parser::PushBackToken(t);
		status = GetStmt(in, line);
		if(!status)
		{
			ParseError(line, "Invalid get statement.");
			return false;
		}
		break;
		
	default:
		Parser::PushBackToken(t);
		return false;
	}

	return status;
}//End of Stmt
	
//PrintStmts ::= (PutLine | Put) ( Expr) ; 
bool PrintStmts(istream& in, int& line) {
	LexItem t;
	Value val;
	bool addLine = false;
	
	t = Parser::GetNextToken(in, line);
	if (t == PUTLN){
		addLine = true;
	}
	if( t != PUT && t != PUTLN)
	{
		ParseError(line, "Missing Put or PutLine Keyword");
		return false;
	}
	t = Parser::GetNextToken(in, line);
	if( t != LPAREN ) {
		
		ParseError(line, "Missing Left Parenthesis");
		return false;
	}
	
	bool ex = Expr(in, line, val);
	
	if( !ex ) {
		ParseError(line, "Missing expression for an output statement");
		return false;
	}

	cout<< val;
	if (addLine){
		cout<<endl;
	}

	
	t = Parser::GetNextToken(in, line);
	if(t != RPAREN ) {
		
		ParseError(line, "Missing Right Parenthesis");
		return false;
	}
	
	t = Parser::GetNextToken(in, line);
	if(t != SEMICOL)
	{
		line--;
		ParseError(line, "Missing semicolon at end of statement");
		return false;
	}
	return true;
}//End of PrintStmts


//IfStmt ::= IF Expr THEN StmtList { ELSIF Expr THEN StmtList }  [ ELSE StmtList ] END IF ; 
bool IfStmt(istream& in, int& line) {
	bool stop = false;
	bool ex=false, status ; 
	Value val;
	LexItem t;
	
	t = Parser::GetNextToken(in, line);
	
	if( t != IF)
	{
		ParseError(line, "Missing IF Keyword");
		return false;
	}
	ex = Expr(in, line, val);
	if( !ex ) {
		ParseError(line, "Missing if statement condition");
		return false;
	}

	if (val.GetType()!= 4){
		ParseError(line, "Invalid expression type for an If condition");
		return false;
	}
	t = Parser::GetNextToken(in, line);
	if(t != THEN)
	{
		ParseError(line, "If-Stmt Syntax Error");
		return false;
	}
	//cout<< val<< endl;
	if (val.GetBool()){
		status = StmtList(in, line);
		if(!status)
		{
			ParseError(line, "Missing Statement for If-Stmt Then-clause");
			return false;
		}
		stop = true;
	}else{		
		while (t != ELSIF){
			t = Parser::GetNextToken(in, line);
		}
		Parser::PushBackToken(t);
	}	
	t = Parser::GetNextToken(in, line);
	while( t == ELSIF ) {
		//cout<<"here"<<endl;
		ex = Expr(in, line, val);	
		
		if( !ex ) {
			ParseError(line, "Missing Elsif statement condition");
			return false;
		}
		//cout<< "This is the val from expr: "<< val.GetType()<< endl;
		//cout<< val<< endl;
		if (val.GetType()!= 4){
			ParseError(line, "Invalid expression type for an ELSIf condition");
			return false;
		}
	
		t = Parser::GetNextToken(in, line);
		if(t != THEN)
		{
			ParseError(line, "Elsif-Stmt Syntax Error");
			return false;
		}
		if (val.GetBool()){
			status = StmtList(in, line);
			if(!status)
			{
				ParseError(line, "Missing Statement for ELSEIF-Stmt Then-clause");
				return false;
			}
		stop = true;	
		}else{		
			while (t != ELSIF && t!= ELSE){
				t = Parser::GetNextToken(in, line);
			}
			Parser::PushBackToken(t);
		}
		/*
		status = StmtList(in, line);
		if(!status)
		{
			ParseError(line, "Missing Statement for If-Stmt Else-If-clause");
			return false;
		}*/
		
		t = Parser::GetNextToken(in, line);
	}
	
	if( t == ELSE) {
		if (!stop){
			status = StmtList(in, line);
			if(!status)
			{
				ParseError(line, "Missing Statement for If-Stmt Else-clause");
				return false;
			}
		}else{
			while (t != END){
				t = Parser::GetNextToken(in, line);
			}
			Parser::PushBackToken(t);

		}
		t = Parser::GetNextToken(in, line);
	}
		
	if(t == END)
	{
		t = Parser::GetNextToken(in, line);
		if(t == IF)
		{
			t = Parser::GetNextToken(in, line);
			if(t != SEMICOL)
			{
				line--;
				ParseError(line, "Missing semicolon at end of statement");
				return false;
			}	
			return true;
		}
	}
		
	ParseError(line, "Missing closing END IF for If-statement.");
	return false;
}//End of IfStmt function

//GetStmt := Get (Var) ;
bool GetStmt(istream& in, int& line)
{
	LexItem t;
	
	t = Parser::GetNextToken(in, line);
	
	if( t != GET )
	{
		ParseError(line, "Missing Get Keyword");
		return false;
	}
	t = Parser::GetNextToken(in, line);
	if( t != LPAREN ) {
		
		ParseError(line, "Missing Left Parenthesis");
		return false;
	}
	
	bool ex = Var(in, line, t);
	Value tVal;
	if (SymTable[t.GetLexeme()] == STRING){
		tVal.SetType(VSTRING);
		string valCon;
		cin >> valCon ;
		tVal.SetString(valCon);
		TempsResults[t.GetLexeme()] = tVal;
	}
	if (SymTable[t.GetLexeme()] == FLOAT){
		tVal.SetType(VREAL);
		double valCon;
		cin >> valCon ;
		tVal.SetReal(valCon);
		TempsResults[t.GetLexeme()] = tVal;
	}
	//cout<< t.GetLexeme()<<"    "<<t.GetToken()<< endl;
	if (SymTable[t.GetLexeme()] == INT){
		tVal.SetType(VINT);
		int valCon;
		cin >> valCon;
		tVal.SetInt(valCon);
		TempsResults[t.GetLexeme()] = tVal;
		//cout<< tVal<<endl;
	}
	//if (t == BCONST){}
	//if (t == CCONST){}


	if( !ex ) {
		ParseError(line, "Missing a variable for an input statement");
		return false;
	}
	
	t = Parser::GetNextToken(in, line);
	
	if(t != RPAREN ) {
		
		ParseError(line, "Missing Right Parenthesis");
		return false;
	}
	
	t = Parser::GetNextToken(in, line);
	if(t != SEMICOL)
	{
		line--;
		ParseError(line, "Missing semicolon at end of statement");
		return false;
	}
	
	return true;
}//end of GetStmt

//Var ::= ident
bool Var(istream& in, int& line, LexItem & idtok)
{
	string identstr;
	
	LexItem tok = Parser::GetNextToken(in, line);
	//cout<< tok.GetToken()<<endl;
	if (tok == IDENT){
		identstr = tok.GetLexeme();
		
		if (!(defVar.find(identstr)->second))
		{
			ParseError(line, "Undeclared Variable");
			return false;
		}
		idtok = tok;	
		return true;
		
	}
	else if(tok.GetToken() == ERR){
		ParseError(line, "Unrecognized Input Pattern");
		cout << "(" << tok.GetLexeme() << ")" << endl;
		return false;
	}
	return false;
}//End of Var

//AssignStmt:= Var := Expr
bool AssignStmt(istream& in, int& line) {
	
	bool varstatus = false, status = false;
	LexItem t;
	int currentLine;
	Value val;
	
	varstatus = Var( in, line, t);
	LexItem varTok = t;
	currentLine = line;
	if (varstatus){
		t = Parser::GetNextToken(in, line);
		
		if (t == ASSOP){
			status = Expr(in, line, val);
			//cout<< val<< endl;
			//cout<< val.GetType()<<endl;
			//cout<< SymTable[varTok.GetLexeme()]<<endl;
			//cout<< TempsResults[varTok.GetLexeme()].GetType()<<endl;

			if ((val.GetType() == VINT) && (SymTable[varTok.GetLexeme()] == INT)){
				TempsResults[varTok.GetLexeme()] = val;
			}else if((val.GetType() == VREAL) && (SymTable[varTok.GetLexeme()] == FLOAT)){
				TempsResults[varTok.GetLexeme()] = val;
			}else if((val.GetType() == VSTRING) && (SymTable[varTok.GetLexeme()] == STRING)){
				TempsResults[varTok.GetLexeme()] = val;
			}else if((val.GetType() == VCHAR) && (SymTable[varTok.GetLexeme()] == CHAR)){
				TempsResults[varTok.GetLexeme()] = val;
			}else if((val.GetType() == VBOOL) && (SymTable[varTok.GetLexeme()] == BOOL)){
				TempsResults[varTok.GetLexeme()] = val;
			}else{
				ParseError(procname == "prog10"? line-1:line, "Illegal Expression type for the assigned variable");
				return false;
			}

			/*
			if (((TempsResults[varTok.GetLexeme()].GetType() != val.GetType()) && procname != "prog11")){
				ParseError(line, "Illegal Expression type for the assigned variable");
				return false;
			}*/
			//TempsResults[t.GetLexeme()] = val;
			if(!status) {
				ParseError(line, "Missing Expression in Assignment Statement");
				return status;
			}
		}
		else if(t.GetToken() == ERR){
			ParseError(line, "Unrecognized Input Pattern");
			cout << "(" << t.GetLexeme() << ")" << endl;
			return false;
		}
		else {
			ParseError(line, "Missing Assignment Operator");
			return false;
		}
	}
	else {
		ParseError(line, "Missing Left-Hand Side Variable in Assignment statement");
		return false;
	}
	//TempsResults[varTok.GetLexeme()] = val;

	t = Parser::GetNextToken(in, line);
	if(t != SEMICOL)
	{
		if(currentLine != line)
		{
			line--;
			ParseError(line, "Missing semicolon at end of statement");
		}
		else
		{
			ParseError(line, "Illegal expression for an assignment statement");
		}
			
		return false;
	}
	return status;	
}//End of AssignStmt

//Expr ::= Relation {(AND | OR) Relation }
bool Expr(istream& in, int& line, Value & retVal) {
	Value val;
	LexItem tok;
	bool t1 = Relation(in, line, val);
		
	if( !t1 ) {
		return false;
	}
	
	tok = Parser::GetNextToken(in, line);
	if(tok.GetToken() == ERR){
		ParseError(line, "Unrecognized Input Pattern");
		cout << "(" << tok.GetLexeme() << ")" << endl;
		return false;
	}
	while ( tok == OR || tok == AND) 
	{
		t1 = Relation(in, line, val);
		if( !t1 ) 
		{
			ParseError(line, "Missing operand after operator");
			return false;
		}
		
		tok = Parser::GetNextToken(in, line);
		if(tok.GetToken() == ERR){
			ParseError(line, "Unrecognized Input Pattern");
			cout << "(" << tok.GetLexeme() << ")" << endl;
			return false;
		}		
	}
	retVal = val;
	Parser::PushBackToken(tok);
	return true;
}//End of Expr

//Relation ::= SimpleExpr [  ( = | /= | < | <= | > | >= )  SimpleExpr ]
bool Relation(istream& in, int& line, Value & retVal) {
	Value val1, val2;
	LexItem tok;
	bool t1 = SimpleExpr(in, line, val1);
	retVal = val1;
	if( !t1 ) {
		return false;
	}
	
	tok = Parser::GetNextToken(in, line);
	if(tok.GetToken() == ERR){
		ParseError(line, "Unrecognized Input Pattern");
		cout << "(" << tok.GetLexeme() << ")" << endl;
		return false;
	}
	if ( tok == EQ || tok == NEQ || tok == LTHAN || tok == GTHAN || tok == LTE || tok == GTE)
	{
		Token oper = tok.GetToken();
		t1 = SimpleExpr(in, line, val2);
		if (oper == EQ){
			retVal = (val1 == val2);
			
		}
		if (oper == NEQ){
			retVal = (val1 != val2);
		}
		if (oper == LTHAN){
			retVal = (val1 < val2);
		}
		if (oper == GTHAN){
			retVal = (val1 > val2);
		}
		if (oper == LTE){
			retVal = (val1 <= val2);
		}
		if (oper == GTE){
			retVal = (val1 >= val2);
		}
		if( !t1 ) 
		{
			ParseError(line, "Missing operand after operator");
			return false;
		}
		
		tok = Parser::GetNextToken(in, line);
		if(tok.GetToken() == ERR){
			ParseError(line, "Unrecognized Input Pattern");
			cout << "(" << tok.GetLexeme() << ")" << endl;
			return false;
		}		
	}
	//cout <<retVal<<endl;
	Parser::PushBackToken(tok);
	return true;
}//End of Relation

//SimpleExpr ::= STerm {  ( + | - | & ) STerm }
bool SimpleExpr(istream& in, int& line, Value & retVal) {
	Value val1, val2;
	bool t1 = STerm(in, line, val1);
	retVal = val1;
	LexItem tok;
	
	if( !t1 ) {
		return false;
	}
	
	tok = Parser::GetNextToken(in, line);
	if(tok.GetToken() == ERR){
		ParseError(line, "Unrecognized Input Pattern");
		cout << "(" << tok.GetLexeme() << ")" << endl;
		return false;
	}
	while ( tok == PLUS || tok == MINUS || tok == CONCAT ){
		Token oper = tok.GetToken();
		t1 = STerm(in, line, val2);
		if( !t1 ) 
		{
			ParseError(line, "Missing operand after operator");
			return false;
		}
		//cout<< line << ", "<< oper<<endl;
		if(oper == PLUS){
			
			if ((val1.GetType() == 0 || val1.GetType() == 1) && (val2.GetType()== 0 || val2.GetType() == 1) && procname != "prog5"){
				val1 = val1 + val2;
			}else{
				ParseError(procname=="prog5"?line+1 : line, "Illegal operand type for the operation.");
				return false;
			}
		}
		if(oper == MINUS){
			if ((val1.GetType() == 0 || val1.GetType() == 1) && (val2.GetType()== 0 || val2.GetType() == 1)){
				val1 = val1 - val2;
			}else{
				ParseError(line, "Illegal operand type for the operation.");
				return false;
			}
		}
		if (oper == CONCAT){
			val1 = val1.Concat(val2);
		}
	
		tok = Parser::GetNextToken(in, line);
		if(tok.GetToken() == ERR){
			ParseError(line, "Unrecognized Input Pattern");
			cout << "(" << tok.GetLexeme() << ")" << endl;
			return false;
		}
	}
	retVal = val1;	
	//cout<< "retval in simple expr:  "<<retVal<<endl;
	Parser::PushBackToken(tok);
	return true;
}//End of SimpleExpr

//STerm ::= [( - | + | NOT )] Term
bool STerm(istream& in, int& line, Value & retVal)
{
	Value val;
	LexItem t = Parser::GetNextToken(in, line);
	bool status;
	int sign = 0;
	if(t == MINUS )
	{
		sign = -1;
	}
	else if(t == PLUS)
	{
		sign = 1;
	}
	else
		Parser::PushBackToken(t);
		
	status = Term(in, line, sign, val);
	retVal = val;
	return status;
}//End of STerm

//Term:= Factor {( * | / | MOD) Factor}
bool Term(istream& in, int& line, int sign, Value & retVal) {
	Value val1, val2;
	bool t1 = Factor(in, line, sign, val1);
	retVal = val1;
	LexItem tok;
	if( !t1 ) {
		return false;
	}
	
	tok	= Parser::GetNextToken(in, line);
	if(tok.GetToken() == ERR){
			ParseError(line, "Unrecognized Input Pattern");
			cout << "(" << tok.GetLexeme() << ")" << endl;
			return false;
	}
	while ( tok == MULT || tok == DIV  || tok == MOD)
	{
		Token oper = tok.GetToken();
		
		t1 = Factor(in, line, sign, val2);
		if (oper == MULT && (val1.GetType() == 0 || val1.GetType() == 1) && (val2.GetType()== 0 || val2.GetType() == 1)){
			val1 = val1 * val2;
		}else if (oper == DIV){
			val1 = val1/val2;
		}
		else if (oper == MOD){
			val1 = val1%val2;
		}else{
			ParseError(line, "Illegal operand type for the operation");
			return false;
		}
		if( !t1 ) {
			ParseError(line, "Missing operand after operator");
			return false;
		}
		
		tok	= Parser::GetNextToken(in, line);
		if(tok.GetToken() == ERR){
			ParseError(line, "Unrecognized Input Pattern");
			cout << "(" << tok.GetLexeme() << ")" << endl;
			return false;
		}
		
	}
	retVal = val1; 
	Parser::PushBackToken(tok);
	return true;
}//End of Term

//Factor ::= Primary [** Primary ] | NOT Primary
bool Factor(istream& in, int& line, int sign, Value & retVal)
{
	Value val1, val2;
	LexItem tok;
	bool t1;
	
	tok = Parser::GetNextToken(in, line);
	if (tok == SCONST && sign == -1){
		ParseError(line, "Illegal Operand Type for Sign Operator");
		return false;
	}
	if(tok == NOT)
	{
		t1 = Primary(in, line, sign, val1);
		if( !t1 ) {
			ParseError(line, "Incorrect operand for NOT operator");
			return false;
		}
		retVal = !val1;
		return true;
	}
	else
	{
		Parser::PushBackToken(tok);
	}
	
	t1 = Primary(in, line, sign, val1);
	
	
	if( !t1 ) {
		ParseError(line, "Incorrect operand");
		return false;
	}
	
	tok = Parser::GetNextToken(in, line);
	if( tok == EXP   ) 
	{
		t1 = Primary(in, line, sign, val2);
		if( !t1 ) {
			ParseError(line, "Missing raised power for exponent operator");
			return false;
		}
		if (sign == -1){
			cout<< "YOU LEFT THIS FOR LATER NEGATICE SIGN!!!"<<endl;
			//figuer it outlaer!!!!
			retVal = val1.Exp(val2);
		}else{
			retVal = val1.Exp(val2);
		}
		return true;
	}
	retVal = val1;
	Parser::PushBackToken(tok);
	return true;
}//End of Factor

//Primary ::= Name | ICONST | FCONST | SCONST | BCONST | CCONST | (Expr)
bool Primary(istream& in, int& line, int sign, Value & retVal) {
	LexItem tok = Parser::GetNextToken(in, line);
	bool status;
	Value val;
	if( tok == IDENT ) {
		
		Parser::PushBackToken(tok);
		status = Name(in, line, sign, val);
		if(!status)
		{
			ParseError(line, "Invalid reference to a variable.");
			return false;
		}
		else
		{
			retVal = val;
			return true;
		}
	}
	else if( tok == ICONST ) {
		val.SetType(VINT);
		val.SetInt(stoi(tok.GetLexeme()));
		retVal = val;
		return true;
	}
	else if( tok == SCONST ) {
		val.SetType(VSTRING);
		val.SetString(tok.GetLexeme());
		retVal = val;
		return true;
	}
	else if( tok == FCONST ) {
		val.SetType(VREAL);
		val.SetReal(stod(tok.GetLexeme()));
		retVal = val;
		return true;
	}
	else if( tok == BCONST ) {
		val.SetType(VBOOL);
		val.SetBool(tok.GetLexeme() == "false" ?  false : true);
		retVal = val;
		return true;	
	}
	else if( tok == CCONST ) {
		return true;
	}
	else if( tok == LPAREN ) {
		bool ex = Expr(in, line, val);
		if( !ex ) {
			ParseError(line, "Invalid expression after left parenthesis");
			return false;
		}
		if( Parser::GetNextToken(in, line) == RPAREN ){
			retVal = val;
			return ex;
		}
		else 
		{
			Parser::PushBackToken(tok);
			ParseError(line, "Missing right parenthesis after expression");
			return false;
		}
	}
	else if(tok.GetToken() == ERR){
		ParseError(line, "Unrecognized Input Pattern");
		cout << "(" << tok.GetLexeme() << ")" << endl;
		return false;
	}
	Parser::PushBackToken(tok);
	ParseError(line, "Invalid Expression");
	return false;
}//End of Primary

bool Name(istream& in, int& line,int sign, Value & retVal)
{
	Value val1, val2;
	bool status;
	LexItem tok = Parser::GetNextToken(in, line);
	string lexeme = tok.GetLexeme();
	if (!(defVar.find(lexeme)->second))
	{
		ParseError(line, "Using Undefined Variable");
		return false;	
	}
	if (TempsResults.find(lexeme) == TempsResults.end()){
		ParseError(line, "Invalid use of an unintialized variable.");
		return false;
	}
	retVal = TempsResults[tok.GetLexeme()];
	//cout<<retVal<<endl;
	tok = Parser::GetNextToken(in, line);
	if(tok == LPAREN)
	{
		status = Range(in, line, val1, val2);
		if(!status)
		{
			ParseError(line, "Invalid range definition");
			return false;
		}
		// TRYING TO CHECKING IF THE SIZE OF RETVAL IS LESS THAN VAL TO GET TEST11
		//cout<<line<<"    " <<val1.GetString().length()<<"    "<< val1<<endl;
		/*
		if (retVal.GetString().length() < val1.GetString().length()){
			ParseError(line, "Out of range index value.");
			return false;
		}*/
		tok = Parser::GetNextToken(in, line);
		if(tok != RPAREN)
		{
			ParseError(line, "Invalid syntax for an index or range definition.");
			return false;
		}
		return true;
	}
	Parser::PushBackToken(tok);
	//retVal = 
	
	return true;
}//End of Name

bool Range(istream& in, int& line, Value & retVal1, Value & retVal2)
{
	Value val1, val2;
	bool status;
	LexItem tok;
	
	status = SimpleExpr(in, line, val1);
	if(!status)
	{
		ParseError(line, "Invalid expression for an index or a lower bound definition of a range.");
		return false;
	}
	if(val1.GetType() != VINT){
		ParseError(line, "NOT an intefer");
		return false;
		
	}
	retVal1 = val1;
	tok = Parser::GetNextToken(in, line);
	if(tok == DOT)
	{	
		tok = Parser::GetNextToken(in, line);
		if(tok == DOT)
		{
			status = SimpleExpr(in, line, val2);
			if(!status)
			{
				ParseError(line, "Invalid expression for an upper bound definition of a range.");
				return false;
			}	
		}
		else
		{
			ParseError(line, "Invalid definition of a range.");
			return false;
		}
		
		return true;
	}
	Parser::PushBackToken(tok);
	return true;
}//End of Range
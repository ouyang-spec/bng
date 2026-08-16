#include<iostream>
#include<cstring>
#include<vector>
#include<sstream>
#include<unordered_map>
using namespace std;
string frame="x86_32";
string konw_type(string s){
	//cout << s << endl;
	long long l=stoll(s);
	if(l<0){
		if(l>=-2147483648){
			return "int";
		}
		return "long";
	}
	if(l<=2147483647){
		return "int";
	}
	if(l<=4294967295){
		return "uint";
	}
	return "long";
}
bool inuno(char c){
	char unos[]={'+','-','*','/','(',')','[',']','|','&','!','%','=','<','>',',','^','~'};
	for(int i=0;i<sizeof(unos)/sizeof(unos[0]);i++){
		if(unos[i]==c){
			return 1;
		}
	}
	return 0;
}
struct token {
	enum tokenType {
		number=0,
		op=1,
		var=2,
		uno=3,
	}type;
	string s;
	static token gettoken(string &s1) {
		//vector<token> ans;
		string s=s1;
		token t;
		if (s[0] >= '0' && s[0] <= '9') {
			//token t;
			t.type = number;
			t.s = s.substr(0, 1); 
			s.replace(0, 1, "");
			while ((s[0] >= '0' && s[0] <= '9') || s[0] == '.' ||(s[0] >= 'a' && s[0] <= 'z') || (s[0] >= 'A' && s[0] <= 'Z')) {
				t.s += s.substr(0, 1);
				s.replace(0, 1, "");
			}
			
			
		} else if ((s[0] >= 'a' && s[0] <= 'z') || (s[0] >= 'A' && s[0] <= 'Z') || (s[0]=='\"') || (s[0]=='\'')) {
			//token t;
			t.type = var;
			t.s = s.substr(0, 1);
			s.replace(0, 1, "");
			while ((s[0] >= 'a' && s[0] <= 'z') || (s[0] >= 'A' && s[0] <= 'Z') || s[0] == '_' || (s[0] >= '0' && s[0] <= '9') || (s[0]=='\'') || (s[0]=='\"')) {
				t.s += s.substr(0, 1);
				s.replace(0, 1, "");
			}
			
		} else if (inuno(s[0])) {
			//token t;
			t.type = uno;
			t.s = s.substr(0, 1);
			s.replace(0, 1, "");
			while (inuno(s[0])) {
				t.s += s.substr(0, 1);
				s.replace(0, 1, "");
			}
			
		}
		s1=s;
		return t;
	}
};
vector<token> asstoken(string s){
	//cout << "in asstoken" << endl;
	vector<token> ans;
	string finds="\t\n\r\f\v ";
	while(s.size()!=0){
		while(finds.find(s.substr(0,1))!=string::npos){
			s.replace(0,1,"");
		}
		ans.push_back(token::gettoken(s));
		//cout << "s is" << s << endl;
	}
	return ans;
}

class todo_tree {
	private:
		struct opNode;
		struct numberNode;
		struct voidNode;
		struct vari {
		    //int address;      // 栈偏移或数据段地址
    		int lastuse;      // 可选（生命周期分析）
		    string type;      // "int", "char", "double" 等
    		bool is_const=0;    // 是否为常量（立即数）
	};
		struct Node{
			char type[4];//"op""void""num"
			union{
				opNode *op=nullptr;
				numberNode *num;
				voidNode *vo;
			};
			vari var;
		};
		struct opNode {
			string op;
			Node a;
			Node b;
		};
		struct numberNode {
			string s;
		};
		struct voidNode {
			string voidname;
			vector<Node> iList;
		};
		vector<token> t;
		bool find(string s){
			if(t.empty()){
				return false;
			}
			if(t[0].s==s){
				return true;
			}
			return false;
		}
	public:
		Node tree_start;
		void gettree(vector<token> t1){
			t=t1;
			tree_start=first();
		}
		Node first(){
			Node now=second();
			if(find("=")){
				Node next;
				strcpy(next.type,"op");
				next.op=new opNode;
				next.op->op=t[0].s;
				t.erase(t.begin());
				next.op->a=now;
				next.op->b=first();
				now=next;
			}
			return now;
		}
		Node second(){
    		Node now = third();          // 先解析左操作数（更高优先级）
    		while (find("||")) {
	        	t.erase(t.begin());      // 吃掉 "||"
	    	    Node right = third();    // 右操作数用 third（而不是 second）
    	    	Node node;
        		strcpy(node.type, "op");
		        node.op = new opNode;
    		    node.op->op = "||";
        		node.op->a = now;
	        	node.op->b = right;
    	    	now = node;
    		}
    		return now;
		}
		Node third(){
			Node now = do_or();          
    		while (find("&&")) {
	        	t.erase(t.begin());      
	    	    Node right = do_or();    
    	    	Node node;
        		strcpy(node.type, "op");
		        node.op = new opNode;
    		    node.op->op = "&&";
        		node.op->a = now;
	        	node.op->b = right;
    	    	now = node;
    		}
    		return now;
		}
		Node do_or(){
			Node now = do_xor();          
    		while (find("|")) {
	        	t.erase(t.begin());      
	    	    Node right = do_xor();    
    	    	Node node;
        		strcpy(node.type, "op");
		        node.op = new opNode;
    		    node.op->op = "|";
        		node.op->a = now;
	        	node.op->b = right;
    	    	now = node;
    		}
    		return now;
		}
		Node do_xor(){
			Node now = do_and();          
    		while (find("^")) {
	        	t.erase(t.begin());      
	    	    Node right = do_and();    
    	    	Node node;
        		strcpy(node.type, "op");
		        node.op = new opNode;
    		    node.op->op = "^";
        		node.op->a = now;
	        	node.op->b = right;
    	    	now = node;
    		}
    		return now;
		}
		Node do_and(){
			Node now = forth();          
    		while (find("&")) {
	        	t.erase(t.begin());      
	    	    Node right = forth();    
    	    	Node node;
        		strcpy(node.type, "op");
		        node.op = new opNode;
    		    node.op->op = "&";
        		node.op->a = now;
	        	node.op->b = right;
    	    	now = node;
    		}
    		return now;
		}
		Node forth(){
			Node now = fifth();          
    		while (find("==") || find("!=")) {
	    	    Node right = fifth();    
    	    	Node node;
        		strcpy(node.type, "op");
		        node.op = new opNode;
    		    node.op->op = t[0].s;
				t.erase(t.begin());
        		node.op->a = now;
	        	node.op->b = right;
    	    	now = node;
    		}
    		return now;
		}
		Node fifth(){
			Node now = sixth();          
    		while (find(">") ||
				   find("<") || 
				   find(">=")||
				   find("<=")){
	    	    Node right = sixth();    
    	    	Node node;
        		strcpy(node.type, "op");
		        node.op = new opNode;
    		    node.op->op = t[0].s;
				t.erase(t.begin());
        		node.op->a = now;
	        	node.op->b = right;
    	    	now = node;
    		}
    		return now;
		}
		Node sixth(){
			Node now = seventh();          
    		while (find("+") || find("-")) {
				string oppp=t[0].s;
				t.erase(t.begin());
	    	    Node right = seventh();
    	    	Node node;
        		strcpy(node.type, "op");
		        node.op = new opNode;
    		    node.op->op = oppp;
        		node.op->a = now;
	        	node.op->b = right;
    	    	now = node;
    		}
    		return now;
		}
		Node seventh(){
			Node now = eighth();          
    		while (find("*") || find("/") || find("%")) {
				string oppp=t[0].s;
				t.erase(t.begin());
	    	    Node right = eighth();
    	    	Node node;
        		strcpy(node.type, "op");
		        node.op = new opNode;
    		    node.op->op = oppp;
        		node.op->a = now;
	        	node.op->b = right;
    	    	now = node;
    		}
    		return now;
		}
		Node eighth(){
			if(find("+") ||
			   find("-") ||
			   find("++")||
			   find("--")||
			   find("!") ||
			   find("~")){
				Node node;
				strcpy(node.type,"op");
				node.op=new opNode;
				node.op->op=t[0].s;
				t.erase(t.begin());
				node.op->a=eighth();
				strcpy(node.op->b.type,"");
				return node;
			}
			return ninth();
		}
		Node ninth(){
			Node node=tenth();
			if(find("++") || find("--")){
				Node father;
				strcpy(father.type,"op");
				father.op=new opNode;
				father.op->op="~"+t[0].s;
				father.op->a=node;
				strcpy(father.op->b.type,"");
				t.erase(t.begin());
				return father;
			}else if(find("(") || find("[")){
				string save=node.num->s;
				strcpy(node.type,"void");
				node.vo=new voidNode;
				node.vo->voidname=t[0].s+save;
				t.erase(t.begin());
				do{
					Node ret=first();
					node.vo->iList.push_back(ret);
				}while(t[0].s==",");
				t.erase(t.begin());
				//todo_tree tree;
				//tree.gettree(ts);
				//node.vo->iList.push_back(tree.tree_start);
				//vector<token>().swap(ts);
				return node;
			}
			return node;
		}
		Node tenth(){
			if(find("(")){
				//vector<token> ts;
				//int front=1,back=0;
				//tree.gettree(ts);
				t.erase(t.begin());
				Node node=first();
				t.erase(t.begin());
				return node;
			}
			Node n;
			strcpy(n.type,"num");
			n.num=new numberNode;
			n.num->s=t[0].s;
			t.erase(t.begin());
			return n;
		}
	public:
		class getmostimportant{
			public:
				string text="";//find_address
				stringstream data;
				unordered_map<string,vari> varis;
				int n=0;
				void getasm(Node& node,string how_return){
					//cout << "node.type = " << node.type << ", op = " << node.op->op << endl;
					//cout << "a.type = " << node.op->a.type << ", b.type = " << node.op->b.type << endl;
					if(!strcmp(node.type,"op")){
						if(!strcmp(node.op->a.type,"op")){
							getasm(node.op->a,"eax");
							if(node.op->op=="~"){

							}else if(!strcmp(node.op->b.type,"op")){
								text+="pushl %eax\n";
								getasm(node.op->b,"ecx");
								text+="popl %eax\n";
							}else if(!strcmp(node.op->b.type,"num")){
								string c=node.op->b.num->s;
								if(c[0]=='\"'){
									data<<"_str_"<< n <<":\n"<<".asciz "<<c;
									text+="movl $_str_";text+= to_string(n);text +=",%ecx\n";
									node.op->b.var.type="char*";
									node.op->b.var.is_const=true;
								}else if(c[0]>='0' && c[0]<='9'){
									text+="movl $";text+= c;text += ",%ecx\n";
									node.op->b.var.type=konw_type(node.op->b.num->s);
									node.op->b.var.is_const=true;
									n++;
								}else{
									//这里处理变量，但别急，之后再写
								}
							}
						}else if(!strcmp(node.op->a.type,"num")){
							if(node.op->b.num->s[0]=='\"'){
								data<<"_str_"<< n <<":\n"<<".asciz "<<node.op->b.num->s;
								text+="movl $_str_";text+= to_string(n);text +=",%ecx\n";
								node.op->a.var.type="char*";
								node.op->a.var.is_const=true;
								n++;
							}else{
								text += "movl $" ;text+= node.op->a.num->s;text += ",%eax\n";
								if(node.op->op=="~"){
									
								}else if(!strcmp(node.op->b.type,"num")){
									text += "movl $" ;text+= node.op->b.num->s;text += ",%ecx\n";
									node.op->b.var.type=konw_type(node.op->b.num->s);
									node.op->b.var.is_const=true;
								}else if(!strcmp(node.op->b.type,"op")){
									text+="pushl eax\n";
									getasm(node.op->b,"ecx");
									text+="popl eax\n";
								}
								node.op->a.var.type=konw_type(node.op->a.num->s);
								node.op->a.var.is_const=true;
							}
						}
						if(node.op->op=="+" && (node.op->a.var.type=="int" || node.op->a.var.type=="uint") && (node.op->b.var.type=="int" || node.op->b.var.type=="uint")){
							if(how_return=="eax"){
								text+="addl %ecx,%eax\n";
							}else if(how_return=="ecx"){
								text+="addl %eax,%ecx\n";
							}else{
								text+="addl %eax,%ecx\n" ;text+= "movl %ecx,%edx\n";
							}
							node.var.type="int";
							node.var.is_const=node.op->a.var.is_const && node.op->b.var.is_const;
						}else if(node.op->op=="-" && (node.op->a.var.type=="int" || node.op->a.var.type=="uint") && (node.op->b.var.type=="int" || node.op->b.var.type=="uint")){
							text+="subl %ecx,%eax\n";
							if(how_return!="eax"){
								text+="movl %eax,%";
								text+=how_return+"\n";
							}
							node.var.type="int";
							node.var.is_const=node.op->a.var.is_const && node.op->b.var.is_const;
						}else if(node.op->op=="*" && (node.op->a.var.type=="int" || node.op->a.var.type=="uint") && (node.op->b.var.type=="int" || node.op->b.var.type=="uint")){

							if(how_return=="eax"){
								text+="imull %ecx,%eax\n";
							}else if(how_return=="ecx"){
								text+="imull %eax,%ecx\n";
							}else{
								text+="imull %eax,%ecx\n" ;text+= "movl %ecx,%edx\n";
							}
							node.var.type="int";
							node.var.is_const=node.op->a.var.is_const && node.op->b.var.is_const;
						}else if((node.op->op=="/" || node.op->op=="%") && (node.op->a.var.type=="int")){
							text+="cltd\n";text+="idivl %ecx\n";
							if(node.op->op=="/" && how_return!="eax"){
								text+="movl %eax,%"+how_return+"\n";
							}else if(node.op->op=="%" && how_return!="edx"){
								text+="movl %edx,%"+how_return+"\n";
							}
							node.var.type="int";
							node.var.is_const=node.op->a.var.is_const && node.op->b.var.is_const;
						}else if((node.op->op=="/" || node.op->op=="%") && (node.op->a.var.type=="uint")){
							text+="xorl %edx,%edx\n";
							text+="divl %ecx\n";
							if(node.op->op=="/" && how_return!="eax"){
								text+="movl %eax,%"+how_return+"\n";
							}else if(node.op->op=="%" && how_return!="edx"){
								text+="movl %edx,%"+how_return+"\n";
							}
							node.var.type="uint";
							node.var.is_const=node.op->a.var.is_const && node.op->b.var.is_const;
						}else if(node.op->op=="&"){
							if(how_return=="eax"){
								text+="andl %ecx,%eax\n";
							}else if(how_return=="ecx"){
								text+="andl %eax,%ecx\n";
							}else{
								text+="andl %eax,%ecx\n" ;text+= "movl %ecx,%edx\n";
							}
							node.var.type="void";
							node.var.is_const=node.op->a.var.is_const && node.op->b.var.is_const;
						}else if(node.op->op=="|"){
							if(how_return=="eax"){
								text+="orl %ecx,%eax\n";
							}else if(how_return=="ecx"){
								text+="orl %eax,%ecx\n";
							}else{
								text+="orl %eax,%ecx\n" ;text+= "movl %ecx,%edx\n";
							}
							node.var.type="void";
							node.var.is_const=node.op->a.var.is_const && node.op->b.var.is_const;
						}else if(node.op->op=="^"){
							if(how_return=="eax"){
								text+="xorl %ecx,%eax\n";
							}else if(how_return=="ecx"){
								text+="xorl %eax,%ecx\n";
							}else{
								text+="xorl %eax,%ecx\n" ;text+= "movl %ecx,%edx\n";
							}
							node.var.type="void";
							node.var.is_const=node.op->a.var.is_const && node.op->b.var.is_const;
						}else if(node.op->op=="~"){
							text+="notl %eax\n";
							if(how_return!="eax"){
								text+="movl %eax,%";
								text+=how_return;
								text+="\n";
							}
							node.var.type=node.op->a.var.type;
							node.var.is_const=node.op->a.var.is_const;
						}else{
							cerr << "Error: no such operation from " << node.op->a.var.type << " to " << node.op->b.var.type << endl;
						}
					}
					//cout << "start cout" << endl;
					//cout << "text good:" << text.good() << " fail:" << text.fail();
					//cout << text.size() << endl;
					//cout << text << endl;
				}
				void moremain(Node a){
					getasm(a,"eax");
					cout << text;
				}
		};
		void mains(){
			string s;
			getline(cin,s);
			//cout << "in mains" << endl;
			vector<token> tos=asstoken(s);
			//cout << "out asstoken" << endl;
			//for(int i=0;i<tos.size();i++){
			//	cout << tos[i].s << endl;
			//}
			gettree(tos);
			//cout << "gettree:OK" << endl;
			getmostimportant getm;
			getm.moremain(tree_start);
			//cout << getm.text.str() << "123" << endl;
		}
};
int main(){
	//cout << "out" << endl;
	todo_tree t;
	t.mains();
	//cout << "end";
	return 0;
}
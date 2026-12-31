#include <algorithm>
#include <cmath>
#include <cctype>
#include <cstdint>
#include <cerrno>
#include <fstream>
#include <functional>
#include <iomanip>
#include <iostream>
#include <limits>
#include <memory>
#include <optional>
#include <sstream>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <variant>
#include <vector>

namespace {
size_t callDepth=0;
struct Err : std::runtime_error {
    std::string code; std::size_t line, column;
    Err(std::string c,std::size_t l,std::size_t q,std::string m)
      : std::runtime_error(m),code(std::move(c)),line(l),column(q){}
};
void fail(const std::string& c,std::size_t l,std::size_t q,const std::string& m){
    throw Err(c,l,q,m);
}
enum class TT{End,Id,Num,String,Char,LP,RP,LB,RB,Semi,Comma,Colon,Arrow,
 Plus,Minus,Star,Slash,Percent,Equal,EqEq,BangEq,Bang,Lt,LtEq,Gt,GtEq,
 AndAnd,OrOr,Dot,LeftBracket,RightBracket,PlusEq,MinusEq,StarEq,SlashEq,PercentEq};
struct Tok{TT t;std::string text;std::size_t line=1,column=1,start=0,end=0;};
class Lex{
public:
 explicit Lex(const std::string&s):s_(s){}
 Tok next(){
  while(!e()&&std::isspace((unsigned char)peek())) adv();
  size_t l=line_,c=column_,st=off_;
  if(e())return{TT::End,"",l,c,st,off_};
  char x=adv();
  if(x=='/'&&!e()&&peek()=='/'){while(!e()&&peek()!='\n')adv();return next();}
  if(x=='/'&&!e()&&peek()=='*'){adv();while(!e()&&!(peek()=='*'&&peekN()=='/'))adv();if(e())fail("BL1007",l,c,"వ్యాఖ్య ముగింపు గుర్తు `*/` కనబడలేదు.");adv();adv();return next();}
  if(std::isalpha((unsigned char)x)||x=='_'){std::string v(1,x);while(!e()&&(std::isalnum((unsigned char)peek())||peek()=='_'))v+=adv();return{TT::Id,v,l,c,st,off_};}
  if(std::isdigit((unsigned char)x)){std::string v(1,x);while(!e()&&std::isdigit((unsigned char)peek()))v+=adv();if(!e()&&peek()=='.'){v+=adv();if(e()||!std::isdigit((unsigned char)peek()))fail("BL1011",l,c,"సంఖ్యలో దశాంశ బిందువు తర్వాత అంకె ఉండాలి.");while(!e()&&std::isdigit((unsigned char)peek()))v+=adv();}while(!e()&&peek()=='_'){if(!e()&&peekN()!='_'&&std::isdigit((unsigned char)peekN())){v+=adv();continue;}fail("BL1012",l,c,"సంఖ్యా స్థిరాంకంలో అంకెల మధ్య అనుమతించని గుర్తు ఉంది.");}return{TT::Num,v,l,c,st,off_};}
  if(x=='"')return str(l,c,st);
  if(x=='\'')return chr(l,c,st);
  auto one=[&](TT t,std::string z){return Tok{t,z,l,c,st,off_};};
  switch(x){
   case'(':return one(TT::LP,"(");case')':return one(TT::RP,")");case'{':return one(TT::LB,"{");case'}':return one(TT::RB,"}");
   case';':return one(TT::Semi,";");case',':return one(TT::Comma,",");case':':return one(TT::Colon,":");
   case'.':return one(TT::Dot,".");case'[':return one(TT::LeftBracket,"[");case']':return one(TT::RightBracket,"]");
   case'+':if(!e()&&peek()=='='){adv();return one(TT::PlusEq,"+=");}return one(TT::Plus,"+");
   case'-':if(!e()&&peek()=='>'){adv();return one(TT::Arrow,"->");}if(!e()&&peek()=='='){adv();return one(TT::MinusEq,"-=");}return one(TT::Minus,"-");
   case'*':if(!e()&&peek()=='='){adv();return one(TT::StarEq,"*=");}return one(TT::Star,"*");
   case'/':if(!e()&&peek()=='='){adv();return one(TT::SlashEq,"/=");}return one(TT::Slash,"/");
   case'%':if(!e()&&peek()=='='){adv();return one(TT::PercentEq,"%=");}return one(TT::Percent,"%");
   case'=':if(!e()&&peek()=='='){adv();return one(TT::EqEq,"==");}return one(TT::Equal,"=");
   case'!':if(!e()&&peek()=='='){adv();return one(TT::BangEq,"!=");}return one(TT::Bang,"!");
   case'<':if(!e()&&peek()=='='){adv();return one(TT::LtEq,"<=");}return one(TT::Lt,"<");
   case'>':if(!e()&&peek()=='='){adv();return one(TT::GtEq,">=");}return one(TT::Gt,">");
   case '&':if(!e()&&peek()=='&'){adv();return one(TT::AndAnd,"&&");}break;
   case '|':if(!e()&&peek()=='|'){adv();return one(TT::OrOr,"||");}break;
  }
  fail("BL1001",l,c,"గుర్తించలేని అక్షరం `" + std::string(1,x) + "` ఉంది.");
 }
private:
 const std::string&s_;size_t off_=0,line_=1,column_=1;
 bool e()const{return off_>=s_.size();}char peek()const{return e()?'\0':s_[off_];}char peekN()const{return off_+1>=s_.size()?'\0':s_[off_+1];}
 char adv(){char x=s_[off_++];if(x=='\n'){++line_;column_=1;}else++column_;return x;}
 Tok str(size_t l,size_t c,size_t st){
  std::string v;
  while(!e()&&peek()!='\"'){
   char x=adv();
   if(x=='\\'){
    if(e())fail("BL1005",line_,column_,"తప్పించు క్రమం `\\` చెల్లదు.");
    char q=adv();
    switch(q){
     case'n':v+='\n';break;case'r':v+='\r';break;case't':v+='\t';break;
     case'\\':v+='\\';break;case'"':v+='\"';break;case'\'':v+='\'';break;
     case'0':v+='\0';break;
     default:fail("BL1005",line_,column_-1,"తప్పించు క్రమం `\\"+std::string(1,q)+"` చెల్లదు.");
    }
   }else v+=x;
  }
  if(e())fail("BL1004",l,c,"పద స్థిరాంకం మూసివేయబడలేదు.");
  adv();return{TT::String,v,l,c,st,off_};
 }
 Tok chr(size_t l,size_t c,size_t st){
  std::string v;
  while(!e()&&peek()!='\''){
   char x=adv();
   if(x=='\\'){
    if(e())fail("BL1005",line_,column_,"తప్పించు క్రమం `\\` చెల్లదు.");
    char q=adv();
    switch(q){
     case'n':v+='\n';break;case'r':v+='\r';break;case't':v+='\t';break;
     case'\\':v+='\\';break;case'\'':v+='\'';break;case'"':v+='\"';break;
     default:fail("BL1005",line_,column_-1,"తప్పించు క్రమం `\\"+std::string(1,q)+"` చెల్లదు.");
    }
   }else v+=x;
  }
  if(e())fail("BL1003",l,c,"అక్షర స్థిరాంకం మూసివేయబడలేదు.");
  adv();size_t n=0;for(unsigned char b:v)if((b&0xc0)!=0x80)++n;
  if(n!=1)fail("BL1009",l,c,"అక్షర స్థిరాంకంలో ఒక యూనికోడ్ అక్షరం మాత్రమే ఉండాలి.");
  return{TT::Char,v,l,c,st,off_};
 }
};
struct Array;
struct Char{std::string value;};
using Value=std::variant<std::int64_t,float,double,bool,std::string,Char,std::shared_ptr<Array>>;
struct Array{std::vector<Value> values;std::string elementType;};
using Env=std::unordered_map<std::string,Value>;
struct Slot{Value value;std::string type;bool constant=false;bool initialized=true;};
using Scope=std::unordered_map<std::string,Slot>;
struct Param{std::string name,type;};
struct Fn{std::string returnType;std::vector<Param> params;std::string body;};
using FnMap=std::unordered_map<std::string,Fn>;
struct Expr{enum Kind{Lit,Var,Unary,Binary,Call,Index,ArrayLit,Length} kind;Value value{};std::string text;std::shared_ptr<Expr> a,b,c;std::vector<std::shared_ptr<Expr>> args;std::size_t line=1,column=1;};
std::string typeOf(const Value&v){if(std::holds_alternative<std::int64_t>(v))return"ankhe";if(std::holds_alternative<float>(v))return"baagam";if(std::holds_alternative<double>(v))return"pedda_baagam";if(std::holds_alternative<bool>(v))return"nijama";if(std::holds_alternative<Char>(v))return"akshar";if(std::holds_alternative<std::string>(v))return"padam";if(auto*p=std::get_if<std::shared_ptr<Array>>(&v))return (*p)->elementType+"[]";return"array";}
 Value sampleValue(const std::string&type){if(type=="nijama")return Value{false};if(type=="ankhe")return Value{std::int64_t{0}};if(type=="baagam")return Value{float{0}};if(type=="pedda_baagam")return Value{double{0}};if(type=="akshar")return Value{Char{"A"}};if(type=="padam")return Value{std::string{"x"}};if(type.size()>2&&type.substr(type.size()-2)==std::string("[]")){auto a=std::make_shared<Array>();a->elementType=type.substr(0,type.size()-2);return Value{a};}return Value{};}
std::string display(const Value&v){if(auto*p=std::get_if<std::int64_t>(&v))return std::to_string(*p);if(auto*p=std::get_if<float>(&v)){std::ostringstream o;o<<std::setprecision(9)<<*p;return o.str();}if(auto*p=std::get_if<double>(&v)){std::ostringstream o;o<<std::setprecision(17)<<*p;return o.str();}if(auto*p=std::get_if<bool>(&v))return*p?"nijam":"abaddham";if(auto*p=std::get_if<Char>(&v))return p->value;if(auto*p=std::get_if<std::string>(&v))return*p;return"";}
 std::string trimAscii(std::string s){size_t b=0,e=s.size();while(b<e&&(s[b]==' '||s[b]=='\t'||s[b]=='\n'||s[b]=='\r'||s[b]=='\f'||s[b]=='\v'))++b;while(e>b&&(s[e-1]==' '||s[e-1]=='\t'||s[e-1]=='\n'||s[e-1]=='\r'||s[e-1]=='\f'||s[e-1]=='\v'))--e;return s.substr(b,e-b);}
std::size_t scalarLength(const std::string&s){size_t n=0;for(unsigned char b:s)if((b&0xc0)!=0x80)++n;return n;}
std::string scalarAt(const std::string&s,size_t k){size_t n=0;for(size_t i=0;i<s.size();){size_t j=i+1;while(j<s.size()&&(static_cast<unsigned char>(s[j])&0xc0)==0x80)++j;if(n++==k)return s.substr(i,j-i);i=j;}return{};}
 bool isKeywordWord(const std::string&s){return s=="nijama"||s=="ankhe"||s=="baagam"||s=="pedda_baagam"||s=="akshar"||s=="padam"||s=="khaali"||s=="nijam"||s=="abaddham"||s=="sunyam"||s=="stiram"||s=="aite"||s=="kakapothe"||s=="unnanta_varaku"||s=="cheyi"||s=="prati"||s=="aapu"||s=="konasaagu"||s=="ennuko"||s=="sandarbham"||s=="saadharanam"||s=="kriya"||s=="ivvu"||s=="chupi"||s=="pampu";}
 bool isBuiltinWord(const std::string&s){return s=="chupi"||s=="read_line"||s=="to_ankhe"||s=="to_baagam"||s=="to_pedda_baagam"||s=="to_padam"||s=="length"||s=="substring"||s=="contains";}
 bool isLegacyWord(const std::string&s){return s=="integer"||s=="float"||s=="string"||s=="bagam"||s=="astiram"||s=="fun"||s=="return"||s=="else";}
 bool isReservedWord(const std::string&s){return s=="akshar8"||s=="akshar16"||s=="akshar32"||s=="pedda_akshar"||s=="chinna"||s=="pedda"||s=="gurtu"||s=="gurtu_leni"||s=="svayam"||s=="stira_viluva"||s=="takshana_stiram"||s=="modati_stiram"||s=="nishchalam"||s=="bayati"||s=="loplane"||s=="maaragalige"||s=="maaruthunna"||s=="vegam"||s=="daaram_sthaayi"||s=="maro_peru"||s=="vaadu"||s=="vargam"||s=="nirmaanam"||s=="kalayika"||s=="jaabita"||s=="andariki"||s=="sontham"||s=="rakshita"||s=="mitrudu"||s=="idi"||s=="maaya"||s=="peru_pradesham"||s=="namoona"||s=="rakam_peru"||s=="bhaavana"||s=="kaavaali"||s=="rakam_cheppu"||s=="spashtam"||s=="kotta"||s=="tolaginchu"||s=="parimaanam"||s=="saadharana_maarpu"||s=="live_maarpu"||s=="stira_maarpu"||s=="poorthi_maarpu"||s=="sari_cheyi"||s=="sari_kolata"||s=="prayatninchu"||s=="pattuko"||s=="visuru"||s=="tappu_ledu"||s=="vechi_undu"||s=="madhyalo_ivvu"||s=="chivarlo_ivvu"||s=="bhaagam_unit"||s=="techuko"||s=="yantra_bhasha"||s=="mundu_tanikhi"||s=="rakam_gurtu"||s=="vellu"||s=="mariyu"||s=="leda"||s=="kaadu"||s=="samaana_kaadu"||s=="bit_mariyu"||s=="bit_leda"||s=="veru_leda"||s=="vyatirekam"||s=="bit_mariyu_sama"||s=="bit_leda_sama"||s=="veru_leda_sama";}
struct Ctrl{enum K{None,Ret,Break,Cont} k=None;Value value{};};
class StaticFlowBefore {
public:
 static bool allPathsReturn(const std::string&source){
  Lex lexer(source);std::vector<Tok> tokens;
  while(true){Tok t=lexer.next();if(t.t==TT::End)break;tokens.push_back(t);}
  size_t i=0;return parseSequence(tokens,i,tokens.size());
 }
private:
 static bool parseSequence(const std::vector<Tok>&t,size_t&i,size_t end){
  while(i<end){
   if(t[i].t==TT::RB)return false;
   if(t[i].t==TT::Id&&t[i].text=="ivvu"){i++;while(i<end&&t[i].t!=TT::Semi)i++;if(i<end)i++;return true;}
   if(t[i].t==TT::Id&&t[i].text=="aite"){if(parseIf(t,i,end))return true;continue;}
   if(t[i].t==TT::Id&&t[i].text=="unnanta_varaku"){if(parseWhile(t,i,end))return true;continue;}
   if(t[i].t==TT::Id&&t[i].text=="cheyi"){if(parseDo(t,i,end))return true;continue;}
   if(t[i].t==TT::Id&&t[i].text=="prati"){if(parseFor(t,i,end))return true;continue;}
   if(t[i].t==TT::Id&&t[i].text=="ennuko"){if(parseSwitch(t,i,end))return true;continue;}
   if(t[i].t==TT::LB){if(parseBlock(t,i,end))return true;continue;}
   skipStatement(t,i,end);
  }
  return false;
 }
 static bool parseBlock(const std::vector<Tok>&t,size_t&i,size_t end){
  if(i>=end||t[i].t!=TT::LB)return false;i++;
  bool result=parseSequence(t,i,end);
  if(i<end&&t[i].t==TT::RB)i++;
  return result;
 }
 static bool parseIf(const std::vector<Tok>&t,size_t&i,size_t end){
  i++;if(i<end&&t[i].t==TT::LP)i++;size_t start=i;int depth=0;while(i<end){if(t[i].t==TT::LP)depth++;if(t[i].t==TT::RP&&depth==0)break;if(t[i].t==TT::RP)depth--;i++;}std::optional<bool> cond=constBool(t,start,i);if(i<end&&t[i].t==TT::RP)i++;bool yes=parseBlock(t,i,end),no=false,hasElse=false;if(i<end&&t[i].t==TT::Id&&t[i].text=="kakapothe"){i++;hasElse=true;no=parseBlock(t,i,end);}if(cond&&*cond)return yes;if(cond&&!*cond)return hasElse&&no;return hasElse&&yes&&no;
 }
 static bool parseWhile(const std::vector<Tok>&t,size_t&i,size_t end){
  i++;if(i<end&&t[i].t==TT::LP)i++;size_t start=i;int depth=0;while(i<end){if(t[i].t==TT::LP)depth++;if(t[i].t==TT::RP&&depth==0)break;if(t[i].t==TT::RP)depth--;i++;}std::optional<bool> cond=constBool(t,start,i);if(i<end&&t[i].t==TT::RP)i++;bool body=parseBlock(t,i,end);return cond&&*cond&&body;
 }
 static bool parseDo(const std::vector<Tok>&t,size_t&i,size_t end){
  i++;bool body=parseBlock(t,i,end);if(i<end&&t[i].t==TT::Id&&t[i].text=="unnanta_varaku")i++;if(i<end&&t[i].t==TT::LP)i++;while(i<end&&t[i].t!=TT::RP)i++;if(i<end&&t[i].t==TT::RP)i++;if(i<end&&t[i].t==TT::Semi)i++;return body;
 }
 static bool parseFor(const std::vector<Tok>&t,size_t&i,size_t end){
  i++;if(i<end&&t[i].t==TT::LP)i++;while(i<end&&t[i].t!=TT::Semi)i++;if(i<end&&t[i].t==TT::Semi)i++;size_t condStart=i;while(i<end&&t[i].t!=TT::Semi)i++;std::optional<bool> cond;bool omitted=(i==condStart);if(!omitted)cond=constBool(t,condStart,i);if(i<end&&t[i].t==TT::Semi)i++;while(i<end&&t[i].t!=TT::RP)i++;if(i<end&&t[i].t==TT::RP)i++;bool body=parseBlock(t,i,end);if(omitted)return body;if(cond&&*cond)return body;return false;
 }
 static bool parseSwitch(const std::vector<Tok>&t,size_t&i,size_t end){
  i++;if(i<end&&t[i].t==TT::LP)i++;int depth=0;while(i<end){if(t[i].t==TT::LP)depth++;if(t[i].t==TT::RP&&depth==0)break;if(t[i].t==TT::RP)depth--;i++;}if(i<end&&t[i].t==TT::RP)i++;if(i<end&&t[i].t==TT::LB)i++;struct Arm{size_t start,end;};std::vector<Arm> arms;size_t def=std::numeric_limits<size_t>::max();while(i<end&&t[i].t!=TT::RB){if(t[i].t==TT::Id&&t[i].text=="sandarbham"){i++;while(i<end&&t[i].t!=TT::Colon)i++;if(i<end&&t[i].t==TT::Colon)i++;size_t start=i;int brace=0;while(i<end){if(t[i].t==TT::LB)brace++;if(t[i].t==TT::RB){if(brace==0)break;brace--;}if(brace==0&&t[i].t==TT::Id&&(t[i].text=="sandarbham"||t[i].text=="saadharanam"))break;i++;}arms.push_back({start,i});}else if(t[i].t==TT::Id&&t[i].text=="saadharanam"){i++;while(i<end&&t[i].t!=TT::Colon)i++;if(i<end&&t[i].t==TT::Colon)i++;size_t start=i;int brace=0;while(i<end){if(t[i].t==TT::LB)brace++;if(t[i].t==TT::RB){if(brace==0)break;brace--;}if(brace==0&&t[i].t==TT::Id&&(t[i].text=="sandarbham"||t[i].text=="saadharanam"))break;i++;}def=arms.size();arms.push_back({start,i});}else i++;}if(i<end&&t[i].t==TT::RB)i++;if(def==std::numeric_limits<size_t>::max())return false;std::function<bool(size_t)> armReturn=[&](size_t n)->bool{if(n>=arms.size())return false;size_t j=arms[n].start;bool body=parseSequence(t,j,arms[n].end);if(body)return true;if(hasBreak(t,arms[n].start,arms[n].end))return false;return armReturn(n+1);};for(size_t n=0;n<arms.size();++n)if(!armReturn(n))return false;return true;
 }
 static std::optional<bool> constBool(const std::vector<Tok>&t,size_t start,size_t end){if(end-start==1){if(t[start].text=="nijam")return true;if(t[start].text=="abaddham")return false;}if(end-start==2&&t[start].text=="!"&&t[start+1].text=="nijam")return false;if(end-start==2&&t[start].text=="!"&&t[start+1].text=="abaddham")return true;return std::nullopt;}
 static bool hasBreak(const std::vector<Tok>&t,size_t start,size_t end){int depth=0;for(size_t i=start;i<end;++i){if(t[i].t==TT::LB)depth++;if(t[i].t==TT::RB&&depth>0)depth--;if(depth==0&&t[i].t==TT::Id&&t[i].text=="aapu")return true;}return false;}
 static void skipStatement(const std::vector<Tok>&t,size_t&i,size_t end){int depth=0;while(i<end){if(t[i].t==TT::LB)depth++;if(t[i].t==TT::RB){if(depth==0)return;depth--;i++;continue;}if(t[i].t==TT::Semi&&depth==0){i++;return;}i++;}}
};
class Parser{
public:
 Parser(const std::string&s,std::ostream&o,FnMap&f,std::vector<Scope> scopes={},bool functionBody=false,std::optional<std::string> ret=std::nullopt)
  :source_(s),lex_(s),out_(o),fns_(f),scopes_(std::move(scopes)),functionBody_(functionBody),ret_(std::move(ret)),cur_(lex_.next()){}
 Ctrl run(){Ctrl c;while(cur_.t!=TT::End){c=statement();if(c.k!=Ctrl::None)break;}if(functionBody_&&ret_&&*ret_!="khaali"&&c.k!=Ctrl::Ret)fail("BL4018",cur_.line,cur_.column,"`"+*ret_+"` ఫంక్షన్ నుంచి `" + *ret_ + "` రకం విలువ తప్పనిసరిగా తిరిగి ఇవ్వాలి.");return c;}
 Ctrl runSyntax(){Ctrl c;while(cur_.t!=TT::End){c=statement();if(c.k!=Ctrl::None)break;}return c;}
 Ctrl runBlock(){scopes_.push_back({});Ctrl c;while(cur_.t!=TT::End){c=statement();if(c.k!=Ctrl::None)break;}scopes_.pop_back();return c;}
 std::vector<Scope> scopes()const{return scopes_;}
 void setDepth(size_t loop,size_t sw){loopDepth_=loop;switchDepth_=sw;}
private:
 const std::string&source_;Lex lex_;std::ostream&out_;FnMap&fns_;std::vector<Scope> scopes_;bool functionBody_;std::optional<std::string> ret_;Tok cur_;
 void adv(){cur_=lex_.next();}
 bool is(const std::string&s)const{return cur_.t==TT::Id&&cur_.text==s;}
 Tok take(TT t,const std::string&e){if(cur_.t!=t)fail("BL2001",cur_.line,cur_.column,"`"+cur_.text+"` స్థానంలో `"+e+"` రావాలి.");Tok x=cur_;adv();return x;}
 Tok takeIdentifier(const std::string&e){Tok t=take(TT::Id,e);if(isKeywordWord(t.text)||isBuiltinWord(t.text)||isLegacyWord(t.text)||isReservedWord(t.text))fail("BL3005",t.line,t.column,"ఈ స్థానంలో `"+t.text+"` అనే గుర్తింపును ప్రకటించలేరు.");return t;}
 void semi(){if(cur_.t!=TT::Semi)fail("BL2002",cur_.line,cur_.column,"ప్రకటన చివర `;` గుర్తు అవసరం.");adv();}
 std::string parseType(bool allowVoid=false){Tok t=take(TT::Id,"రకం పేరు");if(t.text!="nijama"&&t.text!="ankhe"&&t.text!="baagam"&&t.text!="pedda_baagam"&&t.text!="akshar"&&t.text!="padam"&&t.text!="khaali")fail("BL3011",t.line,t.column,"`"+t.text+"` అనే రకం ఈ పరిధిలో ప్రకటించబడలేదు.");if(t.text=="khaali"&&!allowVoid)fail("BL4008",t.line,t.column,"`khaali` విలువను వ్యక్తీకరణలో ఉపయోగించలేరు.");std::string x=t.text;while(cur_.t==TT::LeftBracket){adv();take(TT::RightBracket,"']'");x+="[]";}return x;}
 std::string opText(TT t){switch(t){case TT::PlusEq:return"+";case TT::MinusEq:return"-";case TT::StarEq:return"*";case TT::SlashEq:return"/";case TT::PercentEq:return"%";default:return"";}}
 Slot* find(const std::string&n){for(auto i=scopes_.rbegin();i!=scopes_.rend();++i){auto x=i->find(n);if(x!=i->end())return &x->second;}return nullptr;}
 void declare(const std::string&n,Slot s){if(scopes_.empty())scopes_.push_back({});if(n=="chupi"||n=="read_line"||n=="to_ankhe"||n=="to_baagam"||n=="to_pedda_baagam"||n=="to_padam"||n=="length"||n=="substring"||n=="contains")fail("BL3005",cur_.line,cur_.column,"ఈ స్థానంలో `"+n+"` అనే గుర్తింపును ప్రకటించలేరు.");if(scopes_.back().count(n))fail("BL3001",cur_.line,cur_.column,"`"+n+"` స్థానం ఇప్పటికే ప్రకటించబడింది.");scopes_.back()[n]=std::move(s);}
 Ctrl statement(){
  if(cur_.t==TT::LB)return block();
  if(is("kriya")){functionDecl();return{};}
  if(is("astiram")||is("fun")||is("return")||is("pampu")){Tok x=cur_;adv();fail("BL2020",x.line,x.column,"ఈ భాషా సంచికలో ఈ నిర్మాణం ఇంకా అందుబాటులో లేదు.");}
  if(cur_.t==TT::Id&&isReservedWord(cur_.text)){Tok x=cur_;adv();fail("BL2020",x.line,x.column,"ఈ భాషా సంచికలో ఈ నిర్మాణం ఇంకా అందుబాటులో లేదు.");}
  if(is("ivvu")){Tok x=cur_;adv();if(!functionBody_)fail("BL5001",x.line,x.column,"`ivvu` ప్రకటన ఫంక్షన్ వెలుపల ఉపయోగించబడింది.");if(cur_.t==TT::Semi){semi();if(ret_&&*ret_!="khaali")fail("BL4016",x.line,x.column,"`ivvu` విలువ రకం `"+*ret_+"` కావాలి; `khaali` వచ్చింది.");return{Ctrl::Ret,Value{}};}Value v=eval(expression());semi();if(ret_&&*ret_!="khaali"&&typeOf(v)!=*ret_)fail("BL4016",x.line,x.column,"`ivvu` విలువ రకం `"+*ret_+"` కావాలి; `"+typeOf(v)+"` వచ్చింది.");if(ret_&&*ret_=="khaali")fail("BL4017",x.line,x.column,"`khaali` ఫంక్షన్ నుంచి విలువను తిరిగి ఇవ్వలేరు.");return{Ctrl::Ret,v};}
  if(is("aapu")){Tok x=cur_;adv();semi();if(!loopDepth_&&!switchDepth_)fail("BL5002",x.line,x.column,"`aapu` ప్రకటన లూప్ లేదా `ennuko` లోపల మాత్రమే ఉపయోగించాలి.");return{Ctrl::Break,{}};}
  if(is("konasaagu")){Tok x=cur_;adv();semi();if(!loopDepth_)fail("BL5003",x.line,x.column,"`konasaagu` ప్రకటన లూప్ లోపల మాత్రమే ఉపయోగించాలి.");return{Ctrl::Cont,{}};}
  if(is("chupi"))return output();
  if(is("aite"))return iff();
  if(is("unnanta_varaku"))return whileStmt();
  if(is("cheyi"))return doStmt();
  if(is("prati"))return forStmt();
  if(is("ennuko"))return switchStmt();
  if(is("stiram"))return declaration();
  if(cur_.t==TT::Id&&(cur_.text=="nijama"||cur_.text=="ankhe"||cur_.text=="baagam"||cur_.text=="pedda_baagam"||cur_.text=="akshar"||cur_.text=="padam"||cur_.text=="khaali"))return declaration();
  if(cur_.t==TT::Id&&(cur_.text=="integer"||cur_.text=="float"||cur_.text=="string"||cur_.text=="bagam")){Tok x=cur_;adv();fail("BL3011",x.line,x.column,"`"+x.text+"` అనే రకం ఈ పరిధిలో ప్రకటించబడలేదు.");}
  if(cur_.t==TT::Id)return assignmentOrExpr();
  return assignmentOrExpr();
 }
 Ctrl declarationNoSemi(){
  bool constant=false;if(is("stiram")){constant=true;adv();}
  std::string type=parseType();Tok name=takeIdentifier("స్థానం పేరు");if(constant&&cur_.t!=TT::Equal)fail("BL3003",name.line,name.column,"`stiram` స్థానానికి ప్రారంభ విలువ తప్పనిసరిగా ఇవ్వాలి.");
  Value v{};bool init=false;if(cur_.t==TT::Equal){adv();init=true;v=eval(expression(),type);if(typeOf(v)!=type)fail("BL4001",name.line,name.column,"ఈ వ్యక్తీకరణకు `"+type+"` రకం అవసరం; కానీ `"+typeOf(v)+"` వచ్చింది.");}if(!init&&constant)fail("BL3003",name.line,name.column,"`stiram` స్థానానికి ప్రారంభ విలువ తప్పనిసరిగా ఇవ్వాలి.");declare(name.text,{v,type,constant,init});return{};
 }
 Ctrl declaration(){declarationNoSemi();semi();return{};}
 Ctrl assignmentOrExpr(){
  if(cur_.t!=TT::Id)return exprStmt();
  Tok n=cur_;adv();if(isKeywordWord(n.text)||isBuiltinWord(n.text)||isLegacyWord(n.text)||isReservedWord(n.text))fail("BL3005",n.line,n.column,"ఈ స్థానంలో `"+n.text+"` అనే గుర్తింపును ప్రకటించలేరు.");if(cur_.t==TT::LeftBracket){adv();auto i=expression();take(TT::RightBracket,"']'");TT op=cur_.t;if(op!=TT::Equal&&op!=TT::PlusEq&&op!=TT::MinusEq&&op!=TT::StarEq&&op!=TT::SlashEq&&op!=TT::PercentEq)fail("BL2004",cur_.line,cur_.column,"ఈ స్థానంలో `"+cur_.text+"` ఉపయోగించలేరు.");adv();Value rhs=eval(expression());semi();Slot*s=find(n.text);if(!s)fail("BL3002",n.line,n.column,"`"+n.text+"` అనే స్థానం ప్రకటించబడలేదు.");if(s->constant)fail("BL3008",n.line,n.column,"`"+n.text+"` స్థానం యొక్క విలువను మార్చలేరు; ఇది `stiram` గా ప్రకటించబడింది.");auto a=std::get_if<std::shared_ptr<Array>>(&s->value);if(!a)fail("BL4012",n.line,n.column,"ఈ రకానికి సూచిక ద్వారా విలువను పొందలేరు.");Value idx=eval(i);if(!std::holds_alternative<std::int64_t>(idx))fail("BL4014",n.line,n.column,"శ్రేణి సూచిక `ankhe` రకంలో ఉండాలి.");auto k=std::get<std::int64_t>(idx);if(k<0||size_t(k)>=(*a)->values.size())fail("BL6003",n.line,n.column,"శ్రేణి సూచిక `"+std::to_string(k)+"` పరిమితికి బయట ఉంది; పొడవు `"+std::to_string((*a)->values.size())+"`.");std::string elem=(*a)->elementType;if(op==TT::Equal){if(typeOf(rhs)!=elem)fail("BL4001",n.line,n.column,"ఈ వ్యక్తీకరణకు `"+elem+"` రకం అవసరం; కానీ `"+typeOf(rhs)+"` వచ్చింది.");(*a)->values[size_t(k)]=rhs;}else{Value result=binary(opText(op),(*a)->values[size_t(k)],rhs,n.line,n.column);if(typeOf(result)!=elem)fail("BL4001",n.line,n.column,"ఈ వ్యక్తీకరణకు `"+elem+"` రకం అవసరం; కానీ `"+typeOf(result)+"` వచ్చింది.");(*a)->values[size_t(k)]=result;}return{};}
  if(cur_.t==TT::Equal||cur_.t==TT::PlusEq||cur_.t==TT::MinusEq||cur_.t==TT::StarEq||cur_.t==TT::SlashEq||cur_.t==TT::PercentEq){TT op=cur_.t;adv();Value rhs=eval(expression());semi();Slot*s=find(n.text);if(!s)fail("BL3002",n.line,n.column,"`"+n.text+"` అనే స్థానం ప్రకటించబడలేదు.");if(s->constant)fail("BL3008",n.line,n.column,"`"+n.text+"` స్థానం యొక్క విలువను మార్చలేరు; ఇది `stiram` గా ప్రకటించబడింది.");if(op==TT::Equal){if(typeOf(rhs)!=s->type&&!(s->type.find("[]")!=std::string::npos&&typeOf(rhs)=="array"))fail("BL4001",n.line,n.column,"ఈ వ్యక్తీకరణకు `"+s->type+"` రకం అవసరం; కానీ `"+typeOf(rhs)+"` వచ్చింది.");s->value=rhs;s->initialized=true;}else{s->value=binary(opText(op),s->value,rhs,n.line,n.column);}return{};}
  cur_=n;return exprStmt();
 }
  Ctrl assignmentNoSemi(){
   if(cur_.t!=TT::Id)fail("BL2004",cur_.line,cur_.column,"ఈ స్థానంలో `"+cur_.text+"` ఉపయోగించలేరు.");
   Tok n=cur_;adv();
   if(cur_.t==TT::LeftBracket){adv();auto i=expression();take(TT::RightBracket,"']'");TT op=cur_.t;if(op!=TT::Equal&&op!=TT::PlusEq&&op!=TT::MinusEq&&op!=TT::StarEq&&op!=TT::SlashEq&&op!=TT::PercentEq)fail("BL2004",cur_.line,cur_.column,"ఈ స్థానంలో `"+cur_.text+"` ఉపయోగించలేరు.");adv();Value rhs=eval(expression());Slot*s=find(n.text);if(!s)fail("BL3002",n.line,n.column,"`"+n.text+"` అనే స్థానం ప్రకటించబడలేదు.");if(s->constant)fail("BL3008",n.line,n.column,"`"+n.text+"` స్థానం యొక్క విలువను మార్చలేరు; ఇది `stiram` గా ప్రకటించబడింది.");auto a=std::get_if<std::shared_ptr<Array>>(&s->value);if(!a)fail("BL4012",n.line,n.column,"ఈ రకానికి సూచిక ద్వారా విలువను పొందలేరు.");Value idx=eval(i);if(!std::holds_alternative<std::int64_t>(idx))fail("BL4014",n.line,n.column,"శ్రేణి సూచిక `ankhe` రకంలో ఉండాలి.");auto k=std::get<std::int64_t>(idx);if(k<0||size_t(k)>=(*a)->values.size())fail("BL6003",n.line,n.column,"శ్రేణి సూచిక `"+std::to_string(k)+"` పరిమితికి బయట ఉంది; పొడవు `"+std::to_string((*a)->values.size())+"`.");std::string elem=(*a)->elementType;if(op==TT::Equal){if(typeOf(rhs)!=elem)fail("BL4001",n.line,n.column,"ఈ వ్యక్తీకరణకు `"+elem+"` రకం అవసరం; కానీ `"+typeOf(rhs)+"` వచ్చింది.");(*a)->values[size_t(k)]=rhs;}else{Value result=binary(opText(op),(*a)->values[size_t(k)],rhs,n.line,n.column);if(typeOf(result)!=elem)fail("BL4001",n.line,n.column,"ఈ వ్యక్తీకరణకు `"+elem+"` రకం అవసరం; కానీ `"+typeOf(result)+"` వచ్చింది.");(*a)->values[size_t(k)]=result;}return{};}
   if(cur_.t!=TT::Equal&&cur_.t!=TT::PlusEq&&cur_.t!=TT::MinusEq&&cur_.t!=TT::StarEq&&cur_.t!=TT::SlashEq&&cur_.t!=TT::PercentEq)fail("BL2004",cur_.line,cur_.column,"ఈ స్థానంలో `"+cur_.text+"` ఉపయోగించలేరు.");
   TT op=cur_.t;adv();Value rhs=eval(expression());Slot*s=find(n.text);if(!s)fail("BL3002",n.line,n.column,"`"+n.text+"` అనే స్థానం ప్రకటించబడలేదు.");if(s->constant)fail("BL3008",n.line,n.column,"`"+n.text+"` స్థానం యొక్క విలువను మార్చలేరు; ఇది `stiram` గా ప్రకటించబడింది.");if(op==TT::Equal){if(typeOf(rhs)!=s->type&&!(s->type.find("[]")!=std::string::npos&&typeOf(rhs)=="array"))fail("BL4001",n.line,n.column,"ఈ వ్యక్తీకరణకు `"+s->type+"` రకం అవసరం; కానీ `"+typeOf(rhs)+"` వచ్చింది.");s->value=rhs;s->initialized=true;}else{s->value=binary(opText(op),s->value,rhs,n.line,n.column);}return{};
  }
 Ctrl exprStmt(){auto e=expression();semi();eval(e);return{};}
 Ctrl output(){Tok x=cur_;adv();take(TT::LP,"'('");std::vector<Value>vs;if(cur_.t!=TT::RP){do{vs.push_back(eval(expression()));if(cur_.t!=TT::Comma)break;adv();}while(true);}take(TT::RP,"')'");semi();if(!vs.empty())for(size_t i=0;i<vs.size();++i){if(i)out_<<' ';std::string t=typeOf(vs[i]);if(t!="nijama"&&t!="ankhe"&&t!="baagam"&&t!="pedda_baagam"&&t!="akshar"&&t!="padam")fail("BL4015",x.line,x.column,"`chupi` కు మద్దతు ఉన్న విలువ రకం ఇవ్వాలి.");out_<<display(vs[i]);}out_<<'\n';return{};}
 Ctrl iff(){Tok x=cur_;adv();take(TT::LP,"'('");auto c=expression();take(TT::RP,"')'");if(typeOf(eval(c))!="nijama")fail("BL4005",x.line,x.column,"`aite` షరతు `nijama` రకంలో ఉండాలి.");bool yes=std::get<bool>(eval(c));Ctrl z;if(yes){z=block();if(is("kakapothe")){adv();skipBlock();}}else{skipBlock();if(is("kakapothe")){adv();z=block();}}return z;}
 Ctrl whileStmt(){Tok x=cur_;adv();take(TT::LP,"'('");auto c=expression();take(TT::RP,"')'");std::string body=extractBlock();++loopDepth_;Ctrl z;while(true){Value v=eval(c);if(typeOf(v)!="nijama")fail("BL5013",x.line,x.column,"లూప్‌లోని షరతు `nijama` రకంలో ఉండాలి.");if(!std::get<bool>(v))break;z=executeBody(body);if(z.k==Ctrl::Break)break;if(z.k==Ctrl::Ret)return z;if(z.k==Ctrl::Cont){z={};continue;}z={};}--loopDepth_;return{};}
 Ctrl doStmt(){Tok x=cur_;adv();std::string body=extractBlock();++loopDepth_;Ctrl z=executeBody(body);if(z.k==Ctrl::Break){--loopDepth_;return{};}if(z.k==Ctrl::Ret){--loopDepth_;return z;}if(!is("unnanta_varaku"))fail("BL2014",cur_.line,cur_.column,"`cheyi` బ్లాక్ తర్వాత `unnanta_varaku` షరతు అవసరం.");adv();take(TT::LP,"'('");auto c=expression();take(TT::RP,"')'");semi();while(true){Value v=eval(c);if(typeOf(v)!="nijama")fail("BL5013",x.line,x.column,"లూప్‌లోని షరతు `nijama` రకంలో ఉండాలి.");if(!std::get<bool>(v))break;z=executeBody(body);if(z.k==Ctrl::Break)break;if(z.k==Ctrl::Ret){--loopDepth_;return z;}if(z.k==Ctrl::Cont)continue;}--loopDepth_;return{};}
 Ctrl forStmt(){Tok x=cur_;adv();take(TT::LP,"'('");scopes_.push_back({});if(is("stiram")||(cur_.t==TT::Id&&(cur_.text=="nijama"||cur_.text=="ankhe"||cur_.text=="baagam"||cur_.text=="pedda_baagam"||cur_.text=="akshar"||cur_.text=="padam")))declarationNoSemi();else assignmentNoSemi();take(TT::Semi,"';'");std::shared_ptr<Expr> c;if(cur_.t==TT::Semi){adv();c=nullptr;}else{c=expression();take(TT::Semi,"';'");}std::string update;if(cur_.t==TT::RP){adv();}else{size_t start=cur_.start,end=start;while(cur_.t!=TT::RP){if(cur_.t==TT::End)fail("BL2013",x.line,x.column,"`prati` ప్రకటనలో మూడు భాగాలను `;` గుర్తులతో వేరు చేయాలి.");adv();}end=cur_.start;update=source_.substr(start,end-start)+";";take(TT::RP,"')'");}std::string body=extractBlock();++loopDepth_;Ctrl z;while(true){if(c){Value v=eval(c);if(typeOf(v)!="nijama")fail("BL5013",x.line,x.column,"లూప్‌లోని షరతు `nijama` రకంలో ఉండాలి.");if(!std::get<bool>(v))break;}z=executeBody(body);if(z.k==Ctrl::Break)break;if(z.k==Ctrl::Ret){scopes_.pop_back();return z;}executeUpdate(update);if(z.k==Ctrl::Cont){z={};continue;}z={};}--loopDepth_;scopes_.pop_back();return{};}
 Ctrl switchStmt(){Tok x=cur_;adv();take(TT::LP,"'('");auto e=expression();take(TT::RP,"')'");take(TT::LB,"'{'");++switchDepth_;struct Arm{Value label;std::string body;bool defaultArm=false;};std::vector<Arm> arms;size_t def=std::numeric_limits<size_t>::max();while(cur_.t!=TT::RB){if(is("sandarbham")){Tok labelTok=cur_;adv();auto labelExpr=expression();if(labelExpr->kind!=Expr::Lit)fail("BL2009",labelTok.line,labelTok.column,"`ennuko` ప్రకటనలో `sandarbham` తర్వాత స్థిరాంక విలువ అవసరం.");Value label=eval(labelExpr);take(TT::Colon,"':'");arms.push_back({label,extractArmBody(),false});}else if(is("saadharanam")){Tok defaultTok=cur_;adv();take(TT::Colon,"':'");if(def!=std::numeric_limits<size_t>::max())fail("BL5010",defaultTok.line,defaultTok.column,"`saadharanam` ఒకే `ennuko` ప్రకటనలో ఒక్కసారి మాత్రమే ఉండాలి.");def=arms.size();arms.push_back({Value{},extractArmBody(),true});}else fail("BL2010",cur_.line,cur_.column,"`ennuko` ప్రకటనలో `sandarbham` లేదా `saadharanam` అవసరం.");}take(TT::RB,"'}'");Value sw=eval(e);std::string st=typeOf(sw);if(st!="ankhe"&&st!="akshar"&&st!="padam")fail("BL4001",x.line,x.column,"ఈ వ్యక్తీకరణకు `ankhe`, `akshar` లేదా `padam` రకం అవసరం; కానీ `"+st+"` వచ్చింది.");size_t start=arms.size();for(size_t i=0;i<arms.size();++i){if(arms[i].defaultArm)continue;Value label=arms[i].label;if(typeOf(label)!=st)fail("BL4001",x.line,x.column,"ఈ వ్యక్తీకరణకు `"+st+"` రకం అవసరం; కానీ `"+typeOf(label)+"` వచ్చింది.");for(size_t j=0;j<i;++j){if(!arms[j].defaultArm&&typeOf(arms[j].label)==st&&((st=="ankhe"&&std::get<std::int64_t>(arms[j].label)==std::get<std::int64_t>(label))||(st=="akshar"&&std::get<Char>(arms[j].label).value==std::get<Char>(label).value)||(st=="padam"&&std::get<std::string>(arms[j].label)==std::get<std::string>(label))))fail("BL5011",x.line,x.column,"`sandarbham` విలువలు ఒకే `ennuko` ప్రకటనలో పునరావృతం కాకూడదు.");}if((st=="ankhe"&&std::get<std::int64_t>(sw)==std::get<std::int64_t>(label))||(st=="akshar"&&std::get<Char>(sw).value==std::get<Char>(label).value)||(st=="padam"&&std::get<std::string>(sw)==std::get<std::string>(label)))start=i;}if(start==arms.size()&&def!=std::numeric_limits<size_t>::max())start=def;if(start==arms.size()){--switchDepth_;return{};}for(size_t i=start;i<arms.size();++i){Ctrl c=executeBody(arms[i].body);if(c.k==Ctrl::Break)break;if(c.k==Ctrl::Ret){--switchDepth_;return c;}if(c.k==Ctrl::Cont){--switchDepth_;return c;}}--switchDepth_;return{};}
 Ctrl block(){take(TT::LB,"'{'");scopes_.push_back({});Ctrl z;while(cur_.t!=TT::RB){if(cur_.t==TT::End)fail("BL2003",cur_.line,cur_.column,"`{` కు సరిపడే `}` గుర్తు లేదు.");z=statement();if(z.k!=Ctrl::None)break;}take(TT::RB,"'}'");scopes_.pop_back();return z;}
 void skipBlock(){take(TT::LB,"'{'");size_t depth=1;while(depth){if(cur_.t==TT::End)fail("BL2003",cur_.line,cur_.column,"`{` కు సరిపడే `}` గుర్తు లేదు.");if(cur_.t==TT::LB)++depth;if(cur_.t==TT::RB)--depth;adv();}}
 std::string extractBlock(){take(TT::LB,"'{'");size_t start=cur_.start,depth=1,end=start;while(depth){if(cur_.t==TT::End)fail("BL2003",cur_.line,cur_.column,"`{` కు సరిపడే `}` గుర్తు లేదు.");if(cur_.t==TT::LB)++depth;if(cur_.t==TT::RB){--depth;if(!depth){end=cur_.start;break;}}adv();}take(TT::RB,"'}'");return source_.substr(start,end-start);}
 Ctrl executeBody(const std::string&body){Parser p(body,out_,fns_,scopes_,functionBody_,ret_);p.setDepth(loopDepth_,switchDepth_);Ctrl c=p.runBlock();scopes_=p.scopes();return c;}
 void executeUpdate(const std::string&update){if(update.empty())return;Parser p(update,out_,fns_,scopes_,functionBody_,ret_);p.setDepth(loopDepth_,switchDepth_);p.runBlock();scopes_=p.scopes();}
 std::string extractArmBody(){size_t start=cur_.start,depth=0,end=start;while(true){if(cur_.t==TT::End)fail("BL2003",cur_.line,cur_.column,"`{` కు సరిపడే `}` గుర్తు లేదు.");if(cur_.t==TT::LB)++depth;if(cur_.t==TT::RB){if(depth==0){end=cur_.start;break;}--depth;}if(depth==0&&(is("sandarbham")||is("saadharanam"))){end=cur_.start;break;}adv();}return source_.substr(start,end-start);}
 Ctrl functionDecl(){Tok k=cur_;adv();Tok n=takeIdentifier("ఫంక్షన్ పేరు");if(n.text=="chupi"||n.text=="read_line"||n.text=="to_ankhe"||n.text=="to_baagam"||n.text=="to_pedda_baagam"||n.text=="to_padam"||n.text=="length"||n.text=="substring"||n.text=="contains")fail("BL3005",n.line,n.column,"ఈ స్థానంలో `"+n.text+"` అనే గుర్తింపును ప్రకటించలేరు.");take(TT::LP,"'('");std::vector<Param>ps;if(cur_.t!=TT::RP){do{std::string t=parseType();Tok p=takeIdentifier("పరామితి పేరు");ps.push_back({p.text,t});if(cur_.t!=TT::Comma)break;adv();}while(true);}take(TT::RP,"')'");take(TT::Arrow,"'->'");std::string rt=parseType(true);take(TT::LB,"'{" );size_t st=cur_.start,depth=1;while(depth){if(cur_.t==TT::End)fail("BL2003",cur_.line,cur_.column,"`{` కు సరిపడే `}` గుర్తు లేదు.");if(cur_.t==TT::LB)++depth;if(cur_.t==TT::RB){--depth;if(!depth)break;}adv();}size_t en=cur_.start;take(TT::RB,"'}'");std::string body=source_.substr(st,en-st);if(fns_.count(n.text))fail("BL3010",n.line,n.column,"ఒకే పరిధిలో `"+n.text+"` అనే ఫంక్షన్‌ను మళ్లీ ప్రకటించలేరు.");fns_[n.text]={rt,ps,body};std::vector<Scope> local(1);for(const auto&p:ps)local.back()[p.name]={sampleValue(p.type),p.type,false,true};Parser syntax(body,out_,fns_,local,true,rt);syntax.setDepth(0,0);syntax.runSyntax();if(rt!="khaali"&&!StaticFlowBefore::allPathsReturn(body))fail("BL5008",n.line,n.column,"ఫంక్షన్ `"+n.text+"` తన ప్రతి మార్గంలో విలువను తిరిగి ఇవ్వాలి.");Parser validator(body,out_,fns_,std::move(local),true,rt);validator.setDepth(0,0);Ctrl c=validator.run();if(rt!="khaali"&&c.k!=Ctrl::Ret)fail("BL4018",n.line,n.column,"`"+n.text+"` ఫంక్షన్ నుంచి `"+rt+"` రకం విలువ తప్పనిసరిగా తిరిగి ఇవ్వాలి.");return{};}
 std::shared_ptr<Expr> expression(){return logicalOr();}
 std::shared_ptr<Expr> logicalOr(){auto x=logicalAnd();while(cur_.t==TT::OrOr){Tok o=cur_;adv();auto y=logicalAnd();x=mk(Expr::Binary,"||",x,y,o.line,o.column);}return x;}
 std::shared_ptr<Expr> logicalAnd(){auto x=equality();while(cur_.t==TT::AndAnd){Tok o=cur_;adv();auto y=equality();x=mk(Expr::Binary,"&&",x,y,o.line,o.column);}return x;}
 std::shared_ptr<Expr> equality(){auto x=comparison();while(cur_.t==TT::EqEq||cur_.t==TT::BangEq){Tok o=cur_;adv();auto y=comparison();x=mk(Expr::Binary,o.text,x,y,o.line,o.column);}return x;}
 std::shared_ptr<Expr> comparison(){auto x=add();while(cur_.t==TT::Lt||cur_.t==TT::LtEq||cur_.t==TT::Gt||cur_.t==TT::GtEq){Tok o=cur_;adv();auto y=add();x=mk(Expr::Binary,o.text,x,y,o.line,o.column);}return x;}
 std::shared_ptr<Expr> add(){auto x=mul();while(cur_.t==TT::Plus||cur_.t==TT::Minus){Tok o=cur_;adv();auto y=mul();x=mk(Expr::Binary,o.text,x,y,o.line,o.column);}return x;}
 std::shared_ptr<Expr> mul(){auto x=unary();while(cur_.t==TT::Star||cur_.t==TT::Slash||cur_.t==TT::Percent){Tok o=cur_;adv();auto y=unary();x=mk(Expr::Binary,o.text,x,y,o.line,o.column);}return x;}
 std::shared_ptr<Expr> unary(){if(cur_.t==TT::Bang||cur_.t==TT::Minus||cur_.t==TT::Plus){Tok o=cur_;adv();auto x=unary();return mk(Expr::Unary,o.text,x,nullptr,o.line,o.column);}return postfix();}
 std::shared_ptr<Expr> postfix(){auto x=primary();while(true){if(cur_.t==TT::LP){Tok o=cur_;adv();std::vector<std::shared_ptr<Expr>>a;if(cur_.t!=TT::RP){do{a.push_back(expression());if(cur_.t!=TT::Comma)break;adv();}while(true);}take(TT::RP,"')'");x=mk(Expr::Call,x->text,x,nullptr,o.line,o.column);x->args=a;}else if(cur_.t==TT::LeftBracket){adv();auto i=expression();take(TT::RightBracket,"']'");x=mk(Expr::Index,"",x,i,cur_.line,cur_.column);}else if(cur_.t==TT::Dot){adv();Tok m=take(TT::Id,"సభ్యుడు");if(m.text!="length")fail("BL4006",m.line,m.column,"`padam` రకానికి `"+m.text+"` సభ్యుడు అందుబాటులో లేదు.");x=mk(Expr::Length,"",x,nullptr,m.line,m.column);}else break;}return x;}
 std::shared_ptr<Expr> primary(){Tok x=cur_;if(x.t==TT::Num){adv();std::string z=x.text;z.erase(std::remove(z.begin(),z.end(),'_'),z.end());if(z.find('.')!=std::string::npos)return mk(Expr::Lit,"",nullptr,nullptr,x.line,x.column,Value{std::stod(z)});char*e=nullptr;long long n=std::strtoll(z.c_str(),&e,10);if(e==z.c_str()||*e||n<std::numeric_limits<std::int64_t>::min()||n>std::numeric_limits<std::int64_t>::max())fail("BL1008",x.line,x.column,"సంఖ్యా స్థిరాంకం `"+x.text+"` అనుమతించిన పరిమితిని మించింది.");return mk(Expr::Lit,"",nullptr,nullptr,x.line,x.column,Value{std::int64_t(n)});}if(x.t==TT::String){adv();return mk(Expr::Lit,"",nullptr,nullptr,x.line,x.column,Value{x.text});}if(x.t==TT::Char){adv();return mk(Expr::Lit,"",nullptr,nullptr,x.line,x.column,Value{Char{x.text}});}if(x.t==TT::Id){adv();if(x.text=="nijam")return mk(Expr::Lit,"",nullptr,nullptr,x.line,x.column,Value{true});if(x.text=="abaddham")return mk(Expr::Lit,"",nullptr,nullptr,x.line,x.column,Value{false});if(x.text=="sunyam")fail("BL4009",x.line,x.column,"`sunyam` విలువను ఈ రకానికి కేటాయించలేరు.");return mk(Expr::Var,x.text,nullptr,nullptr,x.line,x.column);}if(x.t==TT::LP){adv();auto y=expression();take(TT::RP,"')'");return y;}if(x.t==TT::LeftBracket){adv();std::vector<std::shared_ptr<Expr>>a;if(cur_.t!=TT::RightBracket){do{a.push_back(expression());if(cur_.t!=TT::Comma)break;adv();}while(true);}take(TT::RightBracket,"']'");auto z=mk(Expr::ArrayLit,"",nullptr,nullptr,x.line,x.column);z->args=a;return z;}fail("BL2005",x.line,x.column,"ఖాళీ కాని వ్యక్తీకరణ అవసరం.");}
 std::shared_ptr<Expr> mk(Expr::Kind k,std::string t,std::shared_ptr<Expr>a,std::shared_ptr<Expr>b,size_t l,size_t c,Value v=Value{}){auto x=std::make_shared<Expr>();x->kind=k;x->text=t;x->a=a;x->b=b;x->line=l;x->column=c;x->value=v;return x;}
 Value eval(const std::shared_ptr<Expr>&e,const std::string&context=""){if(e->kind==Expr::Lit){if(context=="baagam"&&std::holds_alternative<double>(e->value))return Value{float(std::get<double>(e->value))};return e->value;}if(e->kind==Expr::Var){auto*s=find(e->text);if(!s)fail("BL3002",e->line,e->column,"`"+e->text+"` అనే స్థానం ప్రకటించబడలేదు.");if(!s->initialized)fail("BL6004",e->line,e->column,"`"+e->text+"` స్థానం ప్రారంభించబడకముందే చదవబడింది.");return s->value;}if(e->kind==Expr::ArrayLit){std::string elem=context;if(elem.size()>2&&elem.substr(elem.size()-2)==std::string("[]"))elem.resize(elem.size()-2);auto ar=std::make_shared<Array>();for(auto&a:e->args){Value v=eval(a,elem);if(!elem.empty()&&typeOf(v)!=elem)fail("BL4013",e->line,e->column,"శ్రేణిలోని ప్రతి అంశం ఒకే రకానికి చెందినదై ఉండాలి.");if(ar->values.empty())elem=typeOf(v);else if(typeOf(v)!=elem)fail("BL4013",e->line,e->column,"శ్రేణిలోని ప్రతి అంశం ఒకే రకానికి చెందినదై ఉండాలి.");ar->values.push_back(v);}ar->elementType=elem;return Value{ar};}if(e->kind==Expr::Unary){Value v=eval(e->a);if(e->text=="!"){if(typeOf(v)!="nijama")fail("BL4019",e->line,e->column,"ఈ ఆపరేషన్‌లో `nijama` మరియు `nijama` రకాలు మాత్రమే అనుమతించబడతాయి.");return Value{!std::get<bool>(v)};}if(typeOf(v)=="ankhe"){auto n=std::get<std::int64_t>(v);if(e->text=="-"&&n==std::numeric_limits<std::int64_t>::min())fail("BL6002",e->line,e->column,"గణన ఫలితం `ankhe` పరిమితిని మించింది.");return Value{e->text=="-"?-n:n};}if(typeOf(v)=="baagam"){float n=std::get<float>(v);return Value{e->text=="-"?-n:n};}if(typeOf(v)=="pedda_baagam"){double n=std::get<double>(v);return Value{e->text=="-"?-n:n};}fail("BL4010",e->line,e->column,"`"+typeOf(v)+"` రకానికి `"+e->text+"` ఆపరేటర్ నిర్వచించబడలేదు.");}if(e->kind==Expr::Binary)return binary(e->text,eval(e->a),eval(e->b),e->line,e->column);if(e->kind==Expr::Length){Value v=eval(e->a);if(typeOf(v)=="padam")return Value{std::int64_t(scalarLength(std::get<std::string>(v)))};if(auto*a=std::get_if<std::shared_ptr<Array>>(&v))return Value{std::int64_t((*a)->values.size())};fail("BL4006",e->line,e->column,"`"+typeOf(v)+"` రకానికి `length` సభ్యుడు అందుబాటులో లేదు.");}if(e->kind==Expr::Index){Value v=eval(e->a);Value i=eval(e->b);if(!std::holds_alternative<std::int64_t>(i))fail("BL4014",e->line,e->column,"శ్రేణి సూచిక `ankhe` రకంలో ఉండాలి.");auto k=std::get<std::int64_t>(i);if(typeOf(v)=="padam"){auto&s=std::get<std::string>(v);if(k<0||size_t(k)>=scalarLength(s))fail("BL6003",e->line,e->column,"శ్రేణి సూచిక `"+std::to_string(k)+"` పరిమితికి బయట ఉంది; పొడవు `"+std::to_string(scalarLength(s))+"`.");return Value{Char{scalarAt(s,size_t(k))}};}if(auto*a=std::get_if<std::shared_ptr<Array>>(&v)){if(k<0||size_t(k)>=(*a)->values.size())fail("BL6003",e->line,e->column,"శ్రేణి సూచిక `"+std::to_string(k)+"` పరిమితికి బయట ఉంది; పొడవు `"+std::to_string((*a)->values.size())+"`.");return (*a)->values[size_t(k)];}fail("BL4012",e->line,e->column,"ఈ రకానికి సూచిక ద్వారా విలువను పొందలేరు.");} if(e->kind==Expr::Call){if(e->text=="read_line"){if(!e->args.empty())fail("BL5004",e->line,e->column,"ఫంక్షన్ `read_line` కు `0` పరామితులు అవసరం; `"+std::to_string(e->args.size())+"` ఇచ్చారు.");std::string line;if(!std::getline(std::cin,line))fail("BL7006",e->line,e->column,"`read_line` కు ఇన్‌పుట్ అందుబాటులో లేదు.");return Value{line};}if(e->text=="to_ankhe"||e->text=="to_baagam"||e->text=="to_pedda_baagam"||e->text=="to_padam"||e->text=="length"||e->text=="substring"||e->text=="contains")return builtin(e->text,e->args,e->line,e->column);auto f=fns_.find(e->text);if(f==fns_.end())fail("BL5005",e->line,e->column,"`"+e->text+"` ఫంక్షన్ నిర్వచించబడలేదు.");if(e->args.size()!=f->second.params.size())fail("BL5004",e->line,e->column,"ఫంక్షన్ `"+e->text+"` కు `"+std::to_string(f->second.params.size())+"` పరామితులు అవసరం; `"+std::to_string(e->args.size())+"` ఇచ్చారు.");std::vector<Scope> local;local.push_back({});for(size_t i=0;i<e->args.size();++i){Value v=eval(e->args[i],f->second.params[i].type);if(typeOf(v)!=f->second.params[i].type)fail("BL5006",e->line,e->column,"`"+e->text+"` ఫంక్షన్‌కు `"+std::to_string(i+1)+"` వ పరామితి రకం `"+f->second.params[i].type+"` కావాలి; `"+typeOf(v)+"` వచ్చింది."); local.back()[f->second.params[i].name]={v,f->second.params[i].type,false,true};}if(callDepth>=256)fail("BL6006",e->line,e->column,"ఫంక్షన్ పిలుపుల గరిష్ఠ లోతు దాటింది.");++callDepth;Parser p(f->second.body,out_,fns_,std::move(local),true,f->second.returnType);auto c=p.run();--callDepth;if(c.k!=Ctrl::Ret&&f->second.returnType!="khaali")fail("BL4018",e->line,e->column,"`"+e->text+"` ఫంక్షన్ నుంచి `"+f->second.returnType+"` రకం విలువ తప్పనిసరిగా తిరిగి ఇవ్వాలి.");if(f->second.returnType=="khaali")return Value{};return c.value;}fail("BL6012",e->line,e->column,"అంతర్గత విలువ రకం సరిపోలలేదు; అమలును నిలిపివేశారు.");}
 Value binary(const std::string&o,const Value&a,const Value&b,size_t l,size_t c){std::string ta=typeOf(a),tb=typeOf(b);if(o=="&&"||o=="||"){if(ta!="nijama"||tb!="nijama")fail("BL4019",l,c,"ఈ ఆపరేషన్‌లో `nijama` మరియు `nijama` రకాలు మాత్రమే అనుమతించబడతాయి.");return Value{o=="&&"?std::get<bool>(a)&&std::get<bool>(b):std::get<bool>(a)||std::get<bool>(b)};}if(o=="=="||o=="!="){if(ta!=tb)fail("BL4004",l,c,"రెండు ఆపరాండ్ల రకాలు ఒకేలా ఉండాలి; `"+ta+"` మరియు `"+tb+"` వచ్చాయి.");bool eq=ta=="ankhe"?std::get<std::int64_t>(a)==std::get<std::int64_t>(b):ta=="baagam"?std::get<float>(a)==std::get<float>(b):ta=="pedda_baagam"?std::get<double>(a)==std::get<double>(b):ta=="nijama"?std::get<bool>(a)==std::get<bool>(b):ta=="akshar"?std::get<Char>(a).value==std::get<Char>(b).value:std::get<std::string>(a)==std::get<std::string>(b);return Value{o=="=="?eq:!eq};}if(o=="<"||o=="<="||o==">"||o==">="){if(ta!=tb||!(ta=="ankhe"||ta=="baagam"||ta=="pedda_baagam"||ta=="padam"))fail("BL4011",l,c,"పోలిక ఆపరేటర్‌కు సరిపడే రకాలు అవసరం.");bool z=ta=="ankhe"?std::get<std::int64_t>(a)<std::get<std::int64_t>(b):ta=="baagam"?std::get<float>(a)<std::get<float>(b):ta=="pedda_baagam"?std::get<double>(a)<std::get<double>(b):std::get<std::string>(a)<std::get<std::string>(b);if(o=="<=")z=ta=="ankhe"?std::get<std::int64_t>(a)<=std::get<std::int64_t>(b):ta=="baagam"?std::get<float>(a)<=std::get<float>(b):ta=="pedda_baagam"?std::get<double>(a)<=std::get<double>(b):std::get<std::string>(a)<=std::get<std::string>(b);if(o==">")z=ta=="ankhe"?std::get<std::int64_t>(a)>std::get<std::int64_t>(b):ta=="baagam"?std::get<float>(a)>std::get<float>(b):ta=="pedda_baagam"?std::get<double>(a)>std::get<double>(b):std::get<std::string>(a)>std::get<std::string>(b);if(o==">=")z=ta=="ankhe"?std::get<std::int64_t>(a)>=std::get<std::int64_t>(b):ta=="baagam"?std::get<float>(a)>=std::get<float>(b):ta=="pedda_baagam"?std::get<double>(a)>=std::get<double>(b):std::get<std::string>(a)>=std::get<std::string>(b);return Value{z};}if(o=="+"&&ta=="padam"&&tb=="padam")return Value{std::get<std::string>(a)+std::get<std::string>(b)};if(ta!=tb||!(ta=="ankhe"||ta=="baagam"||ta=="pedda_baagam"))fail("BL4020",l,c,"ఈ ఆపరేషన్‌లో సంఖ్యా రకం అవసరం.");if(ta=="ankhe"){auto x=std::get<std::int64_t>(a),y=std::get<std::int64_t>(b);if((o=="/"||o=="%")&&y==0)fail("BL6001",l,c,"సున్నాతో భాగించలేరు.");std::int64_t r;if(o=="+"&&__builtin_add_overflow(x,y,&r)||o=="-"&&__builtin_sub_overflow(x,y,&r)||o=="*"&&__builtin_mul_overflow(x,y,&r))fail("BL6002",l,c,"గణన ఫలితం `ankhe` పరిమితిని మించింది.");if(o=="/")r=x/y;if(o=="%")r=x%y;return Value{r};}if(ta=="baagam"){float x=std::get<float>(a),y=std::get<float>(b);if((o=="/")&&y==0)fail("BL6001",l,c,"సున్నాతో భాగించలేరు.");return Value{o=="+"?x+y:o=="-"?x-y:o=="*"?x*y:o=="/"?x/y:float{0}};}double x=std::get<double>(a),y=std::get<double>(b);if(o=="/"&&y==0)fail("BL6001",l,c,"సున్నాతో భాగించలేరు.");return Value{o=="+"?x+y:o=="-"?x-y:o=="*"?x*y:x/y};}
 Value builtin(const std::string&n,const std::vector<std::shared_ptr<Expr>>&a,size_t l,size_t c){size_t expected=n=="substring"?3:n=="contains"?2:1;if(a.size()!=expected)fail("BL5004",l,c,"ఫంక్షన్ `"+n+"` కు `"+std::to_string(expected)+"` పరామితులు అవసరం; `"+std::to_string(a.size())+"` ఇచ్చారు.");if(n=="to_padam"){Value v=eval(a[0]);std::string t=typeOf(v);if(t!="ankhe"&&t!="baagam"&&t!="pedda_baagam"&&t!="nijama"&&t!="akshar")fail("BL4015",l,c,"`chupi` కు మద్దతు ఉన్న విలువ రకం ఇవ్వాలి.");return Value{display(v)};}if(n=="length"){Value v=eval(a[0]);if(typeOf(v)!="padam")fail("BL4001",l,c,"ఈ వ్యక్తీకరణకు `padam` రకం అవసరం; కానీ `"+typeOf(v)+"` వచ్చింది.");return Value{std::int64_t(scalarLength(std::get<std::string>(v)))};}if(n=="substring"){Value v=eval(a[0]);auto st=std::get<std::int64_t>(eval(a[1])),ct=std::get<std::int64_t>(eval(a[2]));size_t len=scalarLength(std::get<std::string>(v));if(st<0||size_t(st)>len||ct<0||size_t(st)+size_t(ct)>len)fail("BL6003",l,c,"శ్రేణి సూచిక `"+std::to_string(st)+"` పరిమితికి బయట ఉంది; పొడవు `"+std::to_string(len)+"`.");std::string r;for(size_t i=size_t(st);i<size_t(st)+size_t(ct);++i)r+=scalarAt(std::get<std::string>(v),i);return Value{r};}if(n=="contains"){Value v=eval(a[0]),s=eval(a[1]);return Value{std::get<std::string>(v).find(std::get<std::string>(s))!=std::string::npos};}if(n=="to_ankhe"){std::string s=trimAscii(std::get<std::string>(eval(a[0])));errno=0;char*e=nullptr;long long x=std::strtoll(s.c_str(),&e,10);if(errno==ERANGE||e==s.c_str()||*e)fail("BL7004",l,c,"`"+s+"` ను `ankhe` సంఖ్యగా మార్చలేకపోయారు.");return Value{std::int64_t(x)};}if(n=="to_baagam"||n=="to_pedda_baagam"){std::string s=trimAscii(std::get<std::string>(eval(a[0])));errno=0;char*e=nullptr;double d=std::strtod(s.c_str(),&e);if(errno==ERANGE||e==s.c_str()||*e||std::isnan(d)||std::isinf(d)||s.find('x')!=std::string::npos||s.find('X')!=std::string::npos)fail("BL7005",l,c,"`"+s+"` ను `baagam` సంఖ్యగా మార్చలేకపోయారు.");return n=="to_baagam"?Value{float(d)}:Value{d};}fail("BL5005",l,c,"`"+n+"` ఫంక్షన్ నిర్వచించబడలేదు.");}
 size_t loopDepth_=0,switchDepth_=0;
};


} // namespace
int main(int argc,char**argv){
 if(argc!=2){std::cerr<<"Usage: babu <source.babu>\n";return 2;}std::ifstream f(argv[1],std::ios::binary);if(!f){std::cerr<<argv[1]<<": error: cannot open source file\n";return 2;}std::string s((std::istreambuf_iterator<char>(f)),{});try{FnMap fs;std::vector<Scope> scopes(1);Parser p(s,std::cout,fs,std::move(scopes));p.run();}catch(const Err&e){std::cerr<<argv[1]<<':'<<e.line<<':'<<e.column<<": లోపం["<<e.code<<"]: "<<e.what()<<'\n';return 1;}return 0;
}

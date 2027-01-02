#include <algorithm>
#include <array>
#include <cmath>
#include <cctype>
#include <cstdint>
#include <cerrno>
#include <cstdlib>
#include <SDL3/SDL.h>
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
bool validationOnly=false;
struct Err : std::runtime_error {
    std::string code; std::size_t line, column;
    Err(std::string c,std::size_t l,std::size_t q,std::string m)
      : std::runtime_error(m),code(std::move(c)),line(l),column(q){}
};
bool validUtf8(const std::string&s){
 for(size_t i=0;i<s.size();){
  unsigned char c=static_cast<unsigned char>(s[i]);
  if(c<0x80){++i;continue;}
  size_t n=0;if((c&0xe0)==0xc0)n=2;else if((c&0xf0)==0xe0)n=3;else if((c&0xf8)==0xf0)n=4;else return false;
  if(i+n>s.size())return false;
  if((static_cast<unsigned char>(s[i+1])&0xc0)!=0x80)return false;
  if(n>=3&&(static_cast<unsigned char>(s[i+2])&0xc0)!=0x80)return false;
  if(n==4&&(static_cast<unsigned char>(s[i+3])&0xc0)!=0x80)return false;
  unsigned cp=c&((1u<<(8-n))-1);for(size_t j=1;j<n;++j)cp=(cp<<6)|(static_cast<unsigned char>(s[i+j])&0x3f);
  if(cp>0x10ffff||(cp>=0xd800&&cp<=0xdfff)||n==2&&cp<0x80||n==3&&cp<0x800||n==4&&cp<0x10000)return false;
  i+=n;
 }
 return true;
}
std::string utf8Source(std::string s){
 if(s.size()>=3&&static_cast<unsigned char>(s[0])==0xef&&static_cast<unsigned char>(s[1])==0xbb&&static_cast<unsigned char>(s[2])==0xbf)s.erase(0,3);
 if(!validUtf8(s))throw Err("BL1010",1,1,"ఫైలు UTF-8 రూపంలో లేదు లేదా దానిలో చెల్లని UTF-8 క్రమం ఉంది.");
 return s;
}
std::string unicodeUtf8(unsigned cp){
 if(cp<=0x7f)return std::string(1,char(cp));
 if(cp<=0x7ff)return std::string({char(0xc0|(cp>>6)),char(0x80|(cp&0x3f))});
 if(cp<=0xffff)return std::string({char(0xe0|(cp>>12)),char(0x80|((cp>>6)&0x3f)),char(0x80|(cp&0x3f))});
 return std::string({char(0xf0|(cp>>18)),char(0x80|((cp>>12)&0x3f)),char(0x80|((cp>>6)&0x3f)),char(0x80|(cp&0x3f))});
}
bool parseUnicodeEscape(const std::string&s,size_t&i,unsigned&cp){
 if(i>=s.size()||s[i]!='u')return false;++i;
 if(i>=s.size()||s[i]!='{')return false;++i;
 size_t digits=0;cp=0;
 while(i<s.size()&&s[i]!='}'){
  if(digits>=6)return false;char c=s[i++];int d;
  if(c>='0'&&c<='9')d=c-'0';else if(c>='a'&&c<='f')d=c-'a'+10;else if(c>='A'&&c<='F')d=c-'A'+10;else return false;
  cp=cp*16+d;++digits;
 }
 if(digits==0||i>=s.size()||s[i]!='}')return false;++i;
 if(cp>0x10ffff||(cp>=0xd800&&cp<=0xdfff))return false;
 return true;
}
size_t callDepth=0;
std::unordered_set<std::string> knownFunctions;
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
  while(true){
   while(!e()&&std::isspace((unsigned char)peek())) adv();
   size_t l=line_,c=column_,st=off_;
   if(e())return{TT::End,"",l,c,st,off_};
   char x=adv();
   if(x=='/'&&!e()&&peek()=='/'){while(!e()&&peek()!='\n')adv();continue;}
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
 }
private:
 const std::string&s_;size_t off_=0,line_=1,column_=1;
 bool e()const{return off_>=s_.size();}char peek()const{return e()?'\0':s_[off_];}char peekN()const{return off_+1>=s_.size()?'\0':s_[off_+1];}
 char adv(){char x=s_[off_++];if(x=='\n'){++line_;column_=1;}else if(x=='\t'){column_=((column_-1)/4+1)*4+1;}else if((static_cast<unsigned char>(x)&0xc0)!=0x80){++column_;}return x;}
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
     case'u':{size_t j=off_-1;unsigned cp=0;if(!parseUnicodeEscape(s_,j,cp))fail("BL1006",line_,column_-1,"యూనికోడ్ అక్షర క్రమం చెల్లదు.");off_=j;v+=unicodeUtf8(cp);break;}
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
   if(x=='\n'||x=='\r')fail("BL1003",l,c,"అక్షర స్థిరాంకం మూసివేయబడలేదు.");
   if(x=='\\'){
    if(e())fail("BL1005",line_,column_,"తప్పించు క్రమం `\\` చెల్లదు.");
    char q=adv();
    switch(q){
     case'n':v+='\n';break;case'r':v+='\r';break;case't':v+='\t';break;
     case'\\':v+='\\';break;case'\'':v+='\'';break;case'"':v+='\"';break;case'0':v+='\0';break;
     case'u':{size_t j=off_-1;unsigned cp=0;if(!parseUnicodeEscape(s_,j,cp))fail("BL1006",line_,column_-1,"యూనికోడ్ అక్షర క్రమం చెల్లదు.");off_=j;v+=unicodeUtf8(cp);break;}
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
void collectKnownFunctions(const std::string&source){
 knownFunctions.clear();
 Lex lex(source);
 size_t depth=0;
 while(true){
  Tok token=lex.next();
  if(token.t==TT::End)break;
  if(token.t==TT::LB){++depth;continue;}
  if(token.t==TT::RB){if(depth)--depth;continue;}
  if(depth==0&&token.t==TT::Id&&token.text=="kriya"){
   Tok name=lex.next();
   if(name.t==TT::Id)knownFunctions.insert(name.text);
  }
 }
}
struct Array;
struct Char{std::string value;};
struct Void{};
using Value=std::variant<std::int64_t,float,double,bool,std::string,Char,Void,std::shared_ptr<Array>>;
struct Array{std::vector<Value> values;std::string elementType;bool unknownLength=false;};
using Env=std::unordered_map<std::string,Value>;
struct Slot{Value value;std::string type;bool constant=false;bool initialized=true;};
using Scope=std::unordered_map<std::string,Slot>;
struct Param{std::string name,type;};
struct Fn{std::string returnType;std::vector<Param> params;std::string body;};
using FnMap=std::unordered_map<std::string,Fn>;
struct Expr{enum Kind{Lit,Var,Unary,Binary,Call,Index,ArrayLit,Length} kind;Value value{};std::string text;std::shared_ptr<Expr> a,b,c;std::vector<std::shared_ptr<Expr>> args;std::size_t line=1,column=1;};
std::string typeOf(const Value&v){if(std::holds_alternative<std::int64_t>(v))return"ankhe";if(std::holds_alternative<float>(v))return"baagam";if(std::holds_alternative<double>(v))return"pedda_baagam";if(std::holds_alternative<bool>(v))return"nijama";if(std::holds_alternative<Char>(v))return"akshar";if(std::holds_alternative<std::string>(v))return"padam";if(std::holds_alternative<Void>(v))return"khaali";if(auto*p=std::get_if<std::shared_ptr<Array>>(&v))return (*p)->elementType+"[]";return"array";}
 Value sampleValue(const std::string&type){if(type=="nijama")return Value{false};if(type=="ankhe")return Value{std::int64_t{0}};if(type=="baagam")return Value{float{0}};if(type=="pedda_baagam")return Value{double{0}};if(type=="akshar")return Value{Char{"A"}};if(type=="padam")return Value{std::string{"x"}};if(type.size()>2&&type.substr(type.size()-2)==std::string("[]")){auto a=std::make_shared<Array>();a->elementType=type.substr(0,type.size()-2);a->unknownLength=true;return Value{a};}return Value{};}
std::string display(const Value&v){if(auto*p=std::get_if<std::int64_t>(&v))return std::to_string(*p);if(auto*p=std::get_if<float>(&v)){std::ostringstream o;o<<std::setprecision(9)<<*p;return o.str();}if(auto*p=std::get_if<double>(&v)){std::ostringstream o;o<<std::setprecision(17)<<*p;return o.str();}if(auto*p=std::get_if<bool>(&v))return*p?"nijam":"abaddham";if(auto*p=std::get_if<Char>(&v))return p->value;if(auto*p=std::get_if<std::string>(&v))return*p;return"";}
 std::string trimAscii(std::string s){size_t b=0,e=s.size();while(b<e&&(s[b]==' '||s[b]=='\t'||s[b]=='\n'||s[b]=='\r'||s[b]=='\f'||s[b]=='\v'))++b;while(e>b&&(s[e-1]==' '||s[e-1]=='\t'||s[e-1]=='\n'||s[e-1]=='\r'||s[e-1]=='\f'||s[e-1]=='\v'))--e;return s.substr(b,e-b);}
std::size_t scalarLength(const std::string&s){size_t n=0;for(unsigned char b:s)if((b&0xc0)!=0x80)++n;return n;}
std::string scalarAt(const std::string&s,size_t k){size_t n=0;for(size_t i=0;i<s.size();){size_t j=i+1;while(j<s.size()&&(static_cast<unsigned char>(s[j])&0xc0)==0x80)++j;if(n++==k)return s.substr(i,j-i);i=j;}return{};}

struct SdlRuntime {
    SDL_Window* window = nullptr;
    SDL_Renderer* renderer = nullptr;
    bool initialized = false;
    bool quit = false;
    Uint64 lastFrameNs = 0;
};

SdlRuntime sdlRuntime;
size_t sdlWindowCreateCount=0;
size_t sdlPumpEventsCount=0;
size_t sdlPollEventsCount=0;

void sdlDestroyResources() {
    if (sdlRuntime.renderer) {
        SDL_DestroyRenderer(sdlRuntime.renderer);
        sdlRuntime.renderer = nullptr;
    }
    if (sdlRuntime.window) {
        SDL_DestroyWindow(sdlRuntime.window);
        sdlRuntime.window = nullptr;
    }
}

void sdlCleanup() {
    sdlDestroyResources();
    if (sdlRuntime.initialized) {
        SDL_Quit();
        sdlRuntime.initialized = false;
    }
    sdlRuntime.quit = false;
    sdlRuntime.lastFrameNs = 0;
}

bool isNativeName(const std::string& name) {
    return name=="game_open"||name=="game_next_frame"||name=="key_down"||
           name=="clear"||name=="draw_rect"||name=="draw_text"||name=="present";
}

std::optional<std::array<std::uint8_t,4>> parseHexColor(const std::string& text) {
    if (text.size()!=7&&text.size()!=9) return std::nullopt;
    if (text[0]!='#') return std::nullopt;
    std::array<std::uint8_t,4> result{0,0,0,255};
    for (size_t i=0;i<text.size()-1;i+=2) {
        int hi=0,lo=0;
        if (text[i+1]>='0'&&text[i+1]<='9') hi=text[i+1]-'0';
        else if (text[i+1]>='a'&&text[i+1]<='f') hi=text[i+1]-'a'+10;
        else if (text[i+1]>='A'&&text[i+1]<='F') hi=text[i+1]-'A'+10;
        else return std::nullopt;
        if (text[i+2]>='0'&&text[i+2]<='9') lo=text[i+2]-'0';
        else if (text[i+2]>='a'&&text[i+2]<='f') lo=text[i+2]-'a'+10;
        else if (text[i+2]>='A'&&text[i+2]<='F') lo=text[i+2]-'A'+10;
        else return std::nullopt;
        result[i/2]=static_cast<std::uint8_t>(hi*16+lo);
    }
    return result;
}
 bool isKeywordWord(const std::string&s){return s=="nijama"||s=="ankhe"||s=="baagam"||s=="pedda_baagam"||s=="akshar"||s=="padam"||s=="khaali"||s=="nijam"||s=="abaddham"||s=="sunyam"||s=="stiram"||s=="aite"||s=="kakapothe"||s=="unnanta_varaku"||s=="cheyi"||s=="prati"||s=="aapu"||s=="konasaagu"||s=="ennuko"||s=="sandarbham"||s=="saadharanam"||s=="kriya"||s=="ivvu"||s=="chupi"||s=="pampu";}
 bool isBuiltinWord(const std::string&s){return s=="chupi"||s=="read_line"||s=="to_ankhe"||s=="to_baagam"||s=="to_pedda_baagam"||s=="to_padam"||s=="length"||s=="substring"||s=="contains"||isNativeName(s);}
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
 Ctrl run(){Ctrl c;while(cur_.t!=TT::End){c=statement();if(c.k!=Ctrl::None)break;}if(!validationOnly&&functionBody_&&ret_&&*ret_!="khaali"&&c.k!=Ctrl::Ret)fail("BL4018",cur_.line,cur_.column,"`"+*ret_+"` ఫంక్షన్ నుంచి `" + *ret_ + "` రకం విలువ తప్పనిసరిగా తిరిగి ఇవ్వాలి.");return c;}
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
 void declare(const std::string&n,Slot s){if(scopes_.empty())scopes_.push_back({});if(isBuiltinWord(n))fail("BL3005",cur_.line,cur_.column,"ఈ స్థానంలో `"+n+"` అనే గుర్తింపును ప్రకటించలేరు.");if(fns_.count(n))fail("BL3014",cur_.line,cur_.column,"ఒకే పేరుతో స్థానిక స్థానం మరియు ఫంక్షన్‌ను ప్రకటించలేరు.");for(auto i=scopes_.rbegin();i!=scopes_.rend();++i)if(i->count(n))fail("BL3001",cur_.line,cur_.column,"`"+n+"` స్థానం ఇప్పటికే ప్రకటించబడింది.");scopes_.back()[n]=std::move(s);}
 Ctrl statement(){
  if(cur_.t==TT::LB)return block();
  if(is("kriya")){functionDecl();return{};}
  if(is("astiram")||is("fun")||is("return")||is("pampu")){Tok x=cur_;adv();fail("BL2020",x.line,x.column,"ఈ భాషా సంచికలో ఈ నిర్మాణం ఇంకా అందుబాటులో లేదు.");}
  if(cur_.t==TT::Id&&isReservedWord(cur_.text)){Tok x=cur_;adv();fail("BL2020",x.line,x.column,"ఈ భాషా సంచికలో ఈ నిర్మాణం ఇంకా అందుబాటులో లేదు.");}
  if(is("ivvu")){Tok x=cur_;adv();if(!functionBody_)fail("BL5001",x.line,x.column,"`ivvu` ప్రకటన ఫంక్షన్ వెలుపల ఉపయోగించబడింది.");if(cur_.t==TT::Semi){semi();if(ret_&&*ret_!="khaali")fail("BL4016",x.line,x.column,"`ivvu` విలువ రకం `"+*ret_+"` కావాలి; `khaali` వచ్చింది.");return{Ctrl::Ret,Value{Void{}}};}Value v=eval(expression());semi();if(ret_&&*ret_!="khaali"&&typeOf(v)!=*ret_)fail("BL4016",x.line,x.column,"`ivvu` విలువ రకం `"+*ret_+"` కావాలి; `"+typeOf(v)+"` వచ్చింది.");if(ret_&&*ret_=="khaali")fail("BL4017",x.line,x.column,"`khaali` ఫంక్షన్ నుంచి విలువను తిరిగి ఇవ్వలేరు.");return{Ctrl::Ret,v};}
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
 Ctrl callStatement(const Tok&n){
  take(TT::LP,"'('");
  std::vector<std::shared_ptr<Expr>>args;
  if(cur_.t!=TT::RP){do{args.push_back(expression());if(cur_.t!=TT::Comma)break;adv();}while(true);}
  take(TT::RP,"')'");
  semi();
  auto call=mk(Expr::Call,n.text,nullptr,nullptr,n.line,n.column);
  call->args=args;
  eval(call);
  return{};
 }
 Ctrl assignmentOrExpr(){
  if(cur_.t!=TT::Id)return exprStmt();
  Tok n=cur_;adv();if(isKeywordWord(n.text)||isLegacyWord(n.text)||isReservedWord(n.text)||(isBuiltinWord(n.text)&&cur_.t!=TT::LP))fail("BL3005",n.line,n.column,"ఈ స్థానంలో `"+n.text+"` అనే గుర్తింపును ప్రకటించలేరు.");if(cur_.t==TT::LP)return callStatement(n);if(cur_.t==TT::LeftBracket){adv();auto i=expression();take(TT::RightBracket,"']'");TT op=cur_.t;if(op!=TT::Equal&&op!=TT::PlusEq&&op!=TT::MinusEq&&op!=TT::StarEq&&op!=TT::SlashEq&&op!=TT::PercentEq)fail("BL2004",cur_.line,cur_.column,"ఈ స్థానంలో `"+cur_.text+"` ఉపయోగించలేరు.");adv();Value rhs=eval(expression());semi();Slot*s=find(n.text);if(!s)fail("BL3002",n.line,n.column,"`"+n.text+"` అనే స్థానం ప్రకటించబడలేదు.");if(s->constant)fail("BL3008",n.line,n.column,"`"+n.text+"` స్థానం యొక్క విలువను మార్చలేరు; ఇది `stiram` గా ప్రకటించబడింది.");auto a=std::get_if<std::shared_ptr<Array>>(&s->value);if(!a)fail("BL4012",n.line,n.column,"ఈ రకానికి సూచిక ద్వారా విలువను పొందలేరు.");Value idx=eval(i);if(!std::holds_alternative<std::int64_t>(idx))fail("BL4014",n.line,n.column,"శ్రేణి సూచిక `ankhe` రకంలో ఉండాలి.");auto k=std::get<std::int64_t>(idx);if(k<0||size_t(k)>=(*a)->values.size())fail("BL6003",n.line,n.column,"శ్రేణి సూచిక `"+std::to_string(k)+"` పరిమితికి బయట ఉంది; పొడవు `"+std::to_string((*a)->values.size())+"`.");std::string elem=(*a)->elementType;if(op==TT::Equal){if(typeOf(rhs)!=elem)fail("BL4001",n.line,n.column,"ఈ వ్యక్తీకరణకు `"+elem+"` రకం అవసరం; కానీ `"+typeOf(rhs)+"` వచ్చింది.");(*a)->values[size_t(k)]=rhs;}else{Value result=binary(opText(op),(*a)->values[size_t(k)],rhs,n.line,n.column);if(typeOf(result)!=elem)fail("BL4001",n.line,n.column,"ఈ వ్యక్తీకరణకు `"+elem+"` రకం అవసరం; కానీ `"+typeOf(result)+"` వచ్చింది.");(*a)->values[size_t(k)]=result;}return{};}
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
 Ctrl output(){Tok x=cur_;adv();take(TT::LP,"'('");std::vector<Value>vs;if(cur_.t!=TT::RP){do{vs.push_back(eval(expression()));if(cur_.t!=TT::Comma)break;adv();}while(true);}take(TT::RP,"')'");semi();for(size_t i=0;i<vs.size();++i){std::string t=typeOf(vs[i]);if(t!="nijama"&&t!="ankhe"&&t!="baagam"&&t!="pedda_baagam"&&t!="akshar"&&t!="padam")fail("BL4015",x.line,x.column,"`chupi` కు మద్దతు ఉన్న విలువ రకం ఇవ్వాలి.");}if(validationOnly)return{};if(!vs.empty())for(size_t i=0;i<vs.size();++i){if(i)out_<<' ';out_<<display(vs[i]);}out_<<'\n';if(!out_)fail("BL7007",x.line,x.column,"`chupi` కు ఇచ్చిన వాదనలలో ఒకదాన్ని ముద్రించలేకపోయారు.");return{};}
 Ctrl iff(){Tok x=cur_;adv();take(TT::LP,"'('");auto c=expression();take(TT::RP,"')'");if(typeOf(eval(c))!="nijama")fail("BL4005",x.line,x.column,"`aite` షరతు `nijama` రకంలో ఉండాలి.");bool yes=std::get<bool>(eval(c));if(validationOnly){std::string yesBody=extractBlock();std::string noBody;if(is("kakapothe")){adv();noBody=extractBlock();}executeBody(yesBody);if(!noBody.empty())executeBody(noBody);return{};}Ctrl z;if(yes){z=block();if(is("kakapothe")){adv();skipBlock();}}else{skipBlock();if(is("kakapothe")){adv();z=block();}}return z;}
 Ctrl whileStmt(){Tok x=cur_;adv();take(TT::LP,"'('");auto c=expression();take(TT::RP,"')'");std::string body=extractBlock();if(validationOnly){Value v=eval(c);if(typeOf(v)!="nijama")fail("BL5013",x.line,x.column,"లూప్‌లోని షరతు `nijama` రకంలో ఉండాలి.");++loopDepth_;executeBody(body);--loopDepth_;return{};}++loopDepth_;Ctrl z;while(true){Value v=eval(c);if(typeOf(v)!="nijama")fail("BL5013",x.line,x.column,"లూప్‌లోని షరతు `nijama` రకంలో ఉండాలి.");if(!std::get<bool>(v))break;z=executeBody(body);if(z.k==Ctrl::Break)break;if(z.k==Ctrl::Ret)return z;if(z.k==Ctrl::Cont){z={};continue;}z={};}--loopDepth_;return{};}
 Ctrl doStmt(){Tok x=cur_;adv();std::string body=extractBlock();if(validationOnly){++loopDepth_;executeBody(body);--loopDepth_;if(!is("unnanta_varaku"))fail("BL2014",cur_.line,cur_.column,"`cheyi` బ్లాక్ తర్వాత `unnanta_varaku` షరతు అవసరం.");adv();take(TT::LP,"'('");auto c=expression();take(TT::RP,"')'");semi();Value v=eval(c);if(typeOf(v)!="nijama")fail("BL5013",x.line,x.column,"లూప్‌లోని షరతు `nijama` రకంలో ఉండాలి.");return{};}++loopDepth_;Ctrl z=executeBody(body);if(z.k==Ctrl::Break){--loopDepth_;return{};}if(z.k==Ctrl::Ret){--loopDepth_;return z;}if(!is("unnanta_varaku"))fail("BL2014",cur_.line,cur_.column,"`cheyi` బ్లాక్ తర్వాత `unnanta_varaku` షరతు అవసరం.");adv();take(TT::LP,"'('");auto c=expression();take(TT::RP,"')'");semi();while(true){Value v=eval(c);if(typeOf(v)!="nijama")fail("BL5013",x.line,x.column,"లూప్‌లోని షరతు `nijama` రకంలో ఉండాలి.");if(!std::get<bool>(v))break;z=executeBody(body);if(z.k==Ctrl::Break)break;if(z.k==Ctrl::Ret){--loopDepth_;return z;}if(z.k==Ctrl::Cont)continue;}--loopDepth_;return{};}
 Ctrl forStmt(){Tok x=cur_;adv();take(TT::LP,"'('");scopes_.push_back({});if(is("stiram")||(cur_.t==TT::Id&&(cur_.text=="nijama"||cur_.text=="ankhe"||cur_.text=="baagam"||cur_.text=="pedda_baagam"||cur_.text=="akshar"||cur_.text=="padam")))declarationNoSemi();else assignmentNoSemi();take(TT::Semi,"';'");std::shared_ptr<Expr> c;if(cur_.t==TT::Semi){adv();c=nullptr;}else{c=expression();take(TT::Semi,"';'");}std::string update;if(cur_.t==TT::RP){adv();}else{size_t start=cur_.start,end=start;while(cur_.t!=TT::RP){if(cur_.t==TT::End)fail("BL2013",x.line,x.column,"`prati` ప్రకటనలో మూడు భాగాలను `;` గుర్తులతో వేరు చేయాలి.");adv();}end=cur_.start;update=source_.substr(start,end-start)+";";take(TT::RP,"')'");}std::string body=extractBlock();if(validationOnly){if(c){Value v=eval(c);if(typeOf(v)!="nijama")fail("BL5013",x.line,x.column,"లూప్‌లోని షరతు `nijama` రకంలో ఉండాలి.");}++loopDepth_;executeBody(body);executeUpdate(update);--loopDepth_;scopes_.pop_back();return{};}++loopDepth_;Ctrl z;while(true){if(c){Value v=eval(c);if(typeOf(v)!="nijama")fail("BL5013",x.line,x.column,"లూప్‌లోని షరతు `nijama` రకంలో ఉండాలి.");if(!std::get<bool>(v))break;}z=executeBody(body);if(z.k==Ctrl::Break)break;if(z.k==Ctrl::Ret){scopes_.pop_back();return z;}executeUpdate(update);if(z.k==Ctrl::Cont){z={};continue;}z={};}--loopDepth_;scopes_.pop_back();return{};}
 Ctrl switchStmt(){Tok x=cur_;adv();take(TT::LP,"'('");auto e=expression();take(TT::RP,"')'");take(TT::LB,"'{'");++switchDepth_;struct Arm{Value label;std::string body;bool defaultArm=false;};std::vector<Arm> arms;size_t def=std::numeric_limits<size_t>::max();while(cur_.t!=TT::RB){if(is("sandarbham")){Tok labelTok=cur_;adv();auto labelExpr=expression();if(labelExpr->kind!=Expr::Lit)fail("BL2009",labelTok.line,labelTok.column,"`ennuko` ప్రకటనలో `sandarbham` తర్వాత స్థిరాంక విలువ అవసరం.");Value label=eval(labelExpr);take(TT::Colon,"':'");arms.push_back({label,extractArmBody(),false});}else if(is("saadharanam")){Tok defaultTok=cur_;adv();take(TT::Colon,"':'");if(def!=std::numeric_limits<size_t>::max())fail("BL5010",defaultTok.line,defaultTok.column,"`saadharanam` ఒకే `ennuko` ప్రకటనలో ఒక్కసారి మాత్రమే ఉండాలి.");def=arms.size();arms.push_back({Value{},extractArmBody(),true});}else fail("BL2010",cur_.line,cur_.column,"`ennuko` ప్రకటనలో `sandarbham` లేదా `saadharanam` అవసరం.");}take(TT::RB,"'}'");Value sw=eval(e);std::string st=typeOf(sw);if(st!="ankhe"&&st!="akshar"&&st!="padam")fail("BL4001",x.line,x.column,"ఈ వ్యక్తీకరణకు `ankhe`, `akshar` లేదా `padam` రకం అవసరం; కానీ `"+st+"` వచ్చింది.");size_t start=arms.size();for(size_t i=0;i<arms.size();++i){if(arms[i].defaultArm)continue;Value label=arms[i].label;if(typeOf(label)!=st)fail("BL4001",x.line,x.column,"ఈ వ్యక్తీకరణకు `"+st+"` రకం అవసరం; కానీ `"+typeOf(label)+"` వచ్చింది.");for(size_t j=0;j<i;++j){if(!arms[j].defaultArm&&typeOf(arms[j].label)==st&&((st=="ankhe"&&std::get<std::int64_t>(arms[j].label)==std::get<std::int64_t>(label))||(st=="akshar"&&std::get<Char>(arms[j].label).value==std::get<Char>(label).value)||(st=="padam"&&std::get<std::string>(arms[j].label)==std::get<std::string>(label))))fail("BL5011",x.line,x.column,"`sandarbham` విలువలు ఒకే `ennuko` ప్రకటనలో పునరావృతం కాకూడదు.");}if((st=="ankhe"&&std::get<std::int64_t>(sw)==std::get<std::int64_t>(label))||(st=="akshar"&&std::get<Char>(sw).value==std::get<Char>(label).value)||(st=="padam"&&std::get<std::string>(sw)==std::get<std::string>(label)))start=i;}if(validationOnly){for(const auto&arm:arms)executeBody(arm.body);--switchDepth_;return{};}if(start==arms.size()&&def!=std::numeric_limits<size_t>::max())start=def;if(start==arms.size()){--switchDepth_;return{};}for(size_t i=start;i<arms.size();++i){Ctrl c=executeBody(arms[i].body);if(c.k==Ctrl::Break)break;if(c.k==Ctrl::Ret){--switchDepth_;return c;}if(c.k==Ctrl::Cont){if(!loopDepth_){--switchDepth_;fail("BL5003",x.line,x.column,"`konasaagu` ప్రకటన లూప్ లోపల మాత్రమే ఉపయోగించాలి.");}--switchDepth_;return c;}}--switchDepth_;return{};}
 Ctrl block(){take(TT::LB,"'{'");scopes_.push_back({});Ctrl z;while(cur_.t!=TT::RB){if(cur_.t==TT::End)fail("BL2003",cur_.line,cur_.column,"`{` కు సరిపడే `}` గుర్తు లేదు.");z=statement();if(z.k!=Ctrl::None)break;}take(TT::RB,"'}'");scopes_.pop_back();return z;}
 void skipBlock(){take(TT::LB,"'{'");size_t depth=1;while(depth){if(cur_.t==TT::End)fail("BL2003",cur_.line,cur_.column,"`{` కు సరిపడే `}` గుర్తు లేదు.");if(cur_.t==TT::LB)++depth;if(cur_.t==TT::RB)--depth;adv();}}
 std::string extractBlock(){take(TT::LB,"'{'");size_t start=cur_.start,depth=1,end=start;while(depth){if(cur_.t==TT::End)fail("BL2003",cur_.line,cur_.column,"`{` కు సరిపడే `}` గుర్తు లేదు.");if(cur_.t==TT::LB)++depth;if(cur_.t==TT::RB){--depth;if(!depth){end=cur_.start;break;}}adv();}take(TT::RB,"'}'");return source_.substr(start,end-start);}
 Ctrl executeBody(const std::string&body){Parser p(body,out_,fns_,scopes_,functionBody_,ret_);p.setDepth(loopDepth_,switchDepth_);Ctrl c=p.runBlock();scopes_=p.scopes();return c;}
 void executeUpdate(const std::string&update){if(update.empty())return;Parser p(update,out_,fns_,scopes_,functionBody_,ret_);p.setDepth(loopDepth_,switchDepth_);p.runBlock();scopes_=p.scopes();}
 std::string extractArmBody(){size_t start=cur_.start,depth=0,end=start;while(true){if(cur_.t==TT::End)fail("BL2003",cur_.line,cur_.column,"`{` కు సరిపడే `}` గుర్తు లేదు.");if(cur_.t==TT::LB)++depth;if(cur_.t==TT::RB){if(depth==0){end=cur_.start;break;}--depth;}if(depth==0&&(is("sandarbham")||is("saadharanam"))){end=cur_.start;break;}adv();}return source_.substr(start,end-start);}
 Ctrl functionDecl(){if(functionBody_)fail("BL2004",cur_.line,cur_.column,"ఈ స్థానంలో `kriya` ఉపయోగించలేరు.");Tok k=cur_;adv();Tok n=takeIdentifier("ఫంక్షన్ పేరు");if(isBuiltinWord(n.text)||isNativeName(n.text))fail("BL3005",n.line,n.column,"ఈ స్థానంలో `"+n.text+"` అనే గుర్తింపును ప్రకటించలేరు.");take(TT::LP,"'('");std::vector<Param>ps;if(cur_.t!=TT::RP){do{std::string t=parseType();Tok p=takeIdentifier("పరామితి పేరు");for(const auto&existing:ps)if(existing.name==p.text)fail("BL3001",p.line,p.column,"`"+p.text+"` స్థానం ఇప్పటికే ప్రకటించబడింది.");ps.push_back({p.text,t});if(cur_.t!=TT::Comma)break;adv();}while(true);}take(TT::RP,"')'");take(TT::Arrow,"'->'");std::string rt=parseType(true);take(TT::LB,"'{" );size_t st=cur_.start,depth=1;while(depth){if(cur_.t==TT::End)fail("BL2003",cur_.line,cur_.column,"`{` కు సరిపడే `}` గుర్తు లేదు.");if(cur_.t==TT::LB)++depth;if(cur_.t==TT::RB){--depth;if(!depth)break;}adv();}size_t en=cur_.start;take(TT::RB,"'}'");std::string body=source_.substr(st,en-st);if(fns_.count(n.text))fail("BL3010",n.line,n.column,"ఒకే పరిధిలో `"+n.text+"` అనే ఫంక్షన్‌ను మళ్లీ ప్రకటించలేరు.");if(find(n.text))fail("BL3014",n.line,n.column,"ఒకే పేరుతో స్థానిక స్థానం మరియు ఫంక్షన్‌ను ప్రకటించలేరు.");fns_[n.text]={rt,ps,body};std::vector<Scope> local(1);for(const auto&p:ps)local.back()[p.name]={sampleValue(p.type),p.type,false,true};Parser syntax(body,out_,fns_,local,true,rt);syntax.setDepth(0,0);syntax.runSyntax();if(rt!="khaali"&&!StaticFlowBefore::allPathsReturn(body))fail("BL5008",n.line,n.column,"ఫంక్షన్ `"+n.text+"` తన ప్రతి మార్గంలో విలువను తిరిగి ఇవ్వాలి.");Parser validator(body,out_,fns_,std::move(local),true,rt);validator.setDepth(0,0);bool previousValidation=validationOnly;validationOnly=true;validator.run();validationOnly=previousValidation;return{};}
 std::shared_ptr<Expr> expression(){return logicalOr();}
 std::shared_ptr<Expr> logicalOr(){auto x=logicalAnd();while(cur_.t==TT::OrOr){Tok o=cur_;adv();auto y=logicalAnd();x=mk(Expr::Binary,"||",x,y,o.line,o.column);}return x;}
 std::shared_ptr<Expr> logicalAnd(){auto x=equality();while(cur_.t==TT::AndAnd){Tok o=cur_;adv();auto y=equality();x=mk(Expr::Binary,"&&",x,y,o.line,o.column);}return x;}
 std::shared_ptr<Expr> equality(){auto x=comparison();while(cur_.t==TT::EqEq||cur_.t==TT::BangEq){Tok o=cur_;adv();auto y=comparison();x=mk(Expr::Binary,o.text,x,y,o.line,o.column);}return x;}
 std::shared_ptr<Expr> comparison(){auto x=add();while(cur_.t==TT::Lt||cur_.t==TT::LtEq||cur_.t==TT::Gt||cur_.t==TT::GtEq){Tok o=cur_;adv();auto y=add();x=mk(Expr::Binary,o.text,x,y,o.line,o.column);}return x;}
 std::shared_ptr<Expr> add(){auto x=mul();while(cur_.t==TT::Plus||cur_.t==TT::Minus){Tok o=cur_;adv();auto y=mul();x=mk(Expr::Binary,o.text,x,y,o.line,o.column);}return x;}
 std::shared_ptr<Expr> mul(){auto x=unary();while(cur_.t==TT::Star||cur_.t==TT::Slash||cur_.t==TT::Percent){Tok o=cur_;adv();auto y=unary();x=mk(Expr::Binary,o.text,x,y,o.line,o.column);}return x;}
 std::shared_ptr<Expr> unary(){if(cur_.t==TT::Bang||cur_.t==TT::Minus||cur_.t==TT::Plus){Tok o=cur_;adv();auto x=unary();return mk(Expr::Unary,o.text,x,nullptr,o.line,o.column);}return postfix();}
 std::shared_ptr<Expr> postfix(){auto x=primary();while(true){if(cur_.t==TT::LP){Tok o=cur_;adv();std::vector<std::shared_ptr<Expr>>a;if(cur_.t!=TT::RP){do{a.push_back(expression());if(cur_.t!=TT::Comma)break;adv();}while(true);}take(TT::RP,"')'");x=mk(Expr::Call,x->text,x,nullptr,o.line,o.column);x->args=a;}else if(cur_.t==TT::LeftBracket){adv();auto i=expression();take(TT::RightBracket,"']'");x=mk(Expr::Index,"",x,i,cur_.line,cur_.column);}else if(cur_.t==TT::Dot){adv();Tok m=take(TT::Id,"సభ్యుడు");if(m.text!="length")fail("BL4006",m.line,m.column,"`padam` రకానికి `"+m.text+"` సభ్యుడు అందుబాటులో లేదు.");x=mk(Expr::Length,"",x,nullptr,m.line,m.column);}else break;}return x;}
 std::shared_ptr<Expr> primary(){Tok x=cur_;if(x.t==TT::Num){adv();std::string z=x.text;z.erase(std::remove(z.begin(),z.end(),'_'),z.end());if(z.find('.')!=std::string::npos)return mk(Expr::Lit,"",nullptr,nullptr,x.line,x.column,Value{std::stod(z)});errno=0;char*e=nullptr;long long n=std::strtoll(z.c_str(),&e,10);if(errno==ERANGE||e==z.c_str()||*e||n<std::numeric_limits<std::int64_t>::min()||n>std::numeric_limits<std::int64_t>::max())fail("BL1008",x.line,x.column,"సంఖ్యా స్థిరాంకం `"+x.text+"` అనుమతించిన పరిమితిని మించింది.");return mk(Expr::Lit,"",nullptr,nullptr,x.line,x.column,Value{std::int64_t(n)});}if(x.t==TT::String){adv();return mk(Expr::Lit,"",nullptr,nullptr,x.line,x.column,Value{x.text});}if(x.t==TT::Char){adv();return mk(Expr::Lit,"",nullptr,nullptr,x.line,x.column,Value{Char{x.text}});}if(x.t==TT::Id){adv();if(x.text=="nijam")return mk(Expr::Lit,"",nullptr,nullptr,x.line,x.column,Value{true});if(x.text=="abaddham")return mk(Expr::Lit,"",nullptr,nullptr,x.line,x.column,Value{false});if(x.text=="sunyam")fail("BL4009",x.line,x.column,"`sunyam` విలువను ఈ రకానికి కేటాయించలేరు.");return mk(Expr::Var,x.text,nullptr,nullptr,x.line,x.column);}if(x.t==TT::LP){adv();auto y=expression();take(TT::RP,"')'");return y;}if(x.t==TT::LeftBracket){adv();std::vector<std::shared_ptr<Expr>>a;if(cur_.t!=TT::RightBracket){do{a.push_back(expression());if(cur_.t!=TT::Comma)break;adv();}while(true);}take(TT::RightBracket,"']'");auto z=mk(Expr::ArrayLit,"",nullptr,nullptr,x.line,x.column);z->args=a;return z;}fail("BL2005",x.line,x.column,"ఖాళీ కాని व्यक्तీకరణ అవసరం.");}
 std::shared_ptr<Expr> mk(Expr::Kind k,std::string t,std::shared_ptr<Expr>a,std::shared_ptr<Expr>b,size_t l,size_t c,Value v=Value{}){auto x=std::make_shared<Expr>();x->kind=k;x->text=t;x->a=a;x->b=b;x->line=l;x->column=c;x->value=v;return x;}
 Value eval(const std::shared_ptr<Expr>&e,const std::string&context=""){if(e->kind==Expr::Lit){if(context=="baagam"&&std::holds_alternative<double>(e->value))return Value{float(std::get<double>(e->value))};return e->value;}if(e->kind==Expr::Var){auto*s=find(e->text);if(!s)fail("BL3002",e->line,e->column,"`"+e->text+"` అనే స్థానం ప్రకటించబడలేదు.");if(!s->initialized)fail("BL6004",e->line,e->column,"`"+e->text+"` స్థానం ప్రారంభించబడకముందే చదవబడింది.");return s->value;}if(e->kind==Expr::ArrayLit){std::string elem=context;if(elem.size()>2&&elem.substr(elem.size()-2)==std::string("[]"))elem.resize(elem.size()-2);auto ar=std::make_shared<Array>();for(auto&a:e->args){Value v=eval(a,elem);if(!elem.empty()&&typeOf(v)!=elem)fail("BL4013",e->line,e->column,"శ్రేణిలోని ప్రతి అంశం ఒకే రకానికి చెందినదై ఉండాలి.");if(ar->values.empty())elem=typeOf(v);else if(typeOf(v)!=elem)fail("BL4013",e->line,e->column,"శ్రేణిలోని ప్రతి అంశం ఒకే రకానికి చెందినదై ఉండాలి.");ar->values.push_back(v);}ar->elementType=elem;return Value{ar};}if(e->kind==Expr::Unary){Value v=eval(e->a);if(e->text=="!"){if(typeOf(v)!="nijama")fail("BL4019",e->line,e->column,"ఈ ఆపరేషన్‌లో `nijama` మరియు `nijama` రకాలు మాత్రమే అనుమతించబడతాయి.");return Value{!std::get<bool>(v)};}if(typeOf(v)=="ankhe"){auto n=std::get<std::int64_t>(v);if(e->text=="-"&&n==std::numeric_limits<std::int64_t>::min())fail("BL6002",e->line,e->column,"గణన ఫలితం `ankhe` పరిమితిని మించింది.");return Value{e->text=="-"?-n:n};}if(typeOf(v)=="baagam"){float n=std::get<float>(v);return Value{e->text=="-"?-n:n};}if(typeOf(v)=="pedda_baagam"){double n=std::get<double>(v);return Value{e->text=="-"?-n:n};}fail("BL4010",e->line,e->column,"`"+typeOf(v)+"` రకానికి `"+e->text+"` ఆపరేటర్ నిర్వచించబడలేదు.");} if(e->kind==Expr::Binary){
  if(e->text=="&&"){
   Value left=eval(e->a);
   if(typeOf(left)!="nijama")fail("BL4019",e->line,e->column,"ఈ ఆపరేషన్‌లో `nijama` మరియు `nijama` రకాలు మాత్రమే అనుమతించబడతాయి.");
   if(!std::get<bool>(left))return Value{false};
   Value right=eval(e->b);
   if(typeOf(right)!="nijama")fail("BL4019",e->line,e->column,"ఈ ఆపరేషన్‌లో `nijama` మరియు `nijama` రకాలు మాత్రమే అనుమతించబడతాయి.");
   return Value{std::get<bool>(right)};
  }
  if(e->text=="||"){
   Value left=eval(e->a);
   if(typeOf(left)!="nijama")fail("BL4019",e->line,e->column,"ఈ ఆపరేషన్‌లో `nijama` మరియు `nijama` రకాలు మాత్రమే అనుమతించబడతాయి.");
   if(std::get<bool>(left))return Value{true};
   Value right=eval(e->b);
   if(typeOf(right)!="nijama")fail("BL4019",e->line,e->column,"ఈ ఆపరేషన్‌లో `nijama` మరియు `nijama` రకాలు మాత్రమే అనుమతించబడతాయి.");
   return Value{std::get<bool>(right)};
  }
  return binary(e->text,eval(e->a),eval(e->b),e->line,e->column);
 }if(e->kind==Expr::Length){Value v=eval(e->a);if(typeOf(v)=="padam")return Value{std::int64_t(scalarLength(std::get<std::string>(v)))};if(auto*a=std::get_if<std::shared_ptr<Array>>(&v))return Value{std::int64_t((*a)->values.size())};fail("BL4006",e->line,e->column,"`"+typeOf(v)+"` రకానికి `length` సభ్యుడు అందుబాటులో లేదు.");}if(e->kind==Expr::Index){Value v=eval(e->a);Value i=eval(e->b);if(!std::holds_alternative<std::int64_t>(i))fail("BL4014",e->line,e->column,"శ్రేణి సూచిక `ankhe` రకంలో ఉండాలి.");auto k=std::get<std::int64_t>(i);if(typeOf(v)=="padam"){auto&s=std::get<std::string>(v);if(k<0||size_t(k)>=scalarLength(s))fail("BL6003",e->line,e->column,"శ్రేణి సూచిక `"+std::to_string(k)+"` పరిమితికి బయట ఉంది; పొడవు `"+std::to_string(scalarLength(s))+"`.");return Value{Char{scalarAt(s,size_t(k))}};}if(auto*a=std::get_if<std::shared_ptr<Array>>(&v)){if(k<0)fail("BL6003",e->line,e->column,"శ్రేణి సూచిక `"+std::to_string(k)+"` పరిమితికి బయట ఉంది; పొడవు `"+std::to_string((*a)->values.size())+"`.");if(validationOnly&&(*a)->unknownLength)return sampleValue((*a)->elementType);if(size_t(k)>=(*a)->values.size())fail("BL6003",e->line,e->column,"శ్రేణి సూచిక `"+std::to_string(k)+"` పరిమితికి బయట ఉంది; పొడవు `"+std::to_string((*a)->values.size())+"`.");return (*a)->values[size_t(k)];}fail("BL4012",e->line,e->column,"ఈ రకానికి సూచిక ద్వారా విలువను పొందలేరు.");}     if(e->kind==Expr::Call){if(e->text=="read_line"){if(!e->args.empty())fail("BL5004",e->line,e->column,"ఫంక్షన్ `read_line` కు `0` పరామితులు అవసరం; `"+std::to_string(e->args.size())+"` ఇచ్చారు.");if(validationOnly)return Value{std::string{}};std::string line;if(!std::getline(std::cin,line))fail("BL7006",e->line,e->column,"`read_line` కు ఇన్‌పుట్ అందుబాటులో లేదు.");if(!validUtf8(line))fail("BL7006",e->line,e->column,"`read_line` కు ఇన్‌పుట్ అందుబాటులో లేదు.");return Value{line};}if(isNativeName(e->text))return nativeCall(e->text,e->args,e->line,e->column);if(e->text=="to_ankhe"||e->text=="to_baagam"||e->text=="to_pedda_baagam"||e->text=="to_padam"||e->text=="length"||e->text=="substring"||e->text=="contains")return builtin(e->text,e->args,e->line,e->column);auto f=fns_.find(e->text);if(f==fns_.end()){if(knownFunctions.count(e->text))fail("BL5009",e->line,e->column,"ఫంక్షన్ `"+e->text+"` ను తన నిర్వచనం పూర్తయ్యే ముందు ఈ సందర్భంలో పిలవలేరు.");fail("BL5005",e->line,e->column,"`"+e->text+"` ఫంక్షన్ నిర్వచించబడలేదు.");}if(e->args.size()!=f->second.params.size())fail("BL5004",e->line,e->column,"ఫంక్షన్ `"+e->text+"` కు `"+std::to_string(f->second.params.size())+"` పరామితులు అవసరం; `"+std::to_string(e->args.size())+"` ఇచ్చారు.");std::vector<Scope> local;local.push_back({}); for(size_t i=0;i<e->args.size();++i){Value v=eval(e->args[i],f->second.params[i].type);if(typeOf(v)!=f->second.params[i].type)fail("BL5006",e->line,e->column,"`"+e->text+"` ఫంక్షన్‌కు `"+std::to_string(i+1)+"` వ పరామితి రకం `"+f->second.params[i].type+"` కావాలి; `"+typeOf(v)+"` వచ్చింది."); local.back()[f->second.params[i].name]={v,f->second.params[i].type,false,true};}if(validationOnly)return sampleValue(f->second.returnType);if(callDepth>=256)fail("BL6006",e->line,e->column,"ఫంక్షన్ పిలుపుల గరిష్ఠ లోతు దాటింది.");++callDepth;Parser p(f->second.body,out_,fns_,std::move(local),true,f->second.returnType);auto c=p.run();--callDepth;if(c.k!=Ctrl::Ret&&f->second.returnType!="khaali")fail("BL4018",e->line,e->column,"`"+e->text+"` ఫంక్షన్ నుంచి `"+f->second.returnType+"` రకం విలువ తప్పనిసరిగా తిరిగి ఇవ్వాలి.");if(f->second.returnType=="khaali")return Value{Void{}};return c.value;}fail("BL6012",e->line,e->column,"అంతర్గత విలువ రకం సరిపోలలేదు; అమలును నిలిపివేశారు.");}
 Value binary(const std::string&o,const Value&a,const Value&b,size_t l,size_t c){std::string ta=typeOf(a),tb=typeOf(b);if(o=="&&"||o=="||"){if(ta!="nijama"||tb!="nijama")fail("BL4019",l,c,"ఈ ఆపరేషన్‌లో `nijama` మరియు `nijama` రకాలు మాత్రమే అనుమతించబడతాయి.");return Value{o=="&&"?std::get<bool>(a)&&std::get<bool>(b):std::get<bool>(a)||std::get<bool>(b)};}if(o=="=="||o=="!="){if(ta!=tb)fail("BL4004",l,c,"రెండు ఆపరాండ్ల రకాలు ఒకేలా ఉండాలి; `"+ta+"` మరియు `"+tb+"` వచ్చాయి.");bool eq=false;if(ta=="ankhe")eq=std::get<std::int64_t>(a)==std::get<std::int64_t>(b);else if(ta=="baagam")eq=std::get<float>(a)==std::get<float>(b);else if(ta=="pedda_baagam")eq=std::get<double>(a)==std::get<double>(b);else if(ta=="nijama")eq=std::get<bool>(a)==std::get<bool>(b);else if(ta=="akshar")eq=std::get<Char>(a).value==std::get<Char>(b).value;else if(ta=="padam")eq=std::get<std::string>(a)==std::get<std::string>(b);else if(ta.find("[]")!=std::string::npos)eq=std::get<std::shared_ptr<Array>>(a)==std::get<std::shared_ptr<Array>>(b);else fail("BL6012",l,c,"అంతర్గత విలువ రకం సరిపోలలేదు; అమలును నిలిపివేశారు.");return Value{o=="=="?eq:!eq};}if(o=="<"||o=="<="||o==">"||o==">="){if(ta!=tb||!(ta=="ankhe"||ta=="baagam"||ta=="pedda_baagam"||ta=="padam"))fail("BL4011",l,c,"పోలిక ఆపరేటర్‌కు సరిపడే రకాలు అవసరం.");bool z=ta=="ankhe"?std::get<std::int64_t>(a)<std::get<std::int64_t>(b):ta=="baagam"?std::get<float>(a)<std::get<float>(b):ta=="pedda_baagam"?std::get<double>(a)<std::get<double>(b):std::get<std::string>(a)<std::get<std::string>(b);if(o=="<=")z=ta=="ankhe"?std::get<std::int64_t>(a)<=std::get<std::int64_t>(b):ta=="baagam"?std::get<float>(a)<=std::get<float>(b):ta=="pedda_baagam"?std::get<double>(a)<=std::get<double>(b):std::get<std::string>(a)<=std::get<std::string>(b);if(o==">")z=ta=="ankhe"?std::get<std::int64_t>(a)>std::get<std::int64_t>(b):ta=="baagam"?std::get<float>(a)>std::get<float>(b):ta=="pedda_baagam"?std::get<double>(a)>std::get<double>(b):std::get<std::string>(a)>std::get<std::string>(b);if(o==">=")z=ta=="ankhe"?std::get<std::int64_t>(a)>=std::get<std::int64_t>(b):ta=="baagam"?std::get<float>(a)>=std::get<float>(b):ta=="pedda_baagam"?std::get<double>(a)>=std::get<double>(b):std::get<std::string>(a)>=std::get<std::string>(b);return Value{z};}if(o=="+"&&ta=="padam"&&tb=="padam")return Value{std::get<std::string>(a)+std::get<std::string>(b)};if(ta!=tb||!(ta=="ankhe"||ta=="baagam"||ta=="pedda_baagam"))fail("BL4020",l,c,"ఈ ఆపరేషన్‌లో సంఖ్యా రకం అవసరం.");if(ta=="ankhe"){auto x=std::get<std::int64_t>(a),y=std::get<std::int64_t>(b);if((o=="/"||o=="%")&&y==0)fail("BL6001",l,c,"సున్నాతో భాగించలేరు.");std::int64_t r;if(o=="+"&&__builtin_add_overflow(x,y,&r)||o=="-"&&__builtin_sub_overflow(x,y,&r)||o=="*"&&__builtin_mul_overflow(x,y,&r))fail("BL6002",l,c,"గణన ఫలితం `ankhe` పరిమితిని మించింది.");if(o=="/"){if(x==std::numeric_limits<std::int64_t>::min()&&y==-1)fail("BL6002",l,c,"గణన ఫలితం `ankhe` పరిమితిని మించింది.");r=x/y;}if(o=="%"){if(x==std::numeric_limits<std::int64_t>::min()&&y==-1)return Value{std::int64_t{0}};r=x%y;}return Value{r};}if(ta=="baagam"){float x=std::get<float>(a),y=std::get<float>(b);if((o=="/")&&y==0)fail("BL6001",l,c,"సున్నాతో భాగించలేరు.");return Value{o=="+"?x+y:o=="-"?x-y:o=="*"?x*y:o=="/"?x/y:float{0}};}double x=std::get<double>(a),y=std::get<double>(b);if(o=="/"&&y==0)fail("BL6001",l,c,"సున్నాతో భాగించలేరు.");return Value{o=="+"?x+y:o=="-"?x-y:o=="*"?x*y:x/y};}
 Value builtin(const std::string&n,const std::vector<std::shared_ptr<Expr>>&a,size_t l,size_t c){size_t expected=n=="substring"?3:n=="contains"?2:1;if(a.size()!=expected)fail("BL5004",l,c,"ఫంక్షన్ `"+n+"` కు `"+std::to_string(expected)+"` పరామితులు అవసరం; `"+std::to_string(a.size())+"` ఇచ్చారు.");std::vector<Value> values;for(const auto&e:a)values.push_back(eval(e));if(n=="to_padam"){std::string t=typeOf(values[0]);if(t!="ankhe"&&t!="baagam"&&t!="pedda_baagam"&&t!="nijama"&&t!="akshar")fail("BL4015",l,c,"`chupi` కు మద్దతు ఉన్న విలువ రకం ఇవ్వాలి.");if(validationOnly)return Value{std::string{"0"}};return Value{display(values[0])};}if(n=="length"){if(typeOf(values[0])!="padam")fail("BL4001",l,c,"ఈ వ్యక్తీకరణకు `padam` రకం అవసరం; కానీ `"+typeOf(values[0])+"` వచ్చింది.");if(validationOnly)return Value{std::int64_t{0}};return Value{std::int64_t(scalarLength(std::get<std::string>(values[0])))};}if(n=="substring"){if(typeOf(values[0])!="padam")fail("BL4001",l,c,"ఈ వ్యక్తీకరణకు `padam` రకం అవసరం; కానీ `"+typeOf(values[0])+"` వచ్చింది.");if(typeOf(values[1])!="ankhe"||typeOf(values[2])!="ankhe")fail("BL4014",l,c,"శ్రేణి సూచిక `ankhe` రకంలో ఉండాలి.");if(validationOnly)return Value{std::string{}};auto st=std::get<std::int64_t>(values[1]),ct=std::get<std::int64_t>(values[2]);size_t len=scalarLength(std::get<std::string>(values[0]));if(st<0||size_t(st)>len||ct<0||size_t(st)+size_t(ct)>len)fail("BL6003",l,c,"శ్రేణి సూచిక `"+std::to_string(st)+"` పరిమితికి బయట ఉంది; పొడవు `"+std::to_string(len)+"`.");std::string r;for(size_t i=size_t(st);i<size_t(st)+size_t(ct);++i)r+=scalarAt(std::get<std::string>(values[0]),i);return Value{r};}if(n=="contains"){if(typeOf(values[0])!="padam"||typeOf(values[1])!="padam")fail("BL4001",l,c,"ఈ వ్యక్తీకరణకు `padam` రకం అవసరం; కానీ `"+typeOf(values[0])+"` మరియు `"+typeOf(values[1])+"` వచ్చాయి.");if(validationOnly)return Value{false};return Value{std::get<std::string>(values[0]).find(std::get<std::string>(values[1]))!=std::string::npos};}if(n=="to_ankhe"){if(typeOf(values[0])!="padam")fail("BL4001",l,c,"ఈ వ్యక్తీకరణకు `padam` రకం అవసరం; కానీ `"+typeOf(values[0])+"` వచ్చింది.");if(validationOnly)return Value{std::int64_t{0}};std::string s=trimAscii(std::get<std::string>(values[0]));errno=0;char*e=nullptr;long long x=std::strtoll(s.c_str(),&e,10);if(errno==ERANGE||e==s.c_str()||*e||x<std::numeric_limits<std::int64_t>::min()||x>std::numeric_limits<std::int64_t>::max())fail("BL7004",l,c,"`"+s+"` ను `ankhe` సంఖ్యగా మార్చలేకపోయారు.");return Value{std::int64_t(x)};}if(n=="to_baagam"||n=="to_pedda_baagam"){if(typeOf(values[0])!="padam")fail("BL4001",l,c,"ఈ వ్యక్తీకరణకు `padam` రకం అవసరం; కానీ `"+typeOf(values[0])+"` వచ్చింది.");if(validationOnly)return n=="to_baagam"?Value{float{0}}:Value{double{0}};std::string s=trimAscii(std::get<std::string>(values[0]));errno=0;char*e=nullptr;double d=std::strtod(s.c_str(),&e);if(errno==ERANGE||e==s.c_str()||*e||std::isnan(d)||std::isinf(d)||s.find('x')!=std::string::npos||s.find('X')!=std::string::npos)fail("BL7005",l,c,"`"+s+"` ను `baagam` సంఖ్యగా మార్చలేకపోయారు.");return n=="to_baagam"?Value{float(d)}:Value{d};}fail("BL5005",l,c,"`"+n+"` ఫంక్షన్ నిర్వచించబడలేదు.");}
 Value nativeCall(const std::string&n,const std::vector<std::shared_ptr<Expr>>&a,size_t l,size_t c){
  std::vector<Value> values;
  for(const auto&e:a) values.push_back(eval(e));
  size_t expected=n=="game_open"?3:n=="draw_rect"||n=="draw_text"?5:n=="game_next_frame"||n=="present"?0:n=="key_down"||n=="clear"?1:0;
  if(values.size()!=expected)fail("BL5004",l,c,"ఫంక్షన్ `"+n+"` కు `"+std::to_string(expected)+"` పరామితులు అవసరం; `"+std::to_string(values.size())+"` ఇచ్చారు.");
  std::vector<std::string> types;
  if(n=="game_open")types={"ankhe","ankhe","padam"};
  else if(n=="key_down"||n=="clear")types={"padam"};
  else if(n=="draw_rect")types={"ankhe","ankhe","ankhe","ankhe","padam"};
  else if(n=="draw_text")types={"ankhe","ankhe","padam","ankhe","padam"};
  for(size_t i=0;i<types.size();++i)if(typeOf(values[i])!=types[i])fail("BL5006",l,c,"`"+n+"` ఫంక్షన్‌కు `"+std::to_string(i+1)+"` వ పరామితి రకం `"+types[i]+"` కావాలి; `"+typeOf(values[i])+"` వచ్చింది.");
  auto sdlError=[&](const std::string&action){const char*error=SDL_GetError();std::string incident=action;if(error&&*error)incident+=": "+std::string(error);fail("BL9007",l,c,"అంతర్గత లోపం సంభవించింది. దయచేసి ఈ లోప సూచికను నమోదు చేయండి: `"+incident+"`.");};
  auto requireWindow=[&](){if(sdlRuntime.quit||!sdlRuntime.window||!sdlRuntime.renderer)fail("BL6008",l,c,"ఈ విలువను ఈ సందర్భంలో ఉపయోగించలేరు.");};
  if(n=="game_open"){
   auto width=std::get<std::int64_t>(values[0]),height=std::get<std::int64_t>(values[1]);
   if(width<=0||height<=0||width>INT_MAX||height>INT_MAX)fail("BL6008",l,c,"ఈ విలువను ఈ సందర్భంలో ఉపయోగించలేరు.");
   if(validationOnly)return Value{true};
   if(sdlRuntime.quit) {
    sdlDestroyResources();
    sdlRuntime.quit=false;
   }
   if(sdlRuntime.window&&sdlRuntime.renderer)return Value{true};
   if((sdlRuntime.window&&!sdlRuntime.renderer)||(!sdlRuntime.window&&sdlRuntime.renderer))sdlDestroyResources();
   if(!sdlRuntime.initialized){if(!SDL_Init(SDL_INIT_VIDEO))sdlError("SDL_Init");sdlRuntime.initialized=true;}
   sdlRuntime.quit=false;
   sdlRuntime.lastFrameNs=0;
   ++sdlWindowCreateCount;
   sdlRuntime.window=SDL_CreateWindow(std::get<std::string>(values[2]).c_str(),static_cast<int>(width),static_cast<int>(height),0);
   if(!sdlRuntime.window)sdlError("SDL_CreateWindow");
   sdlRuntime.renderer=SDL_CreateRenderer(sdlRuntime.window,nullptr);
   if(!sdlRuntime.renderer)sdlError("SDL_CreateRenderer");
   if(!SDL_SetRenderDrawBlendMode(sdlRuntime.renderer,SDL_BLENDMODE_BLEND))sdlError("SDL_SetRenderDrawBlendMode");
   if(!SDL_SetRenderDrawColor(sdlRuntime.renderer,0,0,0,255))sdlError("SDL_SetRenderDrawColor");
   if(!SDL_RenderClear(sdlRuntime.renderer))sdlError("SDL_RenderClear");
   if(!SDL_RenderPresent(sdlRuntime.renderer))sdlError("SDL_RenderPresent");
   return Value{true};
  }
  if(n=="game_next_frame"){
   if(validationOnly)return Value{true};
   if(!sdlRuntime.window||!sdlRuntime.renderer||sdlRuntime.quit)return Value{false};
   SDL_Event event;
   while(true){
    ++sdlPollEventsCount;
    if(!SDL_PollEvent(&event))break;
    if(event.type==SDL_EVENT_QUIT||event.type==SDL_EVENT_WINDOW_CLOSE_REQUESTED){
     sdlRuntime.quit=true;
     sdlDestroyResources();
    }
   }
   if(sdlRuntime.quit)return Value{false};
   constexpr Uint64 frameIntervalNs=16666667;
   const Uint64 now=SDL_GetTicksNS();
   if(sdlRuntime.lastFrameNs==0){
    sdlRuntime.lastFrameNs=now;
   }else{
    const Uint64 elapsed=now-sdlRuntime.lastFrameNs;
    if(elapsed<frameIntervalNs)SDL_DelayNS(frameIntervalNs-elapsed);
    sdlRuntime.lastFrameNs=SDL_GetTicksNS();
   }
   return Value{true};
  }
  if(n=="key_down"){
   std::string key=std::get<std::string>(values[0]);std::transform(key.begin(),key.end(),key.begin(),[](unsigned char x){return static_cast<char>(std::tolower(x));});
   SDL_Scancode scancode=SDL_SCANCODE_UNKNOWN;
   if(key=="w")scancode=SDL_SCANCODE_W;else if(key=="a")scancode=SDL_SCANCODE_A;else if(key=="s")scancode=SDL_SCANCODE_S;else if(key=="d")scancode=SDL_SCANCODE_D;
   else if(key=="up"||key=="arrow_up")scancode=SDL_SCANCODE_UP;else if(key=="down"||key=="arrow_down")scancode=SDL_SCANCODE_DOWN;
   else if(key=="left"||key=="arrow_left")scancode=SDL_SCANCODE_LEFT;else if(key=="right"||key=="arrow_right")scancode=SDL_SCANCODE_RIGHT;
   else if(key=="escape"||key=="esc")scancode=SDL_SCANCODE_ESCAPE;else fail("BL6008",l,c,"ఈ విలువను ఈ సందర్భంలో ఉపయోగించలేరు.");
   if(validationOnly)return Value{true};
   if(!sdlRuntime.window||!sdlRuntime.renderer||sdlRuntime.quit)return Value{false};
   ++sdlPumpEventsCount;
   SDL_PumpEvents();
   int count=0;const bool*state=SDL_GetKeyboardState(&count);if(!state||scancode<0||scancode>=count)return Value{false};return Value{state[scancode]};
  }
  if(n=="clear"){
   auto color=parseHexColor(std::get<std::string>(values[0]));if(!color)fail("BL6008",l,c,"ఈ విలువను ఈ సందర్భంలో ఉపయోగించలేరు.");if(validationOnly)return Value{Void{}};requireWindow();if(!SDL_SetRenderDrawColor(sdlRuntime.renderer,(*color)[0],(*color)[1],(*color)[2],(*color)[3]))sdlError("SDL_SetRenderDrawColor");if(!SDL_RenderClear(sdlRuntime.renderer))sdlError("SDL_RenderClear");return Value{Void{}};
  }
  if(n=="draw_rect"){
   auto x=std::get<std::int64_t>(values[0]),y=std::get<std::int64_t>(values[1]),w=std::get<std::int64_t>(values[2]),h=std::get<std::int64_t>(values[3]);if(w<0||h<0||x>INT_MAX||x<INT_MIN||y>INT_MAX||y<INT_MIN||w>INT_MAX||h>INT_MAX)fail("BL6008",l,c,"ఈ విలువను ఈ సందర్భంలో ఉపయోగించలేరు.");auto color=parseHexColor(std::get<std::string>(values[4]));if(!color)fail("BL6008",l,c,"ఈ విలువను ఈ సందర్భంలో ఉపయోగించలేరు.");if(validationOnly)return Value{Void{}};requireWindow();if(!SDL_SetRenderDrawColor(sdlRuntime.renderer,(*color)[0],(*color)[1],(*color)[2],(*color)[3]))sdlError("SDL_SetRenderDrawColor");SDL_FRect rect{static_cast<float>(x),static_cast<float>(y),static_cast<float>(w),static_cast<float>(h)};if(!SDL_RenderFillRect(sdlRuntime.renderer,&rect))sdlError("SDL_RenderFillRect");return Value{Void{}};
  }
  if(n=="draw_text"){
   auto x=std::get<std::int64_t>(values[0]),y=std::get<std::int64_t>(values[1]),size=std::get<std::int64_t>(values[3]);if(size<=0||size>INT_MAX||x>INT_MAX||x<INT_MIN||y>INT_MAX||y<INT_MIN)fail("BL6008",l,c,"ఈ విలువను ఈ సందర్భంలో ఉపయోగించలేరు.");auto color=parseHexColor(std::get<std::string>(values[4]));if(!color)fail("BL6008",l,c,"ఈ విలువను ఈ సందర్భంలో ఉపయోగించలేరు.");if(validationOnly)return Value{Void{}};requireWindow();if(!SDL_SetRenderDrawColor(sdlRuntime.renderer,(*color)[0],(*color)[1],(*color)[2],(*color)[3]))sdlError("SDL_SetRenderDrawColor");float oldX=1,oldY=1;if(!SDL_GetRenderScale(sdlRuntime.renderer,&oldX,&oldY))sdlError("SDL_GetRenderScale");float scale=static_cast<float>(size)/SDL_DEBUG_TEXT_FONT_CHARACTER_SIZE;if(!SDL_SetRenderScale(sdlRuntime.renderer,scale,scale))sdlError("SDL_SetRenderScale");bool ok=SDL_RenderDebugText(sdlRuntime.renderer,static_cast<float>(x)/scale,static_cast<float>(y)/scale,std::get<std::string>(values[2]).c_str());if(!SDL_SetRenderScale(sdlRuntime.renderer,oldX,oldY))sdlError("SDL_SetRenderScale");if(!ok)sdlError("SDL_RenderDebugText");return Value{Void{}};
  }
  if(n=="present"){if(validationOnly)return Value{Void{}};requireWindow();if(!SDL_RenderPresent(sdlRuntime.renderer))sdlError("SDL_RenderPresent");return Value{Void{}};}
  fail("BL5005",l,c,"`"+n+"` ఫంక్షన్ నిర్వచించబడలేదు.");
 }
 size_t loopDepth_=0,switchDepth_=0;
};


} // namespace
int main(int argc,char**argv){
 if(argc==2&&std::string(argv[1])=="--version"){std::cout<<"BABU-LANG 1.0\n";return 0;}
 if(argc==2&&std::string(argv[1])=="--help"){std::cout<<"ఉపయోగం:\n  babu run <file.babu>\n  babu check <file.babu>\n  babu --version\n  babu --help\n";return 0;}
 if(argc!=3){std::cerr<<"ఉపయోగం: babu run <file.babu> | babu check <file.babu> | babu --version | babu --help\n";return 64;}
 std::string command=argv[1],path=argv[2];
 if(command!="run"&&command!="check"){std::cerr<<"లోపం[BL9001]: తెలియని కమాండ్ ఎంపిక `"<<command<<"`.\n";return 64;}
 std::ifstream f(path,std::ios::binary);
 if(!f){std::cerr<<"లోపం[BL7001]: ఫైలు `"<<path<<"` తెరవలేకపోయారు.\n";return 74;}
 std::string s;
 try{s=utf8Source(std::string((std::istreambuf_iterator<char>(f)),{}));}
 catch(const Err&e){std::cerr<<"లోపం["<<e.code<<"]: "<<e.what()<<'\n';return 2;}
 try{
  collectKnownFunctions(s);
  FnMap fs;std::vector<Scope> scopes(1);Parser p(s,std::cout,fs,std::move(scopes));
  validationOnly=(command=="check");
  p.run();
  validationOnly=false;
 }catch(const Err&e){
  validationOnly=false;sdlCleanup();
  std::string code=e.code;
  int exitCode=code=="BL9007"?70:code.size()>2&&code.substr(0,2)=="BL"&&code[2]=='9'?64:(code.size()>2&&code[2]=='1'||code.size()>2&&code[2]=='2'||code.size()>2&&code[2]=='3'||code.size()>2&&code[2]=='4'||code.size()>2&&code[2]=='5'?2:1);
  std::cerr<<path<<':'<<e.line<<':'<<e.column<<": లోపం["<<e.code<<"]: "<<e.what()<<'\n';
  return exitCode;
 }catch(const std::exception&e){validationOnly=false;sdlCleanup();std::cerr<<"లోపం[BL9007]: అంతర్గత లోపం సంభవించింది. దయచేసి ఈ లోప సూచికను నమోదు చేయండి: `"<<e.what()<<"`.\n";return 70;}
 sdlCleanup();
 return 0;
}

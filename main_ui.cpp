// main_ui.cpp — FTXUI v6 UI for Adaptive Exam System
#include "ExamManager.h"
#include "ExamSystem.cpp"
#include "ReviewCLL.h"
#include "submission.h"
#include "PracticeManager.h"

#include <ftxui/component/component.hpp>
#include <ftxui/component/component_base.hpp>
#include <ftxui/component/screen_interactive.hpp>
#include <ftxui/dom/elements.hpp>
#include <ftxui/screen/color.hpp>

#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <string>
#include <vector>

using namespace std;
using namespace ftxui;

static Element V(Elements e){ return vbox(e); }
static Element H(Elements e){ return hbox(e); }

// ── Leaderboard ───────────────────────────────────────────────
struct LeaderboardEntry {
    string studentName,studentID; double score; char grade;
    LeaderboardEntry* next=nullptr;
    LeaderboardEntry(const string& n,const string& id,double s,char g):studentName(n),studentID(id),score(s),grade(g){}
};
class Leaderboard {
public:
    LeaderboardEntry* head=nullptr; int count=0;
    Leaderboard(){ loadFromFile(); }
    ~Leaderboard(){ for(auto*c=head;c;){auto*t=c;c=c->next;delete t;} }
    void rawInsert(const string& n,const string& id,double sc,char g){
        auto* node=new LeaderboardEntry(n,id,sc,g);
        if(!head||sc>head->score){node->next=head;head=node;}
        else{auto*c=head;while(c->next&&c->next->score>=sc)c=c->next;node->next=c->next;c->next=node;}
        count++;
    }
    void insertSorted(const string& n,const string& id,double sc,char g){ rawInsert(n,id,sc,g); saveToFile(); }
    void loadFromFile(){
        ifstream f("Leaderboard.txt"); if(!f.is_open()) return;
        string line;
      // REPLACE with:
while(getline(f,line)){
    if(line.empty()) continue;
    size_t p1=line.find('|'),p2=line.find('|',p1+1),p3=line.find('|',p2+1);
    if(p1==string::npos||p2==string::npos||p3==string::npos) continue;
    try {
        string scoreStr = line.substr(p2+1, p3-p2-1);
        if(scoreStr.empty()) continue;
        double sc = stod(scoreStr);
        char g = line[p3+1];
        rawInsert(line.substr(0,p1), line.substr(p1+1,p2-p1-1), sc, g);
    } catch(...) {
        continue; // skip any malformed line silently
    }
}
    }
    void saveToFile() const {
        ofstream f("Leaderboard.txt"); if(!f.is_open()) return;
        for(auto*c=head;c;c=c->next) f<<c->studentName<<"|"<<c->studentID<<"|"<<c->score<<"|"<<c->grade<<"\n";
    }
};

// ── Palette ───────────────────────────────────────────────────
const Color C_ACCENT=Color::RGB(99,179,237);
const Color C_GOLD  =Color::RGB(246,196,60);
const Color C_GREEN =Color::RGB(104,211,145);
const Color C_RED   =Color::RGB(252,129,129);
const Color C_PURPLE=Color::RGB(183,148,244);
const Color C_MUTED =Color::RGB(160,174,192);
const Color C_WHITE =Color::RGB(237,242,247);

Color gradeColor(char g){ switch(g){ case 'A':return C_GOLD; case 'B':return C_GREEN; case 'C':return C_ACCENT; case 'D':return C_PURPLE; default:return C_RED; } }
string scoreFmt(double p){ ostringstream o; o<<fixed<<setprecision(1)<<p<<"%"; return o.str(); }

Element panel(const string& t,Color tc,Element body){ return window(H({text(" "),text(t)|color(tc)|bold,text(" ")}),body); }
Element badge(const string& t,Color bg){ return text(" "+t+" ")|bgcolor(bg)|color(Color::Black)|bold; }

vector<string> wrapText(const string& s,int w){
    vector<string> lines; istringstream iss(s); string word,cur;
    while(iss>>word){ if(!cur.empty()&&(int)(cur.size()+1+word.size())>w){lines.push_back(cur);cur=word;} else{if(!cur.empty())cur+=" ";cur+=word;} }
    if(!cur.empty()) lines.push_back(cur);
    return lines;
}

Element splashScreen(){
    return V({
        text(""),
        text("  ░█████╗░██████╗░░█████╗░██████╗░████████╗██╗██╗░░░██╗███████╗")|color(C_ACCENT),
        text("  ██╔══██╗██╔══██╗██╔══██╗██╔══██╗╚══██╔══╝██║██║░░░██║██╔════╝")|color(C_ACCENT),
        text("  ███████║██║░░██║███████║██████╔╝░░░██║░░░██║╚██╗░██╔╝█████╗░░")|color(C_ACCENT),
        text("  ██╔══██║██║░░██║██╔══██║██╔═══╝░░░░██║░░░██║░╚████╔╝░██╔══╝░░")|color(C_ACCENT),
        text("  ██║░░██║██████╔╝██║░░██║██║░░░░░░░░██║░░░██║░░╚██╔╝░░███████╗")|color(C_ACCENT),
        text("  ╚═╝░░╚═╝╚═════╝░╚═╝░░╚═╝╚═╝░░░░░░░╚═╝░░░╚═╝░░░╚═╝░░░╚══════╝")|color(C_ACCENT),
        text(""),
        H({filler(),text("  ADAPTIVE EXAM SYSTEM  ")|color(C_GOLD)|bold,filler()}),
        H({filler(),text("     NUCES-FAST  ·  CS2001     ")|color(C_MUTED),filler()}),
        text(""),
    });
}

// ── Leaderboard Screen ────────────────────────────────────────
void showLeaderboard(ScreenInteractive& scr,const Leaderboard& lb){
    vector<tuple<int,string,string,double,char>> rows;
    int rank=1;
    for(auto*c=lb.head;c;c=c->next) rows.emplace_back(rank++,c->studentName,c->studentID,c->score,c->grade);
    auto btn=Button("  Back  ",[&]{scr.ExitLoopClosure()();},ButtonOption::Ascii());
    auto rend=Renderer(btn,[&]{
        Elements trows;
        trows.push_back(H({text(" #  ")|color(C_MUTED)|bold,text("  Name                ")|color(C_MUTED)|bold,text("  ID           ")|color(C_MUTED)|bold,text("  Score ")|color(C_MUTED)|bold,text("  Grade")|color(C_MUTED)|bold}));
        trows.push_back(separator());
        if(rows.empty()){ trows.push_back(text("  No entries yet!")|color(C_MUTED)|dim); }
        else{
            for(auto&[r,n,id,sc,g]:rows){
                Color rc=(r==1)?C_GOLD:(r==2)?C_ACCENT:(r==3)?C_GREEN:C_WHITE;
                trows.push_back(H({
                    text(" "+to_string(r)+"  ")|color(rc)|bold|size(WIDTH,EQUAL,5),
                    text("  "+n)|size(WIDTH,EQUAL,24),
                    text("  "+id)|color(C_MUTED)|size(WIDTH,EQUAL,15),
                    text("  "+scoreFmt(sc))|color(C_GREEN)|bold|size(WIDTH,EQUAL,9),
                    text("  "),badge(string(1,g),gradeColor(g)),
                }));
            }
        }
        return V({splashScreen(),panel("  LEADERBOARD",C_GOLD,V(trows)|frame),text(""),H({filler(),btn->Render()|color(C_ACCENT),filler()}),text("")})|color(C_WHITE);
    });
    scr.Loop(rend);
}

// ── Practice Screen ───────────────────────────────────────────
void showPractice(ScreenInteractive& scr,PracticeManager& pm){
    vector<tuple<string,string,char>> allQ;
    for(auto*n=pm.head;n;n=n->next) allQ.emplace_back(n->questionText,n->options,n->correctAnswer);
    string kw=""; int tab=0; bool reveal=false;
    auto kwIn=Input(&kw,"keyword...");
    vector<string> tabLbls={"  Browse  ","  Search  "};
    auto tabTog=Toggle(&tabLbls,&tab);
    auto backBtn=Button("  Back  ",[&]{scr.ExitLoopClosure()();},ButtonOption::Ascii());
    auto revBtn=Button("  Toggle Answers  ",[&]{reveal=!reveal;},ButtonOption::Ascii());
    Components cmps={tabTog,kwIn,backBtn,revBtn};
    auto cont=Container::Vertical(cmps);
    auto rend=Renderer(cont,[&]{
        vector<tuple<string,string,char>> disp;
        if(tab==0){ disp=allQ; }
        else{
            string kl=kw; for(auto&c:kl) if(c>='A'&&c<='Z') c+=32;
            for(auto&[q,o,k]:allQ){ string ql=q; for(auto&c:ql) if(c>='A'&&c<='Z') c+=32; if(kl.empty()||ql.find(kl)!=string::npos) disp.emplace_back(q,o,k); }
        }
        Elements qi;
        for(int i=0;i<(int)disp.size();i++){
            auto&[q,o,k]=disp[i];
            Elements ql; for(auto&l:wrapText(q,66)) ql.push_back(text(l));
            ql.push_back(text(o)|color(C_MUTED));
            if(reveal) ql.push_back(H({text("Answer: ")|color(C_MUTED),badge(string(1,k),C_GREEN)}));
            qi.push_back(V({H({text(to_string(i+1)+". ")|color(C_ACCENT)|bold,V(ql)}),separator()}));
        }
        Element body=qi.empty()?text("  No results.")|color(C_RED):V(qi)|frame|size(HEIGHT,LESS_THAN,20);
        Elements pb={tabTog->Render()|hcenter,separator()};
        if(tab==1) pb.push_back(H({text(" Search: "),kwIn->Render()|flex}));
        pb.push_back(separator()); pb.push_back(body); pb.push_back(separator());
        pb.push_back(H({text("  "+to_string(disp.size())+" question(s)")|color(C_MUTED),filler(),revBtn->Render()|color(reveal?C_GREEN:C_MUTED)}));
        return V({splashScreen(),panel("  PRACTICE QUESTIONS",C_PURPLE,V(pb)),text(""),H({filler(),backBtn->Render()|color(C_ACCENT),filler()}),text("")})|color(C_WHITE);
    });
    scr.Loop(rend);
}

// ── Results Screen ────────────────────────────────────────────
struct ResultData{
    string name,id; int correct,wrong,skippedCount,total; double pct; char grade;
    struct QB{ string qText; char userAns,correctAns; bool ok; };
    vector<QB> breakdown;
};
void showResults(ScreenInteractive& scr,const ResultData& rd){
    auto btn=Button("  Continue  ",[&]{scr.ExitLoopClosure()();},ButtonOption::Ascii());
    auto rend=Renderer(btn,[&]{
        Color gc=gradeColor(rd.grade);
        Elements bd;
        for(int i=0;i<(int)rd.breakdown.size();i++){
            auto&b=rd.breakdown[i];
            Elements ql; for(auto&l:wrapText(b.qText,56)) ql.push_back(text(l)|color(C_WHITE));
            bd.push_back(V({
                H({text(to_string(i+1)+". ")|color(C_MUTED),b.ok?badge("CORRECT",C_GREEN):badge("WRONG",C_RED),text("  Your: ")|color(C_MUTED),text(string(1,b.userAns))|color(b.ok?C_GREEN:C_RED)|bold,text("  Correct: ")|color(C_MUTED),text(string(1,b.correctAns))|color(C_GREEN)|bold}),
                H({text("   "),V(ql)}),separator()
            }));
        }
        string emoji=rd.pct>=90?"Excellent!":rd.pct>=80?"Good job!":rd.pct>=70?"Average":rd.pct>=60?"Needs improvement":"Keep going!";
        return V({splashScreen(),panel("  EXAM RESULTS",C_GOLD,V({
            H({V({text("  Student : "+rd.name)|bold,text("  ID      : "+rd.id)|color(C_MUTED)})|flex,V({H({filler(),text(scoreFmt(rd.pct))|color(gc)|bold,filler()}),H({filler(),badge(string(1,rd.grade),gc),filler()})})}),
            separator(),
            H({V({H({text("  Correct : ")|color(C_MUTED),text(to_string(rd.correct)+"/"+to_string(rd.total))|color(C_GREEN)|bold}),H({text("  Wrong   : ")|color(C_MUTED),text(to_string(rd.wrong)+"/"+to_string(rd.total))|color(C_RED)|bold}),H({text("  Skipped : ")|color(C_MUTED),text(to_string(rd.skippedCount))|color(C_PURPLE)|bold})})|flex,text(emoji)|color(gc)|bold|vcenter}),
            separator(),
            text("  Answer Breakdown")|color(C_ACCENT)|bold,
            V(bd)|frame|size(HEIGHT,LESS_THAN,16),
        })),text(""),H({filler(),btn->Render()|color(C_GOLD),filler()}),text("")})|color(C_WHITE);
    });
    scr.Loop(rend);
}

// ── Quiz Screen ───────────────────────────────────────────────
void startQuizUI(ScreenInteractive& scr,Leaderboard& lb){
    // Student info
    string name,id; bool ready=false;
    auto nIn=Input(&name,"Full name..."); auto iIn=Input(&id,"23K-1234...");
    auto gBtn=Button("  Start Exam  ",[&]{if(!name.empty()&&!id.empty()){ready=true;scr.ExitLoopClosure()();}},ButtonOption::Ascii());
    Components ic={nIn,iIn,gBtn};
    auto iCont=Container::Vertical(ic);
    auto iRend=Renderer(iCont,[&]{
        return V({splashScreen(),H({filler(),panel("  STUDENT INFO",C_ACCENT,V({H({text("  Name : "),nIn->Render()|flex}),separator(),H({text("  ID   : "),iIn->Render()|flex}),separator(),(name.empty()||id.empty())?text("  Fill in both fields")|color(C_RED):text("  Ready!")|color(C_GREEN)}))|size(WIDTH,LESS_THAN,52),filler()}),text(""),H({filler(),gBtn->Render()|color(C_GREEN),filler()}),text("")})|color(C_WHITE);
    });
    scr.Loop(iRend);
    if(!ready) return;

    // Build exam
    ExamManager mgr; AttemptedList attempted; SkippedList skipped;
    mgr.easyNode->parent=mgr.root; mgr.hardNode->parent=mgr.root;
    DifficultyNode* curTier=mgr.root; QuestionNode* curQ=curTier->head;
    const int MAX_Q=15; int done=0;
    string feedback=""; Color feedCol=C_WHITE;

    while(curQ&&done<MAX_Q){
        string qText=curQ->questionText,qOpts=curQ->options;
        bool wasSkipped=skipped.contains(qText);
        char ans='\0'; bool submitted=false,skippedNow=false,navN=false,navP=false,exitNow=false;

        auto mkA=[&](char l,string lb_)->Component{ return Button(lb_,[&,l]{ans=l;submitted=true;scr.ExitLoopClosure()();},ButtonOption::Ascii()); };
        auto aBtn=mkA('A'," A "); auto bBtn=mkA('B'," B "); auto cBtn=mkA('C'," C "); auto dBtn=mkA('D'," D ");
        auto kBtn=Button(" K Skip ",[&]{skippedNow=true;scr.ExitLoopClosure()();},ButtonOption::Ascii());
        auto nBtn=Button(" N > ",  [&]{navN=true;      scr.ExitLoopClosure()();},ButtonOption::Ascii());
        auto pBtn=Button(" < P ",  [&]{navP=true;      scr.ExitLoopClosure()();},ButtonOption::Ascii());
        auto xBtn=Button(" X Exit ",[&]{exitNow=true;  scr.ExitLoopClosure()();},ButtonOption::Ascii());
        Components bc={aBtn,bBtn,cBtn,dBtn,kBtn,nBtn,pBtn,xBtn};
        auto bRow=Container::Horizontal(bc);
        Color lc=(curTier->levelName=="Easy")?C_GREEN:(curTier->levelName=="Hard")?C_RED:C_GOLD;

        auto qRend=Renderer(bRow,[&]{
            string bar="["; for(int i=0;i<MAX_Q;i++) bar+=(i<done?"█":"░"); bar+="] "+to_string(done)+"/"+to_string(MAX_Q);
            Elements ql; for(auto&l:wrapText(qText,64)) ql.push_back(text(l)|bold|color(C_WHITE));
            Elements ol; for(auto&l:wrapText(qOpts,64)) ol.push_back(text("  "+l)|color(C_MUTED));
            Elements pc; if(wasSkipped) pc.push_back(H({badge("PREVIOUSLY SKIPPED",C_PURPLE),text("")}));
            for(auto&e:ql) pc.push_back(e); pc.push_back(separator()); for(auto&e:ol) pc.push_back(e);
            Element feedEl=feedback.empty()?text(""):H({filler(),text(feedback)|color(feedCol)|bold,filler()});
            return V({
                H({panel("Level",lc,text(" "+curTier->levelName+" ")|color(lc)|bold),text("  "),panel("Progress",C_ACCENT,text(" "+bar+" ")|color(C_ACCENT)),text("  "),panel("Skipped",C_PURPLE,text(" "+to_string(skipped.count)+" ")|color(C_PURPLE)|bold)}),
                text(""),panel("  Question",C_ACCENT,V(pc)),text(""),
                H({aBtn->Render()|color(C_GREEN),text(" "),bBtn->Render()|color(C_GREEN),text(" "),cBtn->Render()|color(C_GREEN),text(" "),dBtn->Render()|color(C_GREEN),text("   "),kBtn->Render()|color(C_PURPLE),text(" "),nBtn->Render()|color(C_MUTED),text(" "),pBtn->Render()|color(C_MUTED),text(" "),xBtn->Render()|color(C_RED)})|hcenter,
                text(""),feedEl,text(""),
                H({filler(),text("A/B/C/D=Answer  K=Skip  N/P=Navigate  X=Exit")|color(C_MUTED),filler()}),
            })|color(C_WHITE);
        });
        auto qLoop=CatchEvent(qRend,[&](Event e){
            auto ch=[&](char c)->bool{ return e==Event::Character(c)||e==Event::Character((char)toupper(c)); };
            if(ch('a')){ans='A';submitted=true;scr.ExitLoopClosure()();return true;}
            if(ch('b')){ans='B';submitted=true;scr.ExitLoopClosure()();return true;}
            if(ch('c')){ans='C';submitted=true;scr.ExitLoopClosure()();return true;}
            if(ch('d')){ans='D';submitted=true;scr.ExitLoopClosure()();return true;}
            if(ch('k')){skippedNow=true;scr.ExitLoopClosure()();return true;}
            if(ch('n')){navN=true;scr.ExitLoopClosure()();return true;}
            if(ch('p')){navP=true;scr.ExitLoopClosure()();return true;}
            if(ch('x')||e==Event::Escape){exitNow=true;scr.ExitLoopClosure()();return true;}
            return false;
        });
        scr.Loop(qLoop);
        if(exitNow) break;
        if(submitted){
            bool correct=(ans==curQ->correctAnswer);
            feedback=correct?"  Correct!":"  Wrong!  Correct: "+string(1,curQ->correctAnswer); feedCol=correct?C_GREEN:C_RED;
            attempted.record(curQ,ans); done++;
            DifficultyNode* nxt=getNextTier(curTier,correct); bool changed=(nxt!=curTier); curTier=nxt;
            if(curQ->next) curQ=curQ->next; else curQ=curTier->head; if(changed) curQ=curTier->head;
        } else if(skippedNow){
            if(attempted.total<2){ feedback="  Answer at least 2 questions before skipping!"; feedCol=C_RED; }
            else {
                QuestionNode* ns=curQ; QuestionNode* sh=curTier->head;
                if(curQ->next) curQ=curQ->next; else if(curQ->prev) curQ=curQ->prev; else curQ=nullptr;
                unlinkFromExam(sh,ns); curTier->head=sh; skipped.add(ns); done++;
                feedback="  Skipped — answer in Review Mode"; feedCol=C_PURPLE;
            }
        } else if(navN){ if(curQ->next) curQ=curQ->next; feedback=""; }
        else if(navP){ if(curQ->prev) curQ=curQ->prev; feedback=""; }
    }

    // Review skipped
    while(!skipped.isEmpty()){
        QuestionNode* rq=skipped.getNext(); if(!rq) break;
        char rAns='\0'; bool rSub=false,rStop=false;
        auto mkR=[&](char l,string lb_)->Component{ return Button(lb_,[&,l]{rAns=l;rSub=true;scr.ExitLoopClosure()();},ButtonOption::Ascii()); };
        auto ra=mkR('A'," A "); auto rb=mkR('B'," B "); auto rc=mkR('C'," C "); auto rd=mkR('D'," D ");
        auto rs=Button(" Submit Exam ",[&]{rStop=true;scr.ExitLoopClosure()();},ButtonOption::Ascii());
        Components rc2={ra,rb,rc,rd,rs};
        auto rCont=Container::Horizontal(rc2);
        auto rRend=Renderer(rCont,[&]{
            Elements ql; for(auto&l:wrapText(rq->questionText,64)) ql.push_back(text(l)|bold|color(C_WHITE));
            Elements ol; for(auto&l:wrapText(rq->options,64)) ol.push_back(text("  "+l)|color(C_MUTED));
            Elements pb; for(auto&e:ql) pb.push_back(e); pb.push_back(separator()); for(auto&e:ol) pb.push_back(e);
            return V({splashScreen(),H({badge("REVIEW MODE",C_PURPLE),text("  "+to_string(skipped.count)+" skipped remaining")|color(C_MUTED)}),text(""),panel("  Skipped Question",C_PURPLE,V(pb)),text(""),H({ra->Render()|color(C_GREEN),text(" "),rb->Render()|color(C_GREEN),text(" "),rc->Render()|color(C_GREEN),text(" "),rd->Render()|color(C_GREEN),text("   "),rs->Render()|color(C_RED)})|hcenter,text("")})|color(C_WHITE);
        });
        auto rLoop=CatchEvent(rRend,[&](Event e){
            auto ch=[&](char c)->bool{ return e==Event::Character(c)||e==Event::Character((char)toupper(c)); };
            if(ch('a')){rAns='A';rSub=true;scr.ExitLoopClosure()();return true;}
            if(ch('b')){rAns='B';rSub=true;scr.ExitLoopClosure()();return true;}
            if(ch('c')){rAns='C';rSub=true;scr.ExitLoopClosure()();return true;}
            if(ch('d')){rAns='D';rSub=true;scr.ExitLoopClosure()();return true;}
            if(ch('s')||e==Event::Escape){rStop=true;scr.ExitLoopClosure()();return true;}
            return false;
        });
        scr.Loop(rLoop);
        if(rStop) break;
        if(rSub){ skipped.remove(rq->questionText); attempted.record(rq,rAns); }
    }

    // Grade
    int correct=0; AttemptedNode* cur=attempted.head;
    if(cur){ do{ if(cur->answer==cur->qPtr->correctAnswer) correct++; cur=cur->next; }while(cur!=attempted.head); }
    double pct=(double)correct/MAX_Q*100.0;
    char g=pct>=90?'A':pct>=80?'B':pct>=70?'C':pct>=60?'D':'F';
    lb.insertSorted(name,id,pct,g);
    ResultData rd; rd.name=name; rd.id=id; rd.correct=correct; rd.wrong=MAX_Q-correct; rd.skippedCount=skipped.count; rd.total=MAX_Q; rd.pct=pct; rd.grade=g;
    AttemptedNode* bc=attempted.head;
    if(bc){ do{ ResultData::QB b; b.qText=bc->qPtr->questionText; b.userAns=bc->answer; b.correctAns=bc->qPtr->correctAnswer; b.ok=(b.userAns==b.correctAns); rd.breakdown.push_back(b); bc=bc->next; }while(bc!=attempted.head); }
    showResults(scr,rd);
}

// ── Main Menu ─────────────────────────────────────────────────
int main(){
    auto scr=ScreenInteractive::Fullscreen();
    PracticeManager practice; Leaderboard lb;
    while(true){
        int sel=0; bool quit=false;
        vector<string> items={"   Start Exam   ","   Leaderboard  ","   Practice     ","   Exit         "};
        auto menu=Menu(&items,&sel,MenuOption::Vertical());
        auto rend=Renderer(menu,[&]{
            return V({splashScreen(),H({filler(),panel("  MAIN MENU",C_ACCENT,V({text(""),menu->Render()|size(WIDTH,EQUAL,22),text(""),separator(),text("  Arrow keys + Enter")|color(C_MUTED)|hcenter,text("")}))|size(WIDTH,EQUAL,28),filler()}),text(""),H({filler(),text("NUCES-FAST  ·  CS2001  ·  Adaptive Exam System")|color(C_MUTED),filler()}),text("")})|color(C_WHITE);
        });
        bool chosen=false;
        auto loop=CatchEvent(rend,[&](Event e){
            if(e==Event::Return){ chosen=true; scr.ExitLoopClosure()(); return true; }
            if(e==Event::Character('q')||e==Event::Escape){ quit=true; scr.ExitLoopClosure()(); return true; }
            return false;
        });
        scr.Loop(loop);
        if(quit) break;
        if(chosen){
            if(sel==0) startQuizUI(scr,lb);
            else if(sel==1) showLeaderboard(scr,lb);
            else if(sel==2) showPractice(scr,practice);
            else break;
        }
    }
    return 0;
}
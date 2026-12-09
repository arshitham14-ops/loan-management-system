/* Loan Management System - PPS Hackathon A.Y. 2026-27
   C language: structures, arrays, functions and file handling.
   Compile: gcc main.c -o loan.exe -lm
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>
#define MAX_MEMBERS 200
#define MAX_LOANS 300
#define NAME_LEN 80
#define PHONE_LEN 24
#define MF "members.txt"
#define LF "loans.txt"
#define PENALTY_RATE 0.02
#define FORECLOSURE_RATE 0.01

typedef struct { int id; char name[NAME_LEN], phone[PHONE_LEN]; } Member;
typedef struct {
    int id, memberId, months, startYM, paidInstallments, active;
    double principal, annualRate, emi, balance, partialPayment, totalPaid;
} Loan;
Member members[MAX_MEMBERS]; Loan loans[MAX_LOANS];
int memberCount=0, loanCount=0, nextMemberId=1, nextLoanId=1;

void trim(char *s){ s[strcspn(s,"\r\n")]=0; }
void input(const char *p,char *s,size_t n){ printf("%s",p); if(!fgets(s,(int)n,stdin)) s[0]=0; trim(s); }
int getInt(const char *p,int lo,int hi){ char s[100],x; int v; for(;;){input(p,s,sizeof s); if(sscanf(s,"%d %c",&v,&x)==1&&v>=lo&&v<=hi)return v; puts("Invalid number. Try again.");} }
double getDouble(const char *p,double lo,double hi){ char s[100],x; double v; for(;;){input(p,s,sizeof s); if(sscanf(s,"%lf %c",&v,&x)==1&&v>=lo&&v<=hi)return v; puts("Invalid amount/rate. Try again.");} }
int nowYM(void){ time_t t=time(NULL); struct tm *d=localtime(&t); return (d->tm_year+1900)*100+d->tm_mon+1; }
int mIndex(int ym){return (ym/100)*12+(ym%100)-1;}
int addMonths(int ym,int n){int x=mIndex(ym)+n;return (x/12)*100+x%12+1;}
void printYM(int ym){printf("%04d-%02d",ym/100,ym%100);}
double calcEMI(double p,double annual,int n){double r=annual/1200.0;if(n<=0)return 0;if(fabs(r)<1e-10)return p/n;double f=pow(1+r,n);return p*r*f/(f-1);}
int memberIndex(int id){for(int i=0;i<memberCount;i++)if(members[i].id==id)return i;return -1;}
int loanIndex(int id){for(int i=0;i<loanCount;i++)if(loans[i].id==id)return i;return -1;}
void save(void){FILE *f=fopen(MF,"w");if(!f){printf("Cannot write %s\n",MF);return;}for(int i=0;i<memberCount;i++)fprintf(f,"%d|%s|%s\n",members[i].id,members[i].name,members[i].phone);fclose(f);
f=fopen(LF,"w");if(!f){printf("Cannot write %s\n",LF);return;}for(int i=0;i<loanCount;i++){Loan *l=&loans[i];fprintf(f,"%d|%d|%d|%d|%d|%d|%.2f|%.4f|%.2f|%.2f|%.2f|%.2f\n",l->id,l->memberId,l->months,l->startYM,l->paidInstallments,l->active,l->principal,l->annualRate,l->emi,l->balance,l->partialPayment,l->totalPaid);}fclose(f);}
void load(void){char s[400];FILE *f=fopen(MF,"r");if(f){while(fgets(s,sizeof s,f)&&memberCount<MAX_MEMBERS){Member m;trim(s);if(sscanf(s,"%d|%79[^|]|%23[^\n]",&m.id,m.name,m.phone)==3){members[memberCount++]=m;if(m.id>=nextMemberId)nextMemberId=m.id+1;}}fclose(f);}
f=fopen(LF,"r");if(f){while(fgets(s,sizeof s,f)&&loanCount<MAX_LOANS){Loan l;trim(s);if(sscanf(s,"%d|%d|%d|%d|%d|%d|%lf|%lf|%lf|%lf|%lf|%lf",&l.id,&l.memberId,&l.months,&l.startYM,&l.paidInstallments,&l.active,&l.principal,&l.annualRate,&l.emi,&l.balance,&l.partialPayment,&l.totalPaid)==12){loans[loanCount++]=l;if(l.id>=nextLoanId)nextLoanId=l.id+1;}}fclose(f);}}
void listMembers(void){puts("\nMEMBERS");printf("%-8s %-28s %-20s\n","ID","NAME","PHONE");puts("------------------------------------------------------------");for(int i=0;i<memberCount;i++)printf("%-8d %-28.28s %-20s\n",members[i].id,members[i].name,members[i].phone);if(!memberCount)puts("No members yet.");}
void addMember(void){if(memberCount>=MAX_MEMBERS){puts("Member limit reached.");return;}Member m;m.id=nextMemberId++;do{input("Member name: ",m.name,sizeof m.name);if(!*m.name||strchr(m.name,'|'))puts("Name must not be empty or contain |.");}while(!*m.name||strchr(m.name,'|'));do{input("Phone: ",m.phone,sizeof m.phone);if(!*m.phone||strchr(m.phone,'|'))puts("Phone must not be empty or contain |.");}while(!*m.phone||strchr(m.phone,'|'));members[memberCount++]=m;save();printf("Member added. ID = %d\n",m.id);}
void sanctionLoan(void){if(loanCount>=MAX_LOANS){puts("Loan limit reached.");return;}if(!memberCount){puts("Add a member first.");return;}listMembers();int mid=getInt("Member ID: ",1,1000000);if(memberIndex(mid)<0){puts("Member not found.");return;}Loan l={0};l.id=nextLoanId++;l.memberId=mid;l.principal=getDouble("Loan amount: ",1,1000000000);l.annualRate=getDouble("Annual interest rate (%): ",0,100);l.months=getInt("Duration in months: ",1,600);l.emi=calcEMI(l.principal,l.annualRate,l.months);l.balance=l.principal;l.startYM=nowYM();l.active=1;loans[loanCount++]=l;save();printf("Loan sanctioned. Loan ID: %d | EMI: %.2f | First due: ",l.id,l.emi);printYM(addMonths(l.startYM,1));puts("");}
void schedule(void){int id=getInt("Loan ID: ",1,1000000),ix=loanIndex(id);if(ix<0){puts("Loan not found.");return;}Loan *l=&loans[ix];double bal=l->principal,r=l->annualRate/1200.0;printf("\nREPAYMENT SCHEDULE - LOAN %d\n",id);printf("%-6s %-10s %14s %14s %14s %-10s\n","No.","Due month","EMI","Interest","Principal","Status");puts("------------------------------------------------------------------------");for(int k=1;k<=l->months;k++){double interest=bal*r,emi=l->emi,pr=emi-interest;if(k==l->months||pr>bal){pr=bal;emi=pr+interest;}printf("%-6d ",k);printYM(addMonths(l->startYM,k));printf(" %14.2f %14.2f %14.2f %-10s\n",emi,interest,pr,k<=l->paidInstallments?"PAID":"Pending");bal-=pr;if(bal<0.005)bal=0;}printf("Outstanding principal: %.2f | Paid installments: %d/%d\n",l->balance,l->paidInstallments,l->months);if(l->partialPayment>0)printf("Partial amount carried: %.2f\n",l->partialPayment);}
void recordPayment(void){int id=getInt("Loan ID: ",1,1000000),ix=loanIndex(id);if(ix<0||!loans[ix].active){puts("Active loan not found.");return;}Loan *l=&loans[ix];printf("EMI: %.2f | Balance: %.2f\n",l->emi,l->balance);double amount=getDouble("Payment amount: ",0.01,1000000000);if(amount>l->balance+2*l->emi){puts("Amount is unusually high; payment cancelled.");return;}l->totalPaid+=amount;l->partialPayment+=amount;double r=l->annualRate/1200.0;while(l->partialPayment+1e-6>=l->emi&&l->paidInstallments<l->months&&l->balance>0.005){double interest=l->balance*r,principalPart=l->emi-interest;if(principalPart>l->balance)principalPart=l->balance;if(principalPart<0)principalPart=0;l->balance-=principalPart;l->partialPayment-=l->emi;l->paidInstallments++;if(l->balance<0.005)l->balance=0;}if(l->paidInstallments>=l->months||l->balance<=0.005){l->balance=0;l->active=0;l->partialPayment=0;}save();printf("Payment saved. Total paid: %.2f | Balance: %.2f | Installments: %d/%d\n",l->totalPaid,l->balance,l->paidInstallments,l->months);if(l->partialPayment>0)printf("Partial amount toward next EMI: %.2f\n",l->partialPayment);}
int overdue(const Loan *l){if(!l->active)return 0;int d=mIndex(nowYM())-mIndex(l->startYM)-l->paidInstallments,remaining=l->months-l->paidInstallments;if(d<0)d=0;if(d>remaining)d=remaining;return d;}
void defaulters(void){int found=0;puts("\nDEFAULTER REPORT");printf("%-9s %-10s %-13s %-14s %-14s\n","LOAN ID","MEMBER ID","OVERDUE MONTHS","EMI","PENALTY");puts("--------------------------------------------------------------------------");for(int i=0;i<loanCount;i++){Loan *l=&loans[i];int d=overdue(l);if(l->active&&d>0){printf("%-9d %-10d %-13d %-14.2f %-14.2f\n",l->id,l->memberId,d,l->emi,d*l->emi*PENALTY_RATE);found=1;}}if(!found)puts("No overdue active loans found.");printf("Penalty shown separately: %.0f%% of EMI per overdue month (demo assumption).\n",PENALTY_RATE*100);}
void statement(void){int id=getInt("Member ID: ",1,1000000),ix=memberIndex(id);if(ix<0){puts("Member not found.");return;}Member *m=&members[ix];double paid=0,balance=0;int found=0;puts("\n======================= MEMBER STATEMENT =======================");printf("Member ID: %d\nName: %s\nPhone: %s\n",m->id,m->name,m->phone);puts("----------------------------------------------------------------");printf("%-8s %-12s %-10s %-12s %-12s\n","Loan ID","Amount","Rate %","EMI","Balance");puts("----------------------------------------------------------------");for(int i=0;i<loanCount;i++){Loan *l=&loans[i];if(l->memberId==id){printf("%-8d %-12.2f %-10.2f %-12.2f %-12.2f\n",l->id,l->principal,l->annualRate,l->emi,l->balance);printf("  Term: %d months | Paid installments: %d | Total paid: %.2f\n",l->months,l->paidInstallments,l->totalPaid);paid+=l->totalPaid;balance+=l->balance;found=1;}}if(!found)puts("No loans for this member.");puts("----------------------------------------------------------------");printf("Total paid: %.2f\nTotal outstanding: %.2f\n",paid,balance);puts("================================================================");}
void foreclosure(void){int id=getInt("Loan ID: ",1,1000000),ix=loanIndex(id);if(ix<0||!loans[ix].active){puts("Active loan not found.");return;}Loan *l=&loans[ix];double fee=l->balance*FORECLOSURE_RATE;puts("\nFORECLOSURE ESTIMATE");printf("Outstanding principal: %.2f\nProcessing charge (%.0f%%): %.2f\nEstimated total: %.2f\n",l->balance,FORECLOSURE_RATE*100,fee,l->balance+fee);puts("Educational estimate only; actual lender charges may differ.");}
void menu(void){puts("\n============================================================");puts("                 LOAN MANAGEMENT SYSTEM");puts("                  PPS HACKATHON 2026-27");puts("============================================================");puts("1. Add member\n2. List members\n3. Sanction loan\n4. EMI repayment schedule\n5. Record payment\n6. List defaulters\n7. Member statement\n8. Foreclosure estimate\n0. Save and exit");puts("============================================================");}
int main(void){load();puts("Loan Management System started.");for(;;){menu();switch(getInt("Enter choice: ",0,8)){case 1:addMember();break;case 2:listMembers();break;case 3:sanctionLoan();break;case 4:schedule();break;case 5:recordPayment();break;case 6:defaulters();break;case 7:statement();break;case 8:foreclosure();break;case 0:save();puts("Data saved. Goodbye!");return 0;}}}

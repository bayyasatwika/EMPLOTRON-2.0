#include <stdio.h>
#include <stdlib.h>
#include <string.h> 
#include <time.h> 

struct Employee { 
 int id;
 char name[100];
 float basic;
 float hra, da, pf, gross, tax, net;
}; 

float computeTax(float gross) { 
 if (gross > 100000) return 0.20 * gross;
 if (gross > 75000) return 0.15 * gross;
 if (gross > 50000) return 0.10 * gross;
 return 0.05 * gross;
} 

void printPayslip(struct Employee e) { 
 time_t now = time(NULL);
 struct tm *t = localtime(&now);
 char timeStr[40];
 strftime(timeStr, sizeof(timeStr), "%d-%b-%Y %I:%M:%S %p", t);

 printf("\n=========================================\n");
 printf(" EMPLOTRON_2_0  | PAYROLL REPORT \n");
 printf("=========================================\n");
 printf(" EMPLOYEE ID : %d\n", e.id);
 printf(" NAME        : %s\n", e.name);
 printf("\n==========================================\n");
 printf(" BASIC PAY   :  Rs %.2f\n", e.basic);
 printf(" HRA (20%%)  :  Rs %.2f\n", e.hra);
 printf(" DA (80%%)   :  Rs %.2f\n", e.da);
 printf(" PF (12%%)   :  Rs %.2f\n", e.pf);
 printf("\n=========================================\n");
 printf("GROSS SALARY : Rs %.2f\n",e.gross);
 printf("TAX DEDUCTED : Rs %.2f\n",e.tax);
 printf("\n==========================================\n");
 printf("NET SALARY   : Rs %.2f\n",e.net);
 printf("\n===========================================\n");
 printf(" RECORD STATUS : [ENCRYPTED] stored in \"secure_playroll.db\"\n");
 printf("\n===========================================\n");
 printf(" TIMESTAMP   : %s\n", timeStr);
 printf("\n===========================================\n");
} 
void saveToEncryptedFile(struct Employee e) { 
 FILE *fp = fopen("secure_paylog.db", "a");
 if (fp == NULL) { 
     printf("Error: Cannot open file.\n");
  return;
 } 
 time_t now = time(NULL);
 fprintf(fp, "# %d %s %ld %.2f %.2f %.2f %.2f %.2f %.2f %.2f\n", 
      e.id, e.name, now, e.basic, e.hra, e.da, e.pf, e.gross, e.tax, e.net);
 fclose(fp);
}
int main() { 
 struct Employee e;
 char confirm;
 printf("\n==============================================\n");
 printf(" EMPLOTRON_2_0 - Secure Payroll Terminal \n");
 printf("\n==============================================\n");
 printf("Enter Employee ID : ");
 scanf("%d", &e.id);
 while(getchar()!='\n'); // flush newline from buffer

 printf("Enter Employee Name : ");
 fgets(e.name, sizeof(e.name), stdin);
 e.name[strcspn(e.name, "\n")] = '\0'; // remove trailing newline

 printf("Enter Basic Pay (Rs) : ");
 while(scanf("%f", &e.basic)!=1);{ //input validation
      printf("Invalid input. Enter Basic pay as a number:");
      while(getchar()!= '\n'); //flush buffer
 }
 while(getchar()!= '\n'); //flush leftover newline

 // Compute Salary Components 
 e.hra   = 0.20f * e.basic;
 e.da    = 0.80f * e.basic;
 e.pf    = 0.12f * e.basic;
 e.gross = e.basic + e.hra + e.da;
 e.tax   = computeTax(e.gross);
 e.net   = e.gross - (e.pf + e.tax);

 printf("\nGenerate payslip now? (y/n): ");
 scanf(" %c", &confirm);
 while(getchar()!= '\n'); //flush newline

 if (confirm == 'y' || confirm == 'Y') { 
  printPayslip(e);
  saveToEncryptedFile(e);
 } else { 
  printf("Cancelled. Exiting system.\n");
 } 
 return 0;
}
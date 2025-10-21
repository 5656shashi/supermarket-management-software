#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
char a[150][6][25];
void ref(int i)
{  int x;
   FILE *fp;
   fp=fopen("C:\\Users\\5656s\\OneDrive\\Desktop\\itoa.txt","w");
   for(x=0;x<i;x++)
   {
       fprintf(fp,"%-15.25s%-10.8s%-10.8s%-10.8s%-10.8s%-10.8s\n",a[x][0],a[x][1],a[x][2],a[x][3],a[x][4],a[x][5]);
   }
   fclose(fp);
}
void ite(int*i)
{
 FILE *fp;
 char ch; 
 int x;
 fp=fopen("C:\\Users\\5656s\\OneDrive\\Desktop\\itoa.txt","r");
 while(!feof(fp)) 
 {
  ch=fgetc(fp);
  if(ch=='\n') 
    (*i)++;
 }
 fclose(fp);
 fp=fopen("C:\\Users\\5656s\\OneDrive\\Desktop\\itoa.txt","r");
 for(x=0;x<*i;x++)
 {
  fscanf(fp,"%s%s%s%s%s%s",a[x][0],a[x][1],a[x][2],a[x][3],a[x][4],a[x][5]);
 }
 fclose(fp);
}
void change(int i)
{
    char c[25],c1[25];int x,j;
    printf("ENTER ITEM NAME AND\n");
    scanf("%s",&c);
    printf("1 FOR MRP\n2 FOR RATE\n3 FOR STOCK\n4 FOR EXP DATE\n5 FOR RACK\n");
    scanf("%d",&j);
    printf("NEW=:");
    scanf("%s",&c1);
    for(x=0;x<i;x++)
    {
        if(strcmp(c,a[x][0])==0)
        {
         strcpy(a[x][j],c1);
        }
    }
}
void add(int* i)
{ int j,x=0;
  while(x==0)
  { printf("ENTER IN THIS ORDER(NAME,MRP,RATE,STOCK,EXPDATE,RACK)\n");
      for(j=0;j<6;j++)
      { scanf("%s",a[*i][j]);}
    printf("PRESS 0 TO ADD ITEM,ANY OTHER num TO STOP:");
    scanf(" %d",&x);
    (*i)++;
  }
}
void stock(int i)
{   int x,j;
    printf("ITEM NAME      MRP       RATE      STOCK     EXPD      RACK \n");
    for(x=0;x<i;x++)              
    {for(j=0;j<6;j++)          
		{if(j==0)
		    printf("%-15.25s",a[x][j]);
		 else
		    printf("%-10.8s",a[x][j]);
		}
		printf("\n");
    }
}
void isf(int i)
{    
    char c[25];int x;
     printf("ENTER ITEM NAME:");
     scanf("%s",&c);
     for(x=0;x<i;x++)
     {   
        if(strcmp(c,a[x][0])==0)
           {printf("ITEM NAME      MRP       RATE      STOCK     EXPD      RACK \n");
           printf("%-15.25s%-10.8s%-10.8s%-10.8s%-10.8s%-10.8s\n",a[x][0],a[x][1],a[x][2],a[x][3],a[x][4],a[x][5]);}
     }
}
void calDis(float totalAmount, float *discount) 
{
    if (totalAmount >= 5000)
    {
        *discount = totalAmount * 0.13;  
    } else if (totalAmount >= 3000) {
        *discount = totalAmount * 0.11;  
    } else if (totalAmount >= 2000) {
        *discount = totalAmount * 0.09;  
    } else if (totalAmount >= 1000) {
        *discount = totalAmount * 0.07;  
    } else if (totalAmount >= 500) {
        *discount = totalAmount * 0.05;  
    } else {
        *discount = 0.0;  
    }
}
void bill(int i)
{
   char c[25];FILE*fp=NULL;fp=fopen("bills.txt","w");
   int j,x=0,k,rate,sto,t;
   float billamt=0,amt,dis,tbill,gstb;
   time_t c1=time(NULL);
   char d[12];
   strftime(d,20,"%Y-%m-%d",localtime(&c1));
   fprintf(fp,"---------------------WELCOME---------%s--\n",d);
   fprintf(fp,"----------------A TO Z SUPERMARKET---------------\n");
   fprintf(fp,"-------------------------------------------------\n");
   fprintf(fp,"ITEM NAME        QTY    MRP    RATE   AMT\n");
   fprintf(fp,"-------------------------------------------------\n");
   while(x==0)
   {
       t=1;
       printf("ENTER ITEM NAME AND QUANTITY\n");
       scanf("%s %d",&c,&j);
       for(k=0;k<i;k++)
        {
         if(strcmp(c,a[k][0])==0)
            {  
               t=0;
               sscanf(a[k][2],"%d",&rate);
               sscanf(a[k][3],"%d",&sto);
               sto-=j;
               sprintf(a[k][3],"%d",sto);
               amt=j*rate;
               billamt+=amt;
               fprintf(fp,"%-15.25s  %-5d  %-5.5s  %-5d  %-10.2f\n",c,j,a[k][1],rate,amt);
            }
	else
	{
		printf("%s not found",c);
        }
}
	if(t==1)
	{
		printf(" The item was not found \n");
	}
	printf("ENTER 0 TO CONTINUE,ANY OTHER NO TO STOP\n");scanf("%d",&x);
   }
   calDis(billamt,&dis);
   billamt-=dis;
   gstb=(billamt*5/100);
   tbill=billamt+gstb;
   fprintf(fp,"-------------------------------------------------\n");
   fprintf(fp,"TOTAL=%22.2f\n",billamt);
   fprintf(fp,"GST  =%22.2f\n",gstb);
   fprintf(fp,"-------------------------------------------------\n");
   fprintf(fp,"BILL =%22.2f\n",tbill);
   fprintf(fp,"-------------------------------------------------\n");
   fprintf(fp,"YOUR SAVINGS:%16.2f\n",dis);
   fprintf(fp,"-------------------------------------------------\n");
   fprintf(fp,"------------THANKYOU PLS VISIT AGAIN-------------\n");
   fclose(fp);
   ref(i);
}
int main()
{ int i,j;
  i=0;
  char a[150][6][25],b[3];
  ite(&i);
  while(i>=0)
  {
   ref(i);  
   printf("TO ADD ITEMS ENTER (ADD)\n");
   printf("TO DISPLAY FULL STOCK DETAILS ENTER(FSD)\n");
   printf("TO DISPLAY ITEM INFO ENTER(IIO)\n");
   printf("TO CALC BILL ENTER(BIL)\n");
   printf("TO CHANGE INFO ENTER(CIF)\n");
   scanf("%s",&b);
   if(strcmp(b,"ADD")==0)
     add(&i);
   else if(strcmp(b,"FSD")==0)
     stock(i);
   else if(strcmp(b,"IIO")==0)
     isf(i);
   else if(strcmp(b,"BIL")==0)
     bill(i);
   else if(strcmp(b,"CIF")==0)
     change(i);
  }
   return 0;
}
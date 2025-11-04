#include <stdio.h>
#include <math.h>
#include <string.h>
#include <stdbool.h>
#include <limits.h>
#include <stdlib.h>
#include <stdint.h>

char *DATA_TYPES[]={"char","int","long","double"};


//Universal Functions.
/*************************************** */
//Function borrowed from list.c coursework. 
void assert(int line, bool b) {
  if (b) return;
  printf("The test on line %d fails \n",line);
  exit(1);
}
//*****************************************/
long charStringToInt(int n, char a[]){  //Converts a string to a number to be displayed later.
    //Checks if a number is larger than what can fit in long type without overflowing.
    char longMax[30];
    char longMin[30];
    sprintf(longMax,"%ld",LONG_MAX);
    sprintf(longMin,"%ld",LONG_MIN);
    long returnValue=0;
    long tenPower=1;
    if ((n>19 && a[0]!='-') || (a[0]=='-' && n>20)){
        returnValue=LONG_MAX;
    } 
    else if ((n==19 && a[0]!='-') || (a[0]=='-' && n==20)){
        if (a[0]=='-'){
            if (strcmp(longMin,a)<0) returnValue=LONG_MIN;

        } else{

            if (strcmp(longMax,a)<0) returnValue=LONG_MAX;

        }

    }

///*******************************************************88 */    
   

   if (n>1 && a[0]=='0') return (LONG_MIN);
   if (n>2 && a[0]=='-' && a[1]=='0') return (LONG_MIN);

   for (int count=n-1;count>=0;count--){
    if (a[count]=='-'){
        returnValue=returnValue*-1;
    }else if ((a[count]-'0')<=9 && (a[count]-'0')>=0) {
    returnValue=returnValue+((a[count]-'0')*tenPower);
    tenPower=tenPower*10;
    }else{

        return LONG_MIN;
    }
   }
   
   return returnValue; //Returns the integer if it can be represented as such, else it returns an invalid char number. 
}

char rList[500];  //Error testing occurs here. While an item is being added here, simultaneously; it is printed on the screen.
void RecursiveVision(long theNumber,char theList[],int remainingNibbles,int listPosition){
    long NumberCopy=theNumber;
    long toDivide=1;
    long anUpperBound=1;
    long toIterate=(4*(remainingNibbles+1))-1;
    for (int i=0;i<toIterate;i++){  //Allows two's-complement from any nibble.
        anUpperBound=anUpperBound*2;  
    }

    for (int m=0;m<remainingNibbles;m++){
        toDivide=toDivide*16;    
    }
    if (theNumber<0){
        theNumber=anUpperBound+theNumber; 
    }
    if (remainingNibbles==0){ //Not going to be a negative number, these are the final bits.
    int power=8;
    long toRepresent=theNumber;
    for (int a=listPosition;a<(listPosition+4);a++){
        if ((toRepresent-power)>=0){
            theList[a]='1';
            toRepresent=toRepresent-power;
            } else theList[a]='0';
            power=power/2;
            if (a==(listPosition+3)){
                theList[a+1]='\0';
            }
        }
    }else{
       int power=8;


        long toRepresent=theNumber/toDivide;
        for (int a=listPosition;a<(listPosition+4);a++){
            if ((toRepresent-power)>=0){
                theList[a]='1';
                toRepresent=toRepresent-power;
            } else theList[a]='0';
            power=power/2;
            if (a==(listPosition+3)){
                theList[a+1]=' ';
            }
    }
    
    RecursiveVision((theNumber%toDivide),theList,(remainingNibbles-1),listPosition+5);

    }
    if (NumberCopy<0) theList[0]='1';
}



void visualiseChar(int n,char inputList[n],char rList[]){
    long theNumber=charStringToInt(n,inputList);
    
    if (theNumber>CHAR_MAX || theNumber<CHAR_MIN){
        sprintf(rList,"Input error.");        
    }else{    //Number validated.
        RecursiveVision(theNumber,rList,1,0);
    }
    
}
void visualiseInt(int n,char inputList[n],char rList[]){
    long theNumber=charStringToInt(n,inputList);
    if (theNumber>(long)INT_MAX || theNumber<(long)INT_MIN){
        sprintf(rList,"Input error.");        
    }else{    //Number validated.
        RecursiveVision(theNumber,rList,7,0);
    }
    
}

void visualiseLong(int n,char inputList[n],char rList[]){
    long theNumber;
    char longMax[30];
    char longMin[30];
    sprintf(longMax,"%ld",LONG_MAX);
    sprintf(longMin,"%ld",LONG_MIN);
    if ((n>19 && inputList[0]!='-') || (inputList[0]=='-' && n>20)){
        sprintf(rList,"Input error.");
    } 
    else if ((n==19 && inputList[0]!='-') || (inputList[0]=='-' && n==20)){
        if (inputList[0]=='-'){
            if (strcmp(longMin,inputList)<0) sprintf(rList,"Input error.");
            else{
                theNumber=charStringToInt(n,inputList);
                RecursiveVision(theNumber,rList,15,0);
            } 
        } else{

            if (strcmp(longMax,inputList)<0) sprintf(rList,"Input error.");
            else {
                theNumber=charStringToInt(n,inputList);
                RecursiveVision(theNumber,rList,15,0);
            } 
        }

    }
    else{
        long theNumber=charStringToInt(n,inputList);
        if (theNumber==LONG_MIN) sprintf(rList,"Input error.");
        else RecursiveVision(theNumber,rList,15,0);
        

    } 
    
}


void visualiseUnsignedChar(int n, char inputList[n], char rList[]){
    long theNumber=charStringToInt(n,inputList);
    if (theNumber<((long)UCHAR_MAX+1) && theNumber>=0) RecursiveVision(theNumber,rList,1,0);
    else sprintf(rList,"Input error.");
}



void visualiseUnsignedInt(int n, char inputList[n], char rList[]){
    long theNumber=charStringToInt(n,inputList);
    if (theNumber<=(long)UINT_MAX && theNumber>=0) RecursiveVision(theNumber,rList,7,0);
    else sprintf(rList,"Input error.");
}
double charStringtoDouble(int n, char a[]){
        //Initial initialisations.
        char longMax[30];
        char longMin[30];
        sprintf(longMax,"%ld",LONG_MAX);
        sprintf(longMin,"%ld",LONG_MIN);
        double returnNumber=0;
        if ((n>19 && a[0]!='-') || (a[0]=='-' && n>20)){
        returnNumber=0;
    } 
    else if ((n==19 && a[0]!='-') || (a[0]=='-' && n==20)){
        if (a[0]=='-'){
            if (strcmp(longMin,a)<0) returnNumber=0;

        } else{

            if (strcmp(longMax,a)<0) returnNumber=0;

        }

    }
    int position=0;
    while (a[position]!='.' && position!=n){  //Establishes decimal point location.
        position=position+1;
    }
    if (a[0]=='0'){
        if (n!=1){
            if (a[1]!='.') return 0.0;
        }
    }
    if (a[0]=='-'){
        if (a[1]=='0' && n!=2) return 0.0;
    }

    for (int b=0;b<n;b++){ //Basic character check.

        if (a[b]!='-' && a[b]!='.'){
            if ((a[b]-'0')<0 || (a[b]-'0')>9){
                return 0.0;
                
            }

        }else{
            if (a[b]=='-'){
                if (b!=0) return 0.0;
                if (n==1) return 0.0;
            }
            if (a[b]=='.'){} 
        }
    }
    if (position==0){

        return 0;
    } 
    if (position==n-1) {
        
        return 0;
    }
    double leftTenPower=1;
    double rightTenPower=0.1;
    if (((n-1)-position)>7){
        return 0;
    } 
    /*for (int c=(position+1);c<n;c++){
        returnNumber=returnNumber+rightTenPower*(a[c]-'0');
        rightTenPower=rightTenPower/10;
     
    }
        */
    for (int c=(position-1);c>=0;c--){

        if (a[c]=='-') returnNumber=returnNumber*-1;
        else{
            returnNumber=returnNumber+leftTenPower*(a[c]-'0');
            leftTenPower=leftTenPower*10;

        }
        
     
    }
    for (int c=(position+1);c<n;c++){
        if (returnNumber<0){
        returnNumber=returnNumber-rightTenPower*(a[c]-'0');
        rightTenPower=rightTenPower/10;
        }else{
        returnNumber=returnNumber+rightTenPower*(a[c]-'0');
        rightTenPower=rightTenPower/10;

        }
        
     
    }



    return returnNumber;

}

void visualiseDouble(int n, char inputList[n],char rList[]){
    rList[0]='\0'; //Creates a string in rList.
    //Stores integer and decimal sections of the double.
    char dummyList[1000];
    dummyList[0]='\0';
    char integerString[60];
    char decimalString[60];
    char normIntegerString[60];
    char normDecimalString[60];
    //*********************************************** */
    double theNumber=charStringtoDouble(n,inputList);
    printf("The Returned Number: %f\n",theNumber);
    char signString[2];
    char exponentString[12];
    exponentString[11]='\0';
    signString[1]='\0';  //Sets the end of integer and exponent string.
    int decimalBits=52;
    int integerBits=0;


    double firstCheck=0;
    if ((theNumber==firstCheck) && (n!=1 || inputList[0]!='0')){
        sprintf(rList,"Input error.");
    }else{

    //Checks the sign.
    if (theNumber<0){
        signString[0]='1';
        theNumber=theNumber*((double)-1);
    }
    else signString[0]='0';

    
    
    long integerComponent=theNumber;
    printf("The Number: %ld\n",integerComponent);
    double decimalComponent=theNumber-((long) integerComponent);
    
    //Creates the large number for comparison.

    double power=1;
    while(power<=theNumber && decimalBits!=0){
        power=power*2;
        decimalBits-=1;
        integerBits+=1;

    }
    power=power/2;//Previous power was an upperbound.

    if (integerBits==0) integerString[0]='\0';
    if (decimalBits==0) decimalString[0]='\0';
    //Finds the total number of bits used for integer bit representation. Remainder for decimal.
    //***************** */
    for (int a=0;a<decimalBits;a++){    //Creates decimal bit representation.
        decimalComponent=decimalComponent*2; //Multiplies the number by 2. 
        if (decimalComponent>=1){
            decimalString[a]='1';
            decimalComponent-=1;
        }else{
          decimalString[a]='0';
        }
    }
    decimalString[decimalBits]='\0';
    long integerCopy=integerComponent;
    int count=0;
    for (int b=integerBits-1;b>=0;b--){
        if ((integerCopy-power)>=0){
            integerCopy=integerCopy-power;
            integerString[count]='1';
        }else integerString[count]='0';
        power=power/2;
        count+=1;
    }

    integerString[integerBits]='\0';
    printf("Integer String: %s\n",integerString);
    printf("Decimal String: %s\n",decimalString);


    //Creates integer representation.
    printf("Integer bits: %d\nDecimal bits:- %d\n",integerBits,decimalBits);
    int exponent;
    if (integerBits==0){
        if (theNumber==(long)0){
            exponent=0;
        } 
        else{
            int a=0;
            while (decimalString[a]!='1'){
            a+=1;
        }
        exponent=-1*(a+1);
        }
   
    }else{
        exponent=(integerBits-1);
    } 

    printf("Exponent: %d\n",exponent);
    int toIterate=exponent;
    if (toIterate>0)


    printf("Integer Bits: %ld\n",integerComponent);
    int bias;
    if (theNumber==0){
        bias=0;
    }else bias=1023+exponent;


    

    int npower=1;
    for (int a=0;a<10;a++){
        npower=npower*2;
    }
    for (int a=0;a<11;a++){
        if ((bias-npower)>=0){
            exponentString[a]='1';
            bias=bias-npower;
        }else exponentString[a]='0';
        npower=npower/2;
    }
    strcat(dummyList,signString);

    strcat(dummyList,exponentString);
    printf("Initial return String: %s\n",dummyList);
    printf("Sign String: %s\n",signString);
    printf("Exponent String: %s\n",exponentString);
    printf("Sign String: %s\n",signString);
    printf("Exponent String: %s\n",exponentString);

    if (exponent==0){
        strcat(dummyList,decimalString);
        strcat(dummyList,"0");
    }else if (exponent>0){

        int counter=0;
        for (int a=1;a<(exponent+1);a++){
           normIntegerString[counter]=integerString[a];
           counter++; 
         
        }
        normIntegerString[counter]='\0';

        printf("%s\n",normIntegerString);
        strcat(dummyList,normIntegerString);
        strcat(dummyList,decimalString);
        strcat(dummyList,"0");

    }else{
        printf("Pre-Exponent: %d\n",exponent);
        exponent=(exponent*-1)-1;
        printf("Exponent: %d\n",exponent);
        int counter=0;
        for (int a=exponent+1;a<decimalBits;a++){
            normDecimalString[counter]=decimalString[a];
            counter++;
        }
        printf("Counter: %d\n",counter);
        for (int a=0;a<=exponent;a++){
            decimalComponent=decimalComponent*2;
            if (decimalComponent>=1){
                decimalComponent=decimalComponent-1;
                normDecimalString[counter+a]='1';
            } else normDecimalString[counter+a]='0';

        }
        normDecimalString[counter+exponent+1]='\0';
        //normDecimalString[counter+1]='\0';
        strcat(dummyList,normDecimalString);


    }

    }

   if (strcmp(rList,"Input error.")==0){
    printf("Input error.");
   }else{  
    int counter=0;  
    for (int a=0;a<64;a++){
        if ((a+1)%4==0){
            printf("%c ",dummyList[a]);
            rList[counter]=dummyList[a];
            counter++;
            rList[counter]=' ';
            counter++;
        }else{
             printf("%c",dummyList[a]);
             rList[counter]=dummyList[a];
             counter++;
        }
        
    }
    printf("\n");
    printf("%s",dummyList);
    rList[79]='\0';
    
}
}
void testDoubleFunction(){
    visualiseDouble(1,"a",rList);
    assert(__LINE__,(strcmp(rList,"Input error.")==0));
    visualiseDouble(4,"-069",rList);
    assert(__LINE__,(strcmp(rList,"Input error.")==0));
    visualiseDouble(15,"34534535-345345",rList);
    assert(__LINE__,(strcmp(rList,"Input error.")==0));
    visualiseDouble(5,"-1.25",rList);
    printf("%s",rList);
    assert(__LINE__,(strcmp(rList,"1011 1111 1111 0100 0000 0000 0000 0000 0000 0000 0000 0000 0000 0000 0000 0000")==0));
    visualiseDouble(8,"-128.876",rList);
    assert(__LINE__,(strcmp(rList,"1100 0000 0110 0000 0001 1100 0000 1000 0011 0001 0010 0110 1110 1001 0111 1001")==0));
    visualiseDouble(9,"976655687",rList);
    assert(__LINE__,(strcmp(rList,"0100 0001 1100 1101 0001 1011 0100 1010 1010 0011 1000 0000 0000 0000 0000 0000")==0));
}


void testCharFunction(){
    visualiseChar(1,"1",rList);
    assert(__LINE__,(strcmp(rList,"0000 0001")==0));
    visualiseChar(4,"-069",rList);
    assert(__LINE__,(strcmp(rList,"Input error.")==0));
    visualiseChar(3,"420",rList);
    assert(__LINE__,(strcmp(rList,"Input error.")==0));
    visualiseChar(4,"-129",rList);
    assert(__LINE__,(strcmp(rList,"Input error.")==0));
    visualiseChar(4,"-128",rList);
    assert(__LINE__,(strcmp(rList,"1000 0000")==0));
    visualiseChar(4,"-129",rList);
    assert(__LINE__,(strcmp(rList,"Input error.")==0));
}

void testIntFunction(){
    visualiseInt(1,"1",rList);
    assert(__LINE__,(strcmp(rList,"0000 0000 0000 0000 0000 0000 0000 0001")==0));
    visualiseInt(4,"-069",rList);
    assert(__LINE__,(strcmp(rList,"Input error.")==0));
    visualiseInt(10,"2147483647",rList);
    assert(__LINE__,(strcmp(rList,"0111 1111 1111 1111 1111 1111 1111 1111")==0));
    visualiseInt(11,"-2147483648",rList);
    assert(__LINE__,(strcmp(rList,"1000 0000 0000 0000 0000 0000 0000 0000")==0));
    visualiseInt(1,"0",rList);
    assert(__LINE__,(strcmp(rList,"0000 0000 0000 0000 0000 0000 0000 0000")==0));
    visualiseInt(4,"abcd",rList);
    assert(__LINE__,(strcmp(rList,"Input error.")==0));
    visualiseInt(2,"12",rList);
    assert(__LINE__,(strcmp(rList,"0000 0000 0000 0000 0000 0000 0000 1100")==0));
    visualiseInt(3,"-52",rList);
    assert(__LINE__,(strcmp(rList,"1111 1111 1111 1111 1111 1111 1100 1100")==0));
}
void testLongFunction(){
    visualiseLong(3,"012",rList);
    assert(__LINE__,(strcmp(rList,"Input error.")==0));
    visualiseLong(4,"abcd",rList);
    assert(__LINE__,(strcmp(rList,"Input error.")==0));
    visualiseLong(10,"2147483647",rList);
    assert(__LINE__,(strcmp(rList,"0000 0000 0000 0000 0000 0000 0000 0000 0111 1111 1111 1111 1111 1111 1111 1111")==0));
    visualiseLong(11,"-2147483648",rList);
    assert(__LINE__,(strcmp(rList,"1111 1111 1111 1111 1111 1111 1111 1111 1000 0000 0000 0000 0000 0000 0000 0000")==0));
    visualiseLong(1,"0",rList);
    assert(__LINE__,(strcmp(rList,"0000 0000 0000 0000 0000 0000 0000 0000 0000 0000 0000 0000 0000 0000 0000 0000")==0));
    visualiseLong(4,"abcd",rList);
    assert(__LINE__,(strcmp(rList,"Input error.")==0));
    visualiseLong(2,"12",rList);
    assert(__LINE__,(strcmp(rList,"0000 0000 0000 0000 0000 0000 0000 0000 0000 0000 0000 0000 0000 0000 0000 1100")==0));
}
void testUnsignedCharFunction(){
    visualiseUnsignedChar(1,"0",rList);
    assert(__LINE__,(strcmp(rList,"0000 0000")==0));
    visualiseUnsignedChar(3,"255",rList);
    assert(__LINE__,(strcmp(rList,"1111 1111")==0));
    visualiseUnsignedChar(3,"256",rList);
    assert(__LINE__,(strcmp(rList,"Input error.")==0));
    visualiseUnsignedChar(3,"-12",rList);
    assert(__LINE__,(strcmp(rList,"Input error.")==0));
    visualiseUnsignedChar(1,"a",rList);
    assert(__LINE__,(strcmp(rList,"Input error.")==0));
    visualiseUnsignedChar(4,"0137",rList);
    assert(__LINE__,(strcmp(rList,"Input error.")==0));
    visualiseUnsignedChar(2,"17",rList);
    assert(__LINE__,(strcmp(rList,"0001 0001")==0));
}
void testUnsignedIntFunction(){
    visualiseUnsignedInt(10,"2147483647",rList);
    assert(__LINE__,(strcmp(rList,"0111 1111 1111 1111 1111 1111 1111 1111")==0));
    visualiseUnsignedInt(11,"-2147483648",rList);
    assert(__LINE__,(strcmp(rList,"Input error.")==0));
    visualiseUnsignedInt(1,"0",rList);
    assert(__LINE__,(strcmp(rList,"0000 0000 0000 0000 0000 0000 0000 0000")==0));
    visualiseUnsignedInt(2,"08",rList);
    assert(__LINE__,(strcmp(rList,"Input error.")==0));
    visualiseUnsignedInt(3,"arc",rList);
    assert(__LINE__,(strcmp(rList,"Input error.")==0));
    visualiseUnsignedInt(10,"4294967295",rList);
    assert(__LINE__,(strcmp(rList,"1111 1111 1111 1111 1111 1111 1111 1111")==0));
}


int main(int n, char *args[]){
    if (n==1){
        testCharFunction();
        testIntFunction();
        testLongFunction();
        testUnsignedCharFunction();
        testUnsignedIntFunction();
        testDoubleFunction();
        printf("All tests pass.\n");
    }else{
            if (strcmp(args[1],DATA_TYPES[0])==0){
        visualiseChar(strlen(args[2]),args[2],rList);
        printf("%s\n",rList);   

    }
            if (strcmp(args[1],DATA_TYPES[1])==0){
        visualiseInt(strlen(args[2]),args[2],rList);
        printf("%s\n",rList);   

    }
            if (strcmp(args[1],DATA_TYPES[2])==0){
        visualiseLong(strlen(args[2]),args[2],rList);
        printf("%s\n",rList);   

    }
            if (strcmp(args[1],DATA_TYPES[3])==0){
        visualiseDouble(strlen(args[2]),args[2],rList);  
    }

    if (strcmp(args[1],"unsigned")==0){
                    if (strcmp(args[2],DATA_TYPES[0])==0){
        visualiseUnsignedChar(strlen(args[3]),args[3],rList);
        printf("%s\n",rList);   

    }
            if (strcmp(args[2],DATA_TYPES[1])==0){
        visualiseUnsignedInt(strlen(args[3]),args[3],rList);
        printf("%s\n",rList);   

    }





    }


}
     
}
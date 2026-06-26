#include <LiquidCrystal.h>
#include <math.h>

LiquidCrystal lcd(A0,A1,A2,A3,A4,A5);

#define ROWS 5
#define COLS 5

int rowPins[ROWS] = {2,3,4,5,6};
int colPins[COLS] = {7,8,11,12,13};

char keys[ROWS][COLS] = {
{'7','8','9','/','S'},
{'4','5','6','*','C'},
{'1','2','3','-','T'},
{'0','.','=','+','L'},
{'(',')','^','%','R'}
};

String inputStr="";
double num1=0;
double result=0;
char op=0;

bool invMode=false;
bool resultShown=false;
bool powerMode=false;

void setup()
{
lcd.begin(16,2);
lcd.print("Scientific Calc");
delay(1500);
lcd.clear();

for(int i=0;i<ROWS;i++)
{
pinMode(rowPins[i],OUTPUT);
digitalWrite(rowPins[i],HIGH);
}

for(int j=0;j<COLS;j++)
{
pinMode(colPins[j],INPUT_PULLUP);
}
}

void loop()
{

char key = scanKeypad();

if(key==0) return;

if(key=='=' && resultShown) return;

if((key>='0' && key<='9') || key=='.')
{

if(resultShown)
{
inputStr="";
resultShown=false;
}

if(key=='.' && inputStr.indexOf('.')!=-1) return;

inputStr += key;

lcd.clear();
lcd.print(inputStr);
}

else if(key=='+'||key=='-'||key=='*'||key=='/')
{

num1=inputStr.toDouble();
op=key;
inputStr="";

lcd.clear();
lcd.print(op);
}

else if(key=='^')
{
num1=inputStr.toDouble();
inputStr="";
powerMode=true;

lcd.clear();
lcd.print("^");
}

else if(key=='=')
{

if(powerMode && inputStr.length()==0)
{
result=factorial((int)num1);
}

else if(powerMode)
{
result=pow(num1,inputStr.toDouble());
}

else
{
double num2=inputStr.toDouble();

switch(op)
{
case '+': result=num1+num2; break;
case '-': result=num1-num2; break;
case '*': result=num1*num2; break;

case '/':
if(num2==0)
{
lcd.clear();
lcd.print("DIV ERROR");
delay(1500);
clearAll();
return;
}
result=num1/num2;
break;
}
}

showResult();
powerMode=false;
}

else if(key=='%')
{

invMode=!invMode;

lcd.clear();

if(invMode)
lcd.print("INV ON");
else
lcd.print("INV OFF");

delay(700);
lcd.clear();
}

else if(key=='S')
{

double v=inputStr.toDouble();

if(invMode)
result=asin(v)*180/PI;
else
result=sin(v*PI/180);

invMode=false;

showResult();
}

else if(key=='C')
{

double v=inputStr.toDouble();

if(invMode)
result=acos(v)*180/PI;
else
result=cos(v*PI/180);

invMode=false;

showResult();
}

else if(key=='T')
{

double v=inputStr.toDouble();

if(invMode)
result=atan(v)*180/PI;
else
result=tan(v*PI/180);

invMode=false;

showResult();
}

else if(key=='L')
{

if(invMode)
{
result=log10(inputStr.toDouble());
invMode=false;
showResult();
}
else
{
clearAll();
}
}

else if(key=='R')
{
result=exp(inputStr.toDouble());
showResult();
}

delay(120);
}

void showResult()
{
lcd.clear();
lcd.print(result);

inputStr=String(result);
resultShown=true;
op=0;
}

void clearAll()
{
inputStr="";
num1=0;
result=0;
op=0;
powerMode=false;
resultShown=false;
invMode=false;

lcd.clear();
}

char scanKeypad()
{

for(int r=0;r<ROWS;r++)
{

digitalWrite(rowPins[r],LOW);

for(int c=0;c<COLS;c++)
{

if(digitalRead(colPins[c])==LOW)
{

delay(20);

while(digitalRead(colPins[c])==LOW);

digitalWrite(rowPins[r],HIGH);

return keys[r][c];
}
}

digitalWrite(rowPins[r],HIGH);
}

return 0;
}

long factorial(int n)
{

if(n<0) return 0;

long f=1;

for(int i=1;i<=n;i++)
f*=i;

return f;
}
#include "multitap.h"
#include <cctype>
#include <cstring>


#include <cctype>
#include <cstring>

int encode_character(char ch, char* multitap)
{
    *multitap = '\0';
    const char* letters[26] = {
        "2", "22", "222",
        "3", "33", "333",
        "4", "44", "444",
        "5", "55", "555",
        "6", "66", "666",
        "7", "77", "777", "7777",
        "8", "88", "888",
        "9", "99", "999", "9999"
    };

    const char* digits[10]={
        "*0","*1","*2","*3","*4","*5","*6","*7","*8","*9"
    };
    if (isalpha(ch))
    {
        strcat(multitap, letters[tolower(ch) - 'a']);
    }
    else if (isdigit(ch))
    {
        strcat(multitap, digits[(ch) - '0']);
    }
    else
    {
        switch (ch)
        {
            case ' ': strcat(multitap, "0"); break;
            case '.': strcat(multitap, "1"); break;
            case ',': strcat(multitap, "11"); break;
            case '!': strcat(multitap, "111"); break;
            case '?': strcat(multitap, "1111"); break;
        }
    }

    return strlen(multitap);
}


char char_converter(char ch)
{
    switch(tolower(ch))
        {
            case '.':
            case ',':
            case '!': 
            case '?':
            case '1':
                return '1';

            case 'a':
            case 'b':
            case 'c':
            case '2':
                return '2';

            case 'd':
            case 'e':    
            case 'f':
            case '3':
                return '3';

            case 'g':
            case 'h':
            case 'i':
            case '4':
                return '4';

            case 'j':
            case 'k':
            case 'l':
            case '5':
                return '5';

            case 'm':
            case 'n':
            case 'o':
            case '6':
                return '6';

            case 'p':
            case 'q':
            case 'r':
            case 's':
            case '7':
                return '7';

            case 't':
            case 'u':
            case 'v':
            case '8':
                return '8';

            case 'w':
            case 'x':
            case 'y':     
            case 'z':
            case '9':
                return '9';

            case ' ':
            case '0':
                return '0';

            case '#':
                return '#';

            case '*':
                return '*';
            default:
                return '\0';
        }
}

   


bool is_same_digit(char letter1 , char letter2)
{
    char digit1 ;
    char digit2 ;
    digit1=char_converter(tolower(letter1));
    digit2=char_converter(tolower(letter2));
    return digit1==digit2;

}



void encode(const char* plaintext ,char* multitap)
{
    if(*plaintext=='\0')
    {
        return;
    }
    *multitap='\0';
    char previouschar;
    char array[512];
    array[0]='\0';
    bool isupperflag=false;
    previouschar=*plaintext;

    if(isalpha(*plaintext))
    {
        if(isupper(*plaintext))
        {
            isupperflag=true;
            strcat(multitap,"#");
        }
    }

    encode_character(tolower(*plaintext),array);
    strcat(multitap,array);
    plaintext++;

    while(*plaintext!='\0')
    {
        if((isupper(*plaintext) && !isupperflag) || (islower(*plaintext) && isupperflag))
        {
            isupperflag = !isupperflag;
            strcat(multitap,"#");
        }
        int len=strlen(multitap);
        if(*(multitap+len-1)!='#')
        {
            if(is_same_digit(tolower(previouschar) , *plaintext) && !isdigit(*plaintext))
            {
                strcat(multitap,"|");
            }
        }
        encode_character(tolower(*plaintext),array);
        previouschar=*plaintext;
        strcat(multitap,array);
        plaintext++;
    }
}


void decode_sequence(char digit , int count, bool uppercaseflag, char& letter)
{
    letter = '\0';
    switch(digit)
    {
        case '0':
            if (count == 1)
                letter = ' ';
            break; 
        case '1':
            if(count<=4 && count>0)
                letter = (count == 1) ? '.' :
                (count == 2) ? ',' :
                (count == 3) ? '!' : '?';
            
            break;
        case '2':
            if(count<=3 && count>0)
                letter = (count == 1) ? 'a' :
                (count == 2) ? 'b' : 'c' ;
            break;
        case '3':
            if(count<=3 && count>0)
                letter = (count == 1) ? 'd' :
                (count == 2) ? 'e' : 'f' ;
            break;
        case '4':
            if(count<=3 && count>0)
                letter = (count == 1) ? 'g' :
                (count == 2) ? 'h' : 'i' ;
            break;
        case '5':
            if(count<=3 && count>0)
                letter = (count == 1) ? 'j' :
                (count == 2) ? 'k' : 'l' ;
            break;
        case '6':
            if(count<=3 && count>0)
                letter = (count == 1) ? 'm' :
                (count == 2) ? 'n' : 'o' ;
            break;
        case '7':
            if(count<=4 && count>0)
                letter = (count == 1) ? 'p' :
                (count == 2) ? 'q' : 
                (count == 3) ? 'r' : 's' ;
            break;
        case '8':
            if(count<=3 && count>0)
                letter = (count == 1) ? 't' :
                (count == 2) ? 'u' : 'v' ;
            break;
        case '9':
            if(count<=4 && count>0)
                letter = (count == 1) ? 'w' :
                (count == 2) ? 'x' : 
                (count == 3) ? 'y' : 'z' ;
            break;
    }
    if(uppercaseflag)
    {
        letter=toupper(letter);
    }
}


void decode(std::istream& in , std::ostream& out)
{
    bool uppercaseflag=false;;
    char ch;
    while(in.get(ch))
    {
       if(ch=='#')
       {
         uppercaseflag = !uppercaseflag ;
       }
       else if(ch=='*')
       {
            if(in.get(ch))
                out<<ch;
       }
        else if(isdigit(ch))
        {
            int count=1;
            while(in.peek()==ch)
            {
                in.get(ch);
                count++;
            }
            char letter;
            decode_sequence(ch , count , uppercaseflag , letter);
            if(letter!='\0')
            {
                out << letter;
            }
        }
        
    }
}
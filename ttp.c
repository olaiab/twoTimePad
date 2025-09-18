#include <stdio.h>
#include <string.h>

#define min(a,b) (((a)<(b))?(a):(b))
#define max(a,b) (((a)>(b))?(a):(b))
#define NUM_MESSAGES 14
#define MESSAGE_LENGTH 500
#define MESSAGE_LENGTH_DEC MESSAGE_LENGTH/2 

void xor(char str1[], char str2[], char str3[]);
int hex_to_int(char c);
int hex_to_ascii(char c, char d);
int str_array_row_len(char arr[][MESSAGE_LENGTH],int row);
void hex_arr_to_dec_arr(char arr_hex[][MESSAGE_LENGTH],int arr_dec[][MESSAGE_LENGTH_DEC]);

void msg_lengths(char arr_hex[][MESSAGE_LENGTH],int msg_lengths[])
{
    for (int row=0; row<NUM_MESSAGES ;row++)
    {
        msg_lengths[row] = str_array_row_len(arr_hex, row);
    }      
}

int main()
{
    char tc_hex[NUM_MESSAGES][MESSAGE_LENGTH]=
    {{"1a1617451a411517490b061b0f08535404044e17450c1c45326222420a00340006544816170b54030b55020d530046"},
    {"184f184f0a081a000016071a00010017090b00100416010054530e060c52301b0c000a131304430e0a0640"},
    {"09001a5248041b04490a4f060b07550601115953150c010007000604134f2b4f01481a0417115348"},
    {"7926114506151f1159461b1d0b025454010850120617014542104b08104c35061a4e48201b00520f0c1400170e"},
    {"0c3c5547071713174e0b0a1b1a445018090b5353110c5216044505015904685a5542010d1a0c4f084f1a0044430d0a005200000007171d54124b"},
    {"1a001c4e480c1f0b490808551e1645070d0b5400450252071d474b020b4f2e1b1d00010f560659040a070d1649190d4b"},
    {"0d0710003d32560c5346211a4e550000091747161143140a06001f040b473c1b1044480002114105040640"},
    {"1c02054c0718130000080a12020d47110606455306021c45174f06150b4f34060645480f131157091d1e4e1745171d1749071c4d"},
    {"103b55530d02031749121655070a541104094914000d1100544918450c4e3d0a07551c081a0c5a030b5b"},
    {"120a1050010f1145410a03551d0b46001f0452164516020115540e0159492a4f14441e0805004448"},
    {"793b024f48151f0845461f140a444907480b4f074510170601520e4959552a0a5541480f1312000d0a0c4e0141170045541a08065c"},
    {"163b55530d020317491216551e1645070d0b54004502520b11574b161c54790013000b0917094c0301120b170e"},
    {"100021000c04000c43031c550d054e54010b43010002010054530e060c52301b0c001e141a0b45140e17070849000100535d"},
    {"793b1d451a04560c53460e550d1d42111a4553160616000c00594b161249350306001b0919175407081040"}};
    int msg_len[NUM_MESSAGES];
    msg_lengths(tc_hex, msg_len);

    int tc_dec[NUM_MESSAGES][MESSAGE_LENGTH_DEC];
    hex_arr_to_dec_arr(tc_hex, tc_dec);
    
    int i,k;
    char c1[3], c2[3], c3[3], c1c2[3];
    int xor;
    
    printf("%d\n", msg_len[0]);    

    for (i=0; i<NUM_MESSAGES; i++)
    {
    	printf("%d\n", i);
    	
   		for (k=0; k<msg_len[0]; k=k+2){
   			strncpy(c1, tc_hex[i], k);
   		    strncpy(c2, tc_hex[i+1], k);
			strncpy(c3, tc_hex[i+2], k);
   		    c1[2]='\0';
   		    c2[2]='\0';
			c3[2]='\0';
   		    c1c2[0]=c1[0]^c2[0];
   		    xor=hex_to_ascii(c1c2[0],c1c2[1]);
   		    printf("%d %d\n", i, k);
   		    /*
   			if (64<xor && xor<91 && 96<xor && xor<123){
   				printf("C%dxorC%d: %c, %d\n", i, i+1, xor, xor);
	   			c1c2[0]=c1[k]^c3[k];
	   		    xor=hex_to_ascii(c1c2[k],c1c2[k+1]);
	   		    printf("C%dxorC%d: %c, %d\n", i+1, i+2, xor, xor);
   			}*/
    	}
    }
    return 0;
}

void hex_arr_to_dec_arr(char arr_hex[][MESSAGE_LENGTH], int arr_dec[][MESSAGE_LENGTH_DEC])
{
    for (int row=0; row<NUM_MESSAGES;row++)
    {
        int len = str_array_row_len(arr_hex, row);;
        for(int col=0; col<len; col=col+2)
        {
            arr_dec[row][col/2] = hex_to_ascii(arr_hex[row][col], arr_hex[row][col+1]);
        }
    }
}

int str_array_row_len(char arr[][500], int row)
{
    int i = 0;
    while (i<500 && arr[row][i]!=0){ i++;}
    return i;
}

void copy_row_array(int row[], int len_row, int pos, int arr[][250])
{
    for (int i=0; i<len_row; i++)
    {
        arr[pos][i] = row[i];   
    }
}

void xor(char str1[], char str2[], char str3[])
{
    int len1=strlen(str1);
    int len2=strlen(str2);
    int len3=max(len1,len2);
    int i;
    for (i=0; i<len3; i++)
    {
        str3[i] = str2[i]^str1[i];
    }
    str3[len3+1] = '\0';
}

int hex_to_int(uint8_t c)
{
        if (c>=48 && c<=57) //'0'-'9'
            return c-48;
        else if (c>=97 && c<=102) //'a'-'f'
            return c-97+10;
        else if (c>=65 && c<=70) //'A'-'F'
            return c-65+10;
        else //not valid ascii
            return 0;     
}

int hex_to_ascii(char c, char d)
{
        int high = hex_to_int(c) * 16;
        int low = hex_to_int(d);
        return high+low;
}

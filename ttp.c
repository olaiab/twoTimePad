#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include <malloc.h>

#define NUM_MSGS 14
#define MSG_LENGTH 500
#define MSG_LENGTH_DEC MSG_LENGTH/2 

#define min(a,b) (((a)<(b))?(a):(b))
#define max(a,b) (((a)>(b))?(a):(b))
int hex_to_int(uint8_t c);
int hex_to_ascii(uint8_t c, uint8_t d);
int str_array_row_len(uint8_t arr[][MSG_LENGTH], int row);
void hex_arr_to_dec_arr(uint8_t arr_hex[][MSG_LENGTH],uint8_t arr_dec[][MSG_LENGTH_DEC], int msg_len[]);
void msg_lengths(uint8_t arr_hex[][MSG_LENGTH], int msg_lengths[]);
void print_string_int(uint8_t* a, int len);
void print_string_char(uint8_t* a, int len);
void copy_row_array(int row[],int len_row, int pos, int arr[][MSG_LENGTH/2]);
int array_max_value(int* a, int len);
void xor(uint8_t* str1, uint8_t* str2, uint8_t* str3, int len);
void hutsune_hasieratu(int max_len, uint8_t hutsune[NUM_MSGS][max_len]);
void imprimir_matriz(int filas, int columnas, uint8_t matriz[filas][columnas]);
void key_gen(int max_len, uint8_t key[max_len/2], uint8_t hutsune[NUM_MSGS][max_len/2], uint8_t tc_dec[NUM_MSGS][MSG_LENGTH_DEC]);
void mezuak_deszifratu(int max_len, uint8_t key[max_len/2], uint8_t tc_dec[NUM_MSGS][MSG_LENGTH_DEC], uint8_t mezuak[NUM_MSGS][MSG_LENGTH], int msg_len[NUM_MSGS]);

int main()
{
	int i, z, j;
	uint8_t tc_hex[NUM_MSGS][MSG_LENGTH]= {
	{"1a1617451a411517490b061b0f08535404044e17450c1c45326222420a00340006544816170b54030b55020d530046"}, 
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

    int msg_len[NUM_MSGS];
    int max_len;
	uint8_t xor1[MSG_LENGTH];

	msg_lengths(tc_hex, msg_len);
	max_len = array_max_value(msg_len, NUM_MSGS);
    uint8_t key[max_len/2];
    uint8_t hutsune[NUM_MSGS][max_len/2];
    uint8_t mezuak[NUM_MSGS][MSG_LENGTH];
    hutsune_hasieratu(max_len, hutsune);
	  
	uint8_t tc_dec[NUM_MSGS][MSG_LENGTH_DEC];
	hex_arr_to_dec_arr(tc_hex, tc_dec, msg_len);

    for (int i=0; i<NUM_MSGS; i++){
        for (int k=0; k<NUM_MSGS; k++)
        {
            if (i!=k){
                xor(tc_dec[i], tc_dec[k], xor1, msg_len[i]);
                int masimo=max(msg_len[i], msg_len[k]);
                for (int j=0; j<masimo/2; j++)
                {
                    if((64<xor1[j] && xor1[j]<91) || (96<xor1[j] && xor1[j]<123)){
                        hutsune[i][j]++;
                        hutsune[k][j]++;
                    }
                }
            }
        }
    }

    //imprimir_matriz(NUM_MSGS, max_len/2, hutsune);
    key_gen(max_len, key, hutsune, tc_dec);
    mezuak_deszifratu(max_len, key, tc_dec, mezuak, msg_len);
            
	return 0;    
}

void xor(uint8_t str1[], uint8_t str2[], uint8_t str3[], int len)
{
	int i;
	for (i=0; i<len; i++)
	{
    	str3[i] = str2[i]^str1[i];
	}
	str3[len+1] = '\0';
}

void print_string_char(uint8_t* a, int len)
{
	for (int i=0; i<len; i++)
	{
    	printf("%c", a[i]);
	}      
	printf("\n");
}

void print_string_int(uint8_t* a, int len)
{
	for (int i=0; i<len; i++)
	{
    	printf("%d ", a[i]);
	}      
	printf("\n");
}

int array_max_value(int* a,int len)
{
	int max=a[0];
	for (int i=1; i<len; i++)
	{
    	if (a[i]>max)
    		max = a[i];
	}      
	return max;
}


void msg_lengths(uint8_t arr_hex[][MSG_LENGTH], int msg_lengths[])
{
    	for (int row=0; row<NUM_MSGS; row++)
    	{
    	    msg_lengths[row]=str_array_row_len(arr_hex, row);
    	}      
}

void hex_arr_to_dec_arr(uint8_t arr_hex[][MSG_LENGTH],uint8_t arr_dec[][MSG_LENGTH_DEC], int msg_len[])
{
	for (int row=0; row<NUM_MSGS;row++)
	{
 		for(int col=0; col<msg_len[row]; col=col+2)
	    {
    		arr_dec[row][col/2]=hex_to_ascii(arr_hex[row][col], arr_hex[row][col+1]);
    	}
	}
}

int str_array_row_len(uint8_t arr[][500],int row)
{
	int i = 0;
	while (i<MSG_LENGTH && arr[row][i]!=0){ i++;}
	return i;
}

void copy_row_array(int row[], int len_row, int pos, int arr[][MSG_LENGTH/2])
{
	for (int i=0; i<len_row; i++)
	{
    	arr[pos][i]=row[i];   
	}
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

int hex_to_ascii(uint8_t c, uint8_t d)
{
    	int high = hex_to_int(c)*16;
    	int low = hex_to_int(d);
    	//printf("c: %d d: %d high: %d low: %d high+low: %d\n",c,d,high, low,high+low);
    	return (high+low);
}

void hutsune_hasieratu(int max_len, uint8_t hutsune[NUM_MSGS][max_len/2]){
    for (int i=0; i<NUM_MSGS; i++){
        for (int j=0; j<max_len/2; j++){
            hutsune[i][j]=0;
        }
    }
}

void imprimir_matriz(int filas, int columnas, uint8_t matriz[filas][columnas]) {
    printf("    ");
    for (int i=0; i<columnas; i++){
        printf(" %d ", i);
    }
    printf("\n");
    for (int i=0; i<filas; i++){
        printf(" %d |", i);
        for (int j=0; j<columnas; j++){
            printf(" %d ", matriz[i][j]);
        }
        printf("\n");
    }
}

void key_gen(int max_len, uint8_t key[max_len/2], uint8_t hutsune[NUM_MSGS][max_len/2], uint8_t tc_dec[NUM_MSGS][MSG_LENGTH_DEC]){
    for (int i=0; i<max_len/4; i++){
        key[i]=0;
    }
    for (int i=0; i<max_len/4; i++){ //key
        int max=0;
        int ind=-1;
        for (int j=0; j<NUM_MSGS; j++){
            if (hutsune[j][i]>max){
                max=hutsune[j][i];
                ind=j;
            }
        }    
        if (ind>-1 && ind<NUM_MSGS-1){
            uint8_t xor2=tc_dec[ind][i]^tc_dec[ind+1][i]^' ';
            key[i]=tc_dec[ind+1][i]^xor2;
        }else if (ind==NUM_MSGS-1)
        {
            uint8_t xor2=tc_dec[ind][i]^tc_dec[ind-1][i]^' ';
            key[i]=tc_dec[ind-1][i]^xor2;
        }        
    }
    //Giltza luzeeneraino kubritzeko
    key[max_len/4]=' ';
    for (int i=max_len/4+1; i<max_len/2; i++){
        key[i]=key[i-max_len/4-1];
    }
    printf("\nGILTZA: ");
    print_string_char(key, max_len/2);
    printf("\n");
}


void mezuak_deszifratu(int max_len, uint8_t key[max_len/2], uint8_t tc_dec[NUM_MSGS][MSG_LENGTH_DEC], uint8_t mezuak[NUM_MSGS][MSG_LENGTH], int msg_len[NUM_MSGS]){
    for (int i=0; i<NUM_MSGS; i++){
        int len_dec = msg_len[i]/2;
        for (int j=0; j<len_dec; j++){
            mezuak[i][j]=key[j]^tc_dec[i][j];
        }
        mezuak[i][len_dec] = '\0';
    }
    printf("MEZU DESZIFRATUAK:\n");
	for (int i=0; i<NUM_MSGS; i++)
	{
		print_string_char(&mezuak[i][0], *msg_len);
	} 
}


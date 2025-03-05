#include<bits/stdc++.h>

using namespace std;

//Mot so ham chuyen doi co so

//nhi phan => thap luc phan
string bintohex(string s)
{
	string hex = "";//khai bao chuoi rong
	for (int i = 0; i < s.size(); i += 4)//int:  4byte
	{
		string k = "";
		for (int j = i; j < i + 4; j++)
			k += s[j];
		if (k == "0000")
			hex += '0';
		else if (k == "0001")
			hex += '1';
		else if (k == "0010")
			hex += '2';
		else if (k == "0011")
			hex += '3';
		else if (k == "0100")
			hex += '4';
		else if (k == "0101")
			hex += '5';
		else if (k == "0110")
			hex += '6';
		else if (k == "0111")
			hex += '7';
		else if (k == "1000")
			hex += '8';
		else if (k == "1001")
			hex += '9';
		else if (k == "1010")
			hex += 'A';
		else if (k == "1011")
			hex += 'B';
		else if (k == "1100")
			hex += 'C';
		else if (k == "1101")
			hex += 'D';
		else if (k == "1110")
			hex += 'E';
		else if (k == "1111")
			hex += 'F';
	}
	return hex;
}

//thap phan => nhi phan
string dectobin(int n)
{
	string bin = "";
	while (n > 0) {
		bin = char(n % 2 + '0') + bin;
		n /= 2; 

	}
	while (bin.size() < 4) bin = '0' + bin;
	return bin;
	
}

//thap luc phan => nhi phan
string hextobin(string s)
{
    string bin = "";
	for (int i = 0; i < s.size(); i++)
	{
		switch (s[i])
		{
		case '0': bin += "0000"; break;
		case '1': bin += "0001"; break;
		case '2': bin += "0010"; break;
		case '3': bin += "0011"; break;
		case '4': bin += "0100"; break;
		case '5': bin += "0101"; break;
		case '6': bin += "0110"; break;
		case '7': bin += "0111"; break;
		case '8': bin += "1000"; break;
		case '9': bin += "1001"; break;
		case 'A': case 'a': bin += "1010"; break;
		case 'B': case 'b': bin += "1011"; break;
		case 'C': case 'c': bin += "1100"; break;
		case 'D': case 'd': bin += "1101"; break;
		case 'E': case 'e': bin += "1110"; break;
		case 'F': case 'f': bin += "1111"; break;

		}
	}
	return bin;
}


struct DES_Algorithm{

	//Ma tran trong DES

    //Initial permutation(IP): Hoan vi dau vao
    const int IP[64] = {
        58, 50, 42, 34, 26, 18, 10, 2,  
        60, 52, 44, 36, 28, 20, 12, 4,
        62, 54, 46, 38, 30, 22, 14, 6,
        64, 56, 48, 40, 32, 24, 16, 8,
        57, 49, 41, 33, 25, 17,  9, 1,
        59, 51, 43, 35, 27, 19, 11, 3,
        61, 53, 45, 37, 29, 21, 13, 5,
        63, 55, 47, 39, 31, 23, 15, 7 
    };

    //Iinverse initial permutation (IP^-1=FP): hoan vi cuoi cung
    const int IP_1[64] ={
        40 ,8  ,48 ,16 ,56 ,24 ,64 ,32 ,
        39 ,7  ,47 ,15 ,55 ,23 ,63 ,31 ,
        38 ,6  ,46 ,14 ,54 ,22 ,62 ,30 ,
        37 ,5  ,45 ,13 ,53 ,21 ,61 ,29 ,
        36 ,4  ,44 ,12 ,52 ,20 ,60 ,28 ,
        35 ,3  ,43 ,11 ,51 ,19 ,59 ,27 ,
        34 ,2  ,42 ,10 ,50 ,18 ,58 ,26 ,
        33 ,1  ,41 ,9  ,49 ,17 ,57 ,25
    };


    //Expansion permutation(E) : Bang mo rong
    const int E[48] ={
        32 , 1  , 2  , 3  , 4  , 5  , 
	    4  , 5  , 6  , 7  , 8  , 9  ,
	    8  , 9  , 10 , 11 , 12 , 13 ,
	    12 , 13 , 14 , 15 , 16 , 17 ,
	    16 , 17 , 18 , 19 , 20 , 21 ,
	    20 , 21 , 22 , 23 , 24 , 25 ,
	    24 , 25 , 26 , 27 , 28 , 29 ,
	    28 , 29 , 30 , 31 , 32 , 1
    };

    //Permutation function(F): Ham hoan vi
    const int P[32] ={
        16,  7, 20, 21,
		29, 12, 28, 17,
		 1, 15, 23, 26,
		 5, 18, 31, 10,
		 2,  8, 24, 14,
		32, 27,  3,  9,
		19, 13, 30,  6,
		22, 11,  4, 25
    };

    //Substitution box
    int S[8][4][16] ={
        {
			{ 14,4,13,1,2,15,11,8,3,10,6,12,5,9,0,7 },
			{ 0,15,7,4,14,2,13,1,10,6,12,11,9,5,3,8 },
			{ 4,1,14,8,13,6,2,11,15,12,9,7,3,10,5,0 },
			{ 15,12,8,2,4,9,1,7,5,11,3,14,10,0,6,13 }
		},
		{
			{ 15,1,8,14,6,11,3,4,9,7,2,13,12,0,5,10 },
			{ 3,13,4,7,15,2,8,14,12,0,1,10,6,9,11,5 },
			{ 0,14,7,11,10,4,13,1,5,8,12,6,9,3,2,15 },
			{ 13,8,10,1,3,15,4,2,11,6,7,12,0,5,14,9 }
		},
		{
			{ 10,0,9,14,6,3,15,5,1,13,12,7,11,4,2,8 },
			{ 13,7,0,9,3,4,6,10,2,8,5,14,12,11,15,1 },
			{ 13,6,4,9,8,15,3,0,11,1,2,12,5,10,14,7 },
			{ 1,10,13,0,6,9,8,7,4,15,14,3,11,5,2,12 }
		},
		{
			{ 7,13,14,3,0,6,9,10,1,2,8,5,11,12,4,15 },
			{ 13,8,11,5,6,15,0,3,4,7,2,12,1,10,14,9 },
			{ 10,6,9,0,12,11,7,13,15,1,3,14,5,2,8,4 },
			{ 3,15,0,6,10,1,13,8,9,4,5,11,12,7,2,14 }
		},
		{
			{ 2,12,4,1,7,10,11,6,8,5,3,15,13,0,14,9 },
			{ 14,11,2,12,4,7,13,1,5,0,15,10,3,9,8,6 },
			{ 4,2,1,11,10,13,7,8,15,9,12,5,6,3,0,14 },
			{ 11,8,12,7,1,14,2,13,6,15,0,9,10,4,5,3 }
		},
		{
			{ 12,1,10,15,9,2,6,8,0,13,3,4,14,7,5,11 },
			{ 10,15,4,2,7,12,9,5,6,1,13,14,0,11,3,8 },
			{ 9,14,15,5,2,8,12,3,7,0,4,10,1,13,11,6 },
			{ 4,3,2,12,9,5,15,10,11,14,1,7,6,0,8,13 }
		},
		{
			{ 4,11,2,14,15,0,8,13,3,12,9,7,5,10,6,1 },
			{ 13,0,11,7,4,9,1,10,14,3,5,12,2,15,8,6 },
			{ 1,4,11,13,12,3,7,14,10,15,6,8,0,5,9,2 },
			{ 6,11,13,8,1,4,10,7,9,5,0,15,14,2,3,12 }
		},
		{
			{ 13,2,8,4,6,15,11,1,10,9,3,14,5,0,12,7 },
			{ 1,15,13,8,10,3,7,4,12,5,6,11,0,14,9,2 },
			{ 7,11,4,1,9,12,14,2,0,6,10,13,15,3,5,8 },
			{ 2,1,14,7,4,10,8,13,15,12,9,0,3,5,6,11 }
		}
    };

    //Permuted Choice 1 _ PC1
    const int PC_1[56] ={
        57 ,49 ,41 ,33 ,25 ,17 ,9  ,
		1  ,58 ,50 ,42 ,34 ,26 ,18 ,
		10 ,2  ,59 ,51 ,43 ,35 ,27 ,
		19 ,11 ,3  ,60 ,52 ,44 ,36 ,
		63 ,55 ,47 ,39 ,31 ,23 ,15 ,
		7  ,62 ,54 ,46 ,38 ,30 ,22 ,
		14 ,6  ,61 ,53 ,45 ,37 ,29 ,
		21 ,13 ,5  ,28 ,20 ,12 ,4 
    };

    //Permuted Choicd 2 _ PC2
    const int PC_2[48] ={
        14 ,17 ,11 ,24 ,1  ,5  ,
		3  ,28 ,15 ,6  ,21 ,10 ,
		23 ,19 ,12 ,4  ,26 ,8  ,
	    16 ,7  ,27 ,20 ,13 ,2  ,
		41 ,52 ,31 ,37 ,47 ,55 ,
		30 ,40 ,51 ,45 ,33 ,48 ,
		44 ,49 ,39 ,56 ,34 ,53 ,
		46 ,42 ,50 ,36 ,29 ,32
    };

    //Schedule Left shifts
    int LS[16] = {1, 1, 2, 2, 2, 2, 2, 2, 1, 2, 2, 2, 2, 2, 2, 1};


    //Function
    //Dich trai - leftship function
    string Left_shift(string s, int n)//chuoi nhi phan can dich trai, so lan dich
    {
        string k = "";//khoi tao chuoi rong
        for (int i = n; i < s.size(); i++){
            k += s[i];//dich phan con lai cua chuoi len dau
        }
        for (int i = 0; i < n; ++i){
            k += s[i];//them n ky tu dau chuoi s vao sau chuoi k
        }
        return k;//tra ve chuoi sau khi dich bit
    }

    //ham mo rong chuoi phai (expand right string)
    string expand_R(string &R, string R32 )//R la chuoi sau khi mo rong len 48bit, R32 la chuoi can mo rong
    {
        R = "";//khoi tao chuoi mo rong la chuoi rong
        for (int i = 0; i < 48; i++){
            R += R32[E[i] - 1];//lay gia tri thu i trong bang mo rong
        }
        return R;
    }

    //ham XOR
    string xor_bit(string s1, string s2){
        string result = "";//lhoi tao chuoi ket qua XOR ban dau rong
        for (int i = 0; i < s1.size();i++){ //chay het do dai chuoi s1 (s1, s2 same long)
           result += (s1[i] != s2[i]) ? '1' : '0';
        }
        return result;
    }

    //Ham tra cuu gia tri trong S-Box
    string get_ele_from_Box(string s, int k){
        //tim chi so hang cua Box
        int row_index = 0, col_index = 0, exp_index = 0;//chi so hang, chi so cot, chi so luy thua

		row_index = (int)(s[0] - '0') * 2 + (int)(s[5] - '0'); //lay ra ki tu dau va cuoi cua chuoi, string => int
		for (int i = s.size() - 2; i >= 1; i--)
		{
			col_index += (int)(s[i] - '0') * pow(2, exp_index++);// tim chi so cot
		}

		return dectobin(S[k][row_index][col_index]);//tra ve gia tri tu bang Sbox da duoc chuyen doi sang nhi phan
    }


    /* Encryption function_ Ham ma hoa */
    void encrypt(const string &plain_text , const string &key){
        

        //tao khoa con - subkeys
        string key_64 = hextobin(key);
        string key_56 = "";
        string key_firstHalf = "", key_lastHalf = "";//khoi tao chuoi rong se chua hai nua khoa key

        //key sau khi loai bo pairy bits
        for (int i = 0; i < 56;i++){
            key_56 += key_64[PC_1[i]-1];
        }

        //lay 28 bit dau cho ma trai
        for (int i = 0; i < 28; i++){
            key_firstHalf += key_56[i];
        }

        //lay 28 bit sau cho ma phai
        for (int i = 28; i < 56; i++){
            key_lastHalf += key_56[i];
        }

        string L_key[16] = "", R_key[16] = "";
        L_key[0] = Left_shift(key_firstHalf, LS[0]);
        R_key[0] = Left_shift(key_lastHalf, LS[0]);

		//dich bit de tao subkey cho 16 vong ma hoa
        for (int i = 1; i < 16; i++)
		{
			L_key[i] = Left_shift(L_key[i - 1], LS[i]);
			R_key[i] = Left_shift(R_key[i - 1], LS[i]);
		}


        string key_48[16] = "", keys_56[16] = "";
        for (int i = 0; i < 16; i++)
		{
			keys_56[i] = L_key[i] + R_key[i]; // tao key 56bit
		}
		for (int i = 0; i < 16; i++)
		{
			key_48[i] = "";
			for (int j = 0; j < 48; j++)
				key_48[i] += keys_56[i][PC_2[j] - 1]; // tao key 48bit
		}


        //ham xu ly plain text
        string bin_plain_text = hextobin(plain_text);//plaintext (16-2)
        string ip;//chuoi hoan vi dau vao

        for (int i = 0; i < 64; i++){
            ip += bin_plain_text[IP[i] - 1];
        }

        //chia du lieu thanh nua trai va nua phai
        string L = "", R = "";
        for (int i = 0; i < 32; i++){
            L += ip[i];
        }
        for (int i = 32; i < 64; i++){
            R += ip[i];
        }

        //KHOI TAO MANG DE LUU TRU DU LIEU TRONG 16 VONG LAP
        string L_32[16], R_32[16];//luu gia tri L va R tung vong lap
        string R_xor_K[16]; //luu ket qua giua phep XOR R va Key
        string R_48[16] = ""; //mo rong R thanh48 bit
        string S_R[16], s[16][8]; //luu cac gia tri trong sbox
        string s_1[16]; //output SBox
        string P_R[16]; //ket qua sau khi hoan vi P

        //khoi tao vong lap dau tien
        
        for (int i = 0; i < 48; i++){
            R_48[0] += R[E[i] - 1];
        }

        R_xor_K[0] = xor_bit(R_48[0], key_48[0]); // XOR voi khoa

        //chia chuoi thanh 8 nhom 6 bit de dua vao Sbox
        for (int i = 0; i < 48; i += 6){
            for (int k = i; k < i + 6; k++){
                s[0][i / 6] += R_xor_K[0][k];
            }
        }

        //dung sbox de nen 48bit xuong 32bit
        s_1[0] = "";
        for (int j = 0; j < 8; j++){
            s_1[0] += get_ele_from_Box(s[0][j], j);
        }

        //hoan vi dau ra Sbox bang bang P
        for (int i = 0; i < 32; i++){
            P_R[0] += s_1[0][P[i] - 1];
        }

        //hoan doi gia tri(L moi bang R cu)
        L_32[0] = R;
		R_32[0] = "";
        R_32[0] = xor_bit(P_R[0], L);


        //thuc hien 15 vong lap con lai
        for (int i = 1; i < 16; i++)

		{
			L_32[i] = R_32[i - 1];
			R_48[i] = "";
			for (int j = 0; j < 48; j++)
				R_48[i] += R_32[i - 1][E[j] - 1];

			R_xor_K[i] = xor_bit(R_48[i], key_48[i]); 

			for (int j = 0; j <48; j += 6) 
				for (int k = j; k < j + 6; k++)
					s[i][j / 6] += R_xor_K[i][k];

			s_1[i] = "";
			for (int j = 0; j < 8; j++)
				s_1[i] += get_ele_from_Box(s[i][j], j);

			for (int j = 0; j < 32; j++)
				P_R[i] += s_1[i][P[j] - 1];

			L_32[i] = R_32[i - 1];
			R_32[i] = "";
			R_32[i] = xor_bit(P_R[i], L_32[i - 1]);

		}

        //Hoan vi lan cuoi cung de duoc dau ra da duoc ma hoa
        string encrypted_bin = "", RL;

		RL = R_32[15] + L_32[15];

		for (int i = 0; i < 64; i++){
			encrypted_bin += RL[IP_1[i] - 1];
        }

        //chuyen doi he dem
        cout <<"Ciphertext: "<< bintohex(encrypted_bin) << endl;
        
    }
};



int main() {
    DES_Algorithm DES;

    string plain_txt, key;

    cout << "Plaintext: ";
    getline(cin, plain_txt);
   
    

    cout << "Key: ";
    getline(cin, key);

    //ma hoa du lieu dau vao
    DES.encrypt(plain_txt, key);

    return 0;
}

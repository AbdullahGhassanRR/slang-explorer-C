
// sebelum membaca code ini, ada baiknya memahami algoritma dari trie tree.

#include <stdio.h> // program ini terdapat function bawaan untuk input dan output standar
#include <stdlib.h> // program ini terdapat function bawaan untuk keperluan program secara umum dan salah satu kegunaannya dapat mengelola memori
#include <string.h> // program ini terdapat function bawaam untuk memanipulasi kata kata (string)

// struct trie tree sesuai kebutuhan program
typedef struct trieTree {				
	struct trieTree *childNode[26];		// struct pointer childNode untuk setiap node yang telah terinisialisasi
	char data;							// char data untuk menyimpan setiap huruf alfabet dalam suatu kata
	int leaf;							// integer leaf yang berguna untuk penanda suatu node bahwa dia adalah leaf dari tree
	char kata[26];						// string kata yang berguna untuk menyimpan sebuah kata di leaf node
	char description[26];				// string deskripsi yang berguna untuk menyimpan deskripsi sebuah kata di leaf node
	
}trie;	// disini saya menyingkat penulisan "struct trieTree" menjadi "trie" di setiap deklarasi atau inisialisasi dari struct diatas

// inisialisai root untuk sebuah trie tree dengan NULL.
trie *root = NULL;

// function yang akan "mengoper" balik sebuah adress dari trie pointer.
// setiap kali dibutuhkan sebuah node baru dengan input parameter sebuah 1 huruf alfabet dari sebuah kata 
trie *newNode(char data) 
{
	// function me-request sebuah slot memori yang dinamakan node dimana slot memori ini memiliki
	// ukuran sesuai dengan trie (struct trieTree) dan memiliki ciri ciri yang sama dengan trie 
	// (dengan kata lain mendeklarasi sebuah memori).
	trie *node = (trie *)malloc(sizeof(trie)); 
	 
	// function menjalankan loop 26 kali untuk inisialisasi setiap childNode dengan NULL 
	int i;
	for(i = 0; i < 26; i++) 
	{
		node->childNode[i] = NULL; 
	}
	
	// function menginisialisasi leaf didalam node dengan 0 (pertanda node ini bukan leaf)
		node->leaf = 0;		
	//	function menginisialisasi data didalam node dengan 1 huruf alfabet 
		node->data = data;		
	// function "mengoper" node setiap kali dia dipanggil difunction lainnya
		return node; 
}

// function yang akan "mengoper" balik sebuah integer setiap kali dia dipanggil. Function ini membutuhkan input parameter
// sebuah adress dari trie pointer dan string. Funtion berguna untuk mencari apakah suatu kata terdapat di dalam trie.
int search(trie* root, char* kata) 
{
	// inisialisasi trie pointer temp dengan root yang berfungsi sebagai navigator.
    trie* temp = root; 
    
    // function menjalankan loop sebanyak jumlah alfabet dalam kata dari input parameter.
    int i;
    for(i = 0; kata[i]!='\0'; i++) 
    {
		// setiap loop, program membuat integer posisi untuk mengetahui posisi alfabet ada di anak yang ke berapa
        int posisi = kata[i] - 'a'; 
        
        // setelah mengetahui posisi anak yang menyimpan alfabet tersebut, function akan mengecek apakah anak
		// dari node dimana temp berada telah diisi atau belum. Jika belum diisi maka function langsung 
		//mengoper integer 0 yang berarti kata yang dicari tidak ada di trie.
        if (temp->childNode[posisi] == NULL) return 0; 
        
        // jika anak sudah diisi, maka terjadi pengulangan sampai function menemukan node terakhir dari input kata 
        else temp = temp->childNode[posisi]; 
    }
    // temp kini sudah berada di node terakhir karena sudah keluar dari loop.
    // jika node terakhir memiliki isi dan node tersebut memiliki status leaf sebagai 1 maka function 
    // akan memberikan tanda bahwa kata yang dicari terdapat dalam trie.
    if (temp != NULL && temp->leaf == 1) 
        return 1;
        
    // base case jika nyatanya temp sudah berada di akhir node namun node tersebut tidak memiliki isi.
    return 0;
}

// function yang akan mengoper balik trie pointer dengan input parameter adress dari trie pointer, sebuah kata, sebuah deksripsi dari kata tersebut
trie* insertTrie(trie* root, char* kata, char* desk) 
{
	// function inisialisasi temp sebagai navigator
    trie* temp = root;     	
    
    // jika kata yang di input belum ada dalam trie, maka function akan menambahkan kata baru dan deskripsinya
    // jika kata yang di input sudah ada dalam trie, maka function cukup meng-update deskripsinya saja.
	if(search(root, kata) == 0)
	{
	
		int i;
		// function menjalankan loop sebanyak jumlah alfabet dari input kata.
	    for (i=0 ; kata[i] != '\0'; i++) 
		{
			// mirip dengan function search, function ini akan membuat index sebagai posisi. Namun kegunaan
			// index disini untuk meletakkan node baru sesuai dengan posisi alfabet dari parent node jika
			// posisi tersebut belum memiliki isi.
	    	int index= (int) kata[i] - 'a'; 
	        if (temp->childNode[index] == NULL)  
			{
	            temp->childNode[index] = newNode(kata[i]);  
	        }
	        // terjadi pengulangan jika node dimana temp berada telah memiliki isi
	        temp = temp->childNode[index]; 
	    }
	    // karena telah keluar dari loop, posisi temp kini telah berada di node alfabet terakhir dari input kata.
	    // dengan ini function memberikan status 1 pada leaf di node tersebut.
	    temp->leaf = 1; 
	    
	    // function akan mengisi node tersebut dengan input kata
	    strcpy(temp->kata, kata);
	    
	    // funtion akan mengisi node tersebut dengan input deskripsi
	    // note: disini saya menggukanan strncpy untuk antisipasi jika jumlah alfabet dalam deskripsi melebihi
	    // batas 
	    strncpy(temp->description, desk, sizeof(temp->description) - 1);  
	    temp->description[sizeof(temp->description) - 1] = '\0';
	}
	else // cukup meng-update deskripsinya saja.
	{
		// cari address leaf node "kata" supaya bisa update deskripsinya saja.
		int i;
		for(i = 0; kata[i]!='\0'; i++) 
    	{
	        int posisi = kata[i] - 'a'; 
	        if (temp->childNode[posisi] == NULL) break; 
	        else temp = temp->childNode[posisi]; 
    	}
    	
		strncpy(temp->description, desk, sizeof(temp->description) - 1);  
	    temp->description[sizeof(temp->description) - 1] = '\0';
	}
    
    // function akan mengembalikan address root setiap kali dipanggil.
    return root;
}

// funtion yang berguna untuk print 1 kata saja.
// function membutuhkan input sebuah adress dari trie pointer dan string kata.
void printKata(trie* currentNode, char* kata) 
{
	// currentNode disini berfungsi sebagai navigator
	// base rekursif, rekursif akan berhenti jika currentNode tidak memiliki isi
    if (!currentNode) 
	{
        return;
    }
    // jika currentNode telah berada di ujung leaf dari trie dan kata di dalam leaf tersebut sama dengan
    // kata yang ada di input, maka tampilkan kata di leaf tersebut dan deskripsinya
	if (currentNode->leaf && strcmp(currentNode->kata, kata) == 0) 
	{
        printf("Slang word: %s\n", currentNode->kata);
        printf("Description: %s\n", currentNode->description);
	    return;
    }

	
	// rekursif sampai currentNode berada pada node leaf dari setiap kata.
    for (int i = 0; i < 26; i++) {
        if (currentNode->childNode[i] != NULL) 
		{ 
            printKata(currentNode->childNode[i], kata);
        }
    }
}

// function yang berguna sebagai perantara print sebuah 1 kata saja 
// function membutuhkan input parameter sebuah adress dari trie pointer dan string kata.
void printSearch(trie* root, char* kata) 
{
	// function akan mengecek apakah kata yang diinput terdapat dalam trie, jika tidak function langsung
	// masuk ke kondisi if pertama.
	// jika kata terdapat dalam trie, maka function akan mengoper root dan kata ke function printKata untuk
	// menampilkan kata.
    if (search(root, kata) == 0) 
        printf("There is no word \"%s\" in the dictionary.", kata);
    else 
	{
		printKata(root, kata);
		return;
	}
}

// function yang berguna untuk menampilkan seluruh kata yang ada di trie.
// function membutuhkan input adress dari trie pointer, address sebuah integer flag sebagai penanda bahwa 
// trie sudah terisi, serta sebuah addres dari integer p untuk keperluan angka list.
void printAll(trie* currentNode, int *flag, int *p) 
{
	// base rekursif akan berhenti jika currentNode tidak memiliki isi.
    if (!currentNode) return;

	// jika currentNode berada pada leaf, maka print kata tersebut dengan berbentuk list.
    if (currentNode->leaf) 
	{
        printf("%d. %s", *p, currentNode->kata);
        (*p)++;
        (*flag)++;
	    printf("\n");
    }

	// rekursif sampai currentNode berada pada node leaf dari setiap kata.
    for (int i = 0; i < 26; i++) {
        if (currentNode->childNode[i] != NULL) {
            printAll(currentNode->childNode[i], flag, p);
        }
    }
}

// function yang berguna untuk menampilkan kata dengan rangkaian alfabet awal tertentu (prefix).
// function membutuhkan input adress dari trie pointer, string prefix kata , address sebuah integer flag 
// sebagai penanda bahwa trie sudah terisi, serta sebuah addres dari integer p untuk keperluan angka list.
void printPrefix(trie* currentNode, char* kata, int* flag, int *p) 
{
	// function menginisialisasi temp dengan address currentNode sebagai navigator (dengan tujuan keamanan 
	// lebih).
	trie *temp = currentNode;
	
	// function ini akan membuat index sebagai posisi. index disini berguna untuk mencari posisi node setiap 
	// kata. loop akan terus berulang sampai temp berada di node alfabet terakhir dari input kata.
	int i;
    for (i=0 ; kata[i] != '\0'; i++) 
	{
		int index= (int) kata[i] - 'a'; 
	    if (temp->childNode[index] == NULL)  
		{
			return;
	    }
	    temp = temp->childNode[index]; 
	}
	
	// jika sudah keluar dari loop, maka temp kini berada pada node di alfabet terakhir prefix. function
	// akan mengoper addres temp, adress flag, dan address p.
	printAll(temp, flag, p);
	
}

int main()
{
	// deklarasi integer sebagai wadah input user dan mengisi node root dengan \0
	int inp;
	root = newNode('\0'); 
	
	// program akan meminta input angka dan melakukan loop jika input angka bukan angka 5.
	do
	{
		char kata[26];
		char desk[26];
		printf("1. Release new slang word\n");
		printf("2. Search a slang word\n");
		printf("3. View all slang words starting with a certain prefix word\n");
		printf("4. View all slang words\n");
		printf("5. Exit\n");
		printf("Enter your input: ");
		scanf("%d", &inp);
		
		// jika input adalah 1, maka program masuk ke bagian if (inp == 1)
		if(inp == 1)
		{
			system("cls");
        	int valid = 0; 
			// program melakukan pengecekan terhadap input kata. program melakukan loop sampai kata yang
			// di input memiliki lebih dari satu karakter dan tidak memiliki spasi.
		do 
		{
	        printf("Input a new slang word [Must be more than 1 characters and contains no space]: ");
	        scanf(" %[^\n]", kata); 
	        
	        if(strlen(kata) > 1 && strchr(kata, ' ') == NULL) 
			{
	            valid = 1;
	        } else 
			{
	            valid = 0;
	        }
        
    	} while (!valid);
    		
    		// program meminta input kata dan melakukan pengecekan terhadap deskripsi kata. program melakukan loop sampai deskripsi yang
			// di input memiliki lebih dari 2 kata.
    		do 
			{
		        printf("Input a new slang word description [Must be more than 2 words]: ");
		        scanf(" %[^\n]", desk); getchar();
		        valid = 0;
		       if(strlen(desk) > 5 && strchr(desk, ' ') != NULL)
				{
		            valid = 1; 
		        }
		        else
		        {
		        	valid = 0;
				}
    		} while (!valid); 
    		
			
			// program akan memanggil function insertTrie dengan mengoper address dari root, input kata, dan input deskripsi
			root = insertTrie(root, kata, desk); // 000, aab, aa bb
			
			puts("");
			printf("Successfully released new slang word.\nPress enter to continue...\n");
			getchar();
			system("cls");
		}
		// jika input adalah 2, maka program masuk ke bagian else if (inp == 2)
		else if(inp == 2)
		{
			system("cls");
			int valid = 1;
			// program meminta input kata dan melakukan pengecekan terhadap input kata. 
			// program melakukan loop sampai kata yang di input memiliki lebih dari satu karakter dan tidak memiliki spasi.
			do 
			{
		        printf("Input a slang word to be searched [Must be more than 1 characters and contains no space]: ");
		        scanf(" %[^\n]", kata); 
		        
		        if(strlen(kata) > 1 && strchr(kata, ' ') == NULL) 
				{
		            valid = 0;
		        } else 
				{
		            valid = 1;
		        }
        
    		} while (valid);
    		
    		puts("");
    		// program akan memanggil function printSearch dengan mengoper address dari root, dan input kata)
    		printSearch(root, kata);	
			puts("");
			printf("Press enter to continue...\n");
			getchar();
			getchar();
			system("cls");	
		}
		// jika input adalah 3, maka program masuk ke bagian else if (inp == 3)
		else if(inp == 3)
		{
			system("cls");
			// program menginisialisasi list = 1 dan flag = 0.
			int list = 1;
			int flag = 0;
			// program meminta input kata dan memanggil function printPrefix dan mengoper address root, string kata
			// address flag dan adress list.
			printf("Input a prefix to be searched: ");
			scanf("%s", kata);
			printf("Words starts with \"%s\":\n", kata);
			printPrefix(root,kata, &flag, &list);
			
			// setelah function printPrefix terpanggil namun flag masih 0, maka program memberikan pemberitahuan.
			if(flag == 0)
			{
				system("cls");
				printf("Input a prefix to be searched: %s\n", kata);
				puts("");
				printf("There is no prefix \"%s\" in the dictionary.\nPress enter to continue...\n", kata);
				getchar();
				getchar();
				system("cls");
				continue;
			}
			
			// setelah function printPrefix terpanggil dan berhasil, program kembali ke menu.
			puts("");
			printf("Press enter to continue...\n");
			getchar();
			getchar();
			system("cls");
		}
		// jika input adalah 4, maka program masuk ke bagian else if (inp == 4)
		else if(inp == 4)
		{
			// program menginisialisasi list = 1 dan flag = 0.
			int list = 1;
			int flag = 0;
			system("cls");
			// program memanggil printAll function dan mengoper address dari root, flag dan list.
			printf("List of all slang words in the dictionary:\n");
			printAll(root, &flag, &list);
			// setelah function printAll terpanggil namun flag masih 0, maka program memberikan pemberitahuan.
			if(flag == 0)
			{
				system("cls");
				printf("There is no slang word yet in the dictionary.\nPress enter to continue...\n");
				getchar();
				getchar();
				system("cls");
				continue;
			}

			// setelah function printAll terpanggil dan berhasil, program kembali ke menu.
			puts("");
			printf("Press enter to continue...\n");
			getchar();
			getchar();
			system("cls");

		}
	}while(inp != 5);
	
	system("cls");
	printf("Thank you for using this program. Have a nice day.\n");
	
	return 0;
}

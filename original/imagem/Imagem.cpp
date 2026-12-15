// Imagem.cpp: implementation of the Imagem class.
//
//////////////////////////////////////////////////////////////////////

#include "imagem.h"


bool operator<(const Cor a, const Cor b)
{
	if(a.R==b.R)
		if(a.G==b.G)
			return a.B<b.B;
		else return a.G<b.G;
	else return a.R<b.R;		
}


//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

Imagem::Imagem()
{

}

Imagem::~Imagem()
{

}

//////////////////////////////////////////////////////////////////////
// Manipular BMP's
//////////////////////////////////////////////////////////////////////

/**
 * @brief Retira <i>num_bytes</i> de um ficheiro
 */
long Imagem::retirar_info (FILE * ficheiro,int num_bytes)
{
	int a;
	long tamanho=0,mult=1;
	for (a=0; a < num_bytes;a++,mult*=256)
		tamanho+=getc(ficheiro)*mult;
	return tamanho;
}

/** @brief Insere <i>num_bytes</i> num ficheiro
 */
void Imagem::inserir_info (FILE * ficheiro,long tamanho,int num_bytes)
{
	int a;
	for (a=0; a < num_bytes;a++, tamanho/=256)  // grava-se as informações ao contrario (n m perguntem pq...)
		putc ((char) tamanho%256, ficheiro);
}

long Imagem::numeroCoresPorBits(int bits)
{
	if(bits==1) return 2;
	return 2*numeroCoresPorBits(bits-1);	
}

unsigned char Imagem::componenteCinzento(char R, char G, char B)
{
	unsigned char maximo=((double)R+G+B)/3 ;
	/*if(G<maximo) maximo=G;
	if(B< maximo) maximo=B;*/
	return maximo;
}

/** @brief Carrega uma <b>paleta</b> do tipo RGBU de um ficheiro.
 */
void Imagem::carregarPaleta(FILE *ficheiro, int numCores)
{
	// 4 bytes cada cor, RGBU (vermelho, verde, azul, reservada [unused])
	int x;
	char r,g,b;
	for (x=0;x<numCores; x++)
	{
		r=getc(ficheiro);
		g=getc(ficheiro);
		b=getc(ficheiro);
		alteraCor(x,r,g,b);
		getc(ficheiro); // descarta o byte reservado (reservado a kê é keu gostava d saber...)
	}
}

/**
 * @brief Abre um ficheiro bmp com compressão=0
 */
int Imagem::abrirBmp(char *nomeFicheiro)
{
	// informação sobre o formato dos ficheiros BMP consultada em <a href="http://www.daubnet.com/formats/BMP.html">http://www.daubnet.com/formats/BMP.html</a>
	FILE *ficheiro;
	long tamanho;
	long larg,alt,numCor,x,d,y,b,nBits;
	int cor;
	char R,G,B;

	
	ficheiro= fopen(nomeFicheiro, "rb" );

	printf("cabeçalho\n");
	//***************************   cabeçalho (14 bytes) **************************************
	if (retirar_info (ficheiro,2)!=19778) return -1;	// (2 bytes - assinatura "BM")
	tamanho=retirar_info(ficheiro,4);		// (4 bytes - tamanho do ficheiro
	retirar_info(ficheiro,4);				// 4 bytes - decarto os bytes reservados 
	retirar_info(ficheiro,4);				// 4 bytes - posição onde começa a codificação da imagem ou seja depois da informação da tabela de cores (nunca verifico isso...descarto este valor)
	
	printf("informação\n");

	//***************************   informação (40 bytes) **************************************
	if(retirar_info(ficheiro,4)!=40) return -1;			// 4 bytes - tamanho da informação (40 bytes)
	larg=retirar_info(ficheiro,4);		// 4 bytes - largura da imagem
	alt=retirar_info(ficheiro,4);		// 4 bytes - altura da imagem
	retirar_info(ficheiro,2);				// 2 bytes - numero de planos (=1) (??? mas é ao certo o quê ???)
	nBits=retirar_info(ficheiro,2);		// 2 bytes - numero de bits por pixel (256 cores = 8 bits)
										//									  ( 16 cores = 4 bits)
	numCor=numeroCoresPorBits(nBits);	//									  (  2 cores = 1 bit)
										//									  (	16777216 = 24 bits)
	if(numCor>256) numCor=0;
	if (retirar_info(ficheiro,4)!=0) return -1;		// 4 bytes - tipo de compressão (0 = nenhuma, para torna mais facil criar o ficheiro, mas este fica muito grande...PACIÊNCIA :p!!!)
	retirar_info(ficheiro,4);				// 4 bytes - tamanho da imagem em bytes,depois da compressão (como não estamos a usar compressão é numero de pixeis da imagem)
	retirar_info (ficheiro,4);				// 4 bytes - resolução horizontal, pixels/meter (??? que é isto ??? - o k vale é k tb s pode por a 0 :)
	retirar_info (ficheiro,4);				// 4 bytes - resolução vertical, pixels/meter (??? que é isto ??? - o k vale é k tb s pode por a 0 :)
	if(retirar_info (ficheiro,4)!=numCor)
		return -1;							// 4 bytes - numero de cores (256 neste caso)
	retirar_info (ficheiro,4);				// 4 bytes - cores importants (256, novamente...o gajo que inventou este formato n devia ser muito esperto :s...digo eu...)
	
	printf("tabela de cores\n");
	
	numCor=numeroCoresPorBits(nBits);
	//*************************  tabela de cores (numero de cores * 4 bytes) ******************
	if (nBits<=8) carregarPaleta(ficheiro, numCor);
	//else criaPaleta(numCor);
	

	printf("codificação da Imagem\n");

	//************************ codificação da imagem (altura*largura bytes) ******************
	for (y=alt-1;y>=0;y--)  			// 1 byte por pixel (256 cores)
	{
		d=0;
		for (x=0;x<larg || ((x*nBits)+d*8)%32!=0;)		// a imagem é guardada de baixo para cima da esquerda para a direita (manias...sei la porquê...)
		{	
			if(x<larg)
			{
				if(nBits<=8)
				{
					cor=getc(ficheiro);
					x+=8/nBits;
					//printf("%d ",x);
					for(b=0;b<8;b+=nBits)
					{
						alteraPixel(x-b/nBits-1,y,cor%numCor);
						cor=cor/numCor;
					}
				}
				else
				{					
					R=getc(ficheiro);
					G=getc(ficheiro);
					B=getc(ficheiro);
					alteraCorPixel(x,y,R,G,B);
					x++;
				}
			}
			else 
			{
					getc(ficheiro);
					d++;
			}
		}
	}

	printf("fim\n");

	largura=larg;
	altura=alt;
	numeroCores=numeroCoresPorBits(nBits);;
	numeroBits=nBits;
	fclose(ficheiro);
	return 1;
}

/** 
 * @brief Guarda num ficheiro BMP uma área do ecran 
 * @param xi,yi,xf,yf Coordenadas que delimitam a área do ecran a ser capturada 
 */
void Imagem::gravarBmp(char *nomeFicheiro)
{
	FILE * ficheiro;

	ficheiro=fopen(nomeFicheiro,"wb");

	// informação sobre o formato dos ficheiros BMP consultada em http://www.daubnet.com/formats/BMP.html
	
	int x,y,b,d;
	char cor;
	Cor c;
	long tamanho=14+40+(largura+(32-(largura*numeroBits%32))/numeroBits)*altura*((double)numeroBits)/8; 	//tamanho do ficheiro = cabeçalho+informação+tabeladecores(4*num_cores)+imagem
	if (numeroBits<=8) tamanho+=4*numeroCores;
	
	//***************************   cabeçalho (14 bytes) **************************************
	fprintf(ficheiro,"BM"); 			// (2 bytes - assinatura)
	inserir_info(ficheiro,tamanho,4);		// (4 bytes - tamanho do ficheiro)
	inserir_info(ficheiro,0,4);			// 4 bytes reservados (??? para quê ???)
	tamanho=14+40;			// 4 bytes - posição onde começa a codificação da imagem ou seja depois da informação da tabela de cores
	if (numeroBits<=8) tamanho+=4*numeroCores;
	inserir_info(ficheiro,tamanho,4);
	
	//***************************   informação (40 bytes) **************************************
	inserir_info(ficheiro,40,4);			// 4 bytes - tamanho da informação (40 bytes)
	inserir_info(ficheiro,largura,4);		// 4 bytes - largura da imagem
	inserir_info(ficheiro,altura,4);		// 4 bytes - altura da imagem
	inserir_info(ficheiro,1,2);			// 2 bytes - numero de planos (=1) (??? mas é ao certo o quê ???)
	inserir_info(ficheiro,numeroBits,2);	// 2 bytes - numero de bits por pixel (256 cores = 8 bits)
	inserir_info(ficheiro,0,4);			// 4 bytes - tipo de compressão (0 = nenhuma, para torna mais facil criar o ficheiro, mas este fica muito grande...PACIÊNCIA :p!!!)
	tamanho=(largura+(32-(largura*numeroBits%32))/numeroBits)*altura*((double)numeroBits)/8; // 4 bytes - tamanho da imagem em bytes,depois da compressão (como não estamos a usar compressão é numero de pixeis da imagem)
	inserir_info(ficheiro,tamanho,4);
	inserir_info (ficheiro,0,4);			// 4 bytes - resolução horizontal, pixels/meter (??? que é isto ??? - o k vale é k tb s pode por a 0 :)
	inserir_info (ficheiro,0,4);			// 4 bytes - resolução vertical, pixels/meter (??? que é isto ??? - o k vale é k tb s pode por a 0 :)
	inserir_info (ficheiro,numeroCores,4);		// 4 bytes - numero de cores (256 neste caso)
	inserir_info (ficheiro,numeroCores,4);		// 4 bytes - cores importants (256, novamente...o gajo que inventou este formato n devia ser muito esperto :s...digo eu...)

	//*************************  tabela de cores (numero de cores * 4 bytes) ******************
	if(numeroBits<=8)
	{
		for (x=0;x<numeroCores; x++)
		{
			c=devolveCor(x);
			putc (c.R,ficheiro);
			putc (c.G,ficheiro);
			putc (c.B,ficheiro);
			putc (0,ficheiro); //RESERVADO :s
		}
	}

	printf("GRAVAR codificação IMAGEM\n");
	//************************ codificação da imagem (altura*largura bytes) ******************
	for (y=altura-1;y>=0;y--)  			// 1 byte por pixel (256 cores)
	{
		d=0;
		for (x=0;x<largura || ((x*numeroBits)+d*8)%32!=0;)		// a imagem é guardada de baixo para cima da esquerda para a direita (manias...sei la porquê...)
		{	
			if(x<largura)
			{
				if(numeroBits<=8)
				{
					cor=0;
					for(b=0;b<8;b+=numeroBits)
						cor=cor*numeroCores+devolvePixel(x+b/numeroBits,y);
					x+=8/numeroBits;
					putc(cor,ficheiro);
				}
				else
				{
					c=devolveCorPixel(x,y);
					putc(c.R,ficheiro);
					putc(c.G,ficheiro);
					putc(c.B,ficheiro);
					x++;
				}
			}
			else 
			{
					putc(0,ficheiro);
					d++;
			}
		}
	}	
}


//////////////////////////////////////////////////////////////////////
// Manipular Imagem
//////////////////////////////////////////////////////////////////////


int Imagem::devolvePixel(int x, int y)
{
	return linhas[y].pixel[x].indice;
}

Cor Imagem::devolveCorPixel(int x, int y)
{
	return linhas[y].pixel[x];
}

void Imagem::alteraPixel(int x, int y, long cor)
{
	linhas[y].pixel[x].indice=cor;
	linhas[y].pixel[x].R=cores[cor].R;
	linhas[y].pixel[x].G=cores[cor].G;
	linhas[y].pixel[x].B=cores[cor].B;
}

void Imagem::alteraCorPixel(int x, int y, char R, char G, char B)
{
	linhas[y].pixel[x].R=R;
	linhas[y].pixel[x].G=G;
	linhas[y].pixel[x].B=B;
}



void Imagem::alteraCor(int cor, char R, char G, char B)
{
	cores[cor].indice=cor;
	cores[cor].R=R;
	cores[cor].G=G;
	cores[cor].B=B;
}

Cor Imagem::devolveCor(int cor)
{
	return cores[cor];
}


//////////////////////////////////////////////////////////////////////
// Filtros e Alteradores da Imagem
//////////////////////////////////////////////////////////////////////

void Imagem::equalizadorHistograma()
{

	// BASEADO EM: http://www.generation5.org/content/2004/histogramEqualization.asp
	long a,x,y;

	long frequenciaAcumulativaR[256]; //Guarda a frequencia acumulativa de cada componente
	long frequenciaAcumulativaG[256];
	long frequenciaAcumulativaB[256];

	int organizado[256];
	
	double alpha=255.0/(largura*altura); // 255/numeroPixeis de forma a estabilizar as cores
	Cor cor;

	long numeroPixeis=0;

	for(a=0;a<256;a++) // colocar frequencias a zero
	{
		frequenciaAcumulativaR[a]=0;
		frequenciaAcumulativaG[a]=0;
		frequenciaAcumulativaB[a]=0;
	}
	
	for(y=0;y<altura;y++) //para cada pixel da imagem contabilizar a ocurrencia de cada quantidade de cada componente
	{
		for(x=0;x<largura;x++)
		{
			numeroPixeis++;
			cor=devolveCorPixel(x,y);
		
			frequenciaAcumulativaR[cor.R]++;
			frequenciaAcumulativaG[cor.G]++;
			frequenciaAcumulativaB[cor.B]++;
		}
	}

	for(a=1;a<256;a++)
	{
		frequenciaAcumulativaR[a]+=frequenciaAcumulativaR[a-1]; //somar as frequencias de moda a obter as frequencias acumulativas
		frequenciaAcumulativaG[a]+=frequenciaAcumulativaG[a-1];
		frequenciaAcumulativaB[a]+=frequenciaAcumulativaB[a-1];
	}


	if(numeroBits<=8)
	{
		for(a=0;a<numeroCores;a++)
		{
			cor=devolveCor(a);
			alteraCor(a,frequenciaAcumulativaR[cor.R]*alpha,frequenciaAcumulativaG[cor.G]*alpha,frequenciaAcumulativaB[cor.B]*alpha);
		}
		sort(cores,cores+numeroCores);

		for(a=0;a<numeroCores;a++)
			organizado[cores[a].indice]=a;
		
		for(y=0;y<altura;y++)
		{
			for(x=0;x<largura;x++)
			{
				a=devolvePixel(x,y);
				alteraPixel(x,y,organizado[a]);
			}
		}

	}
	else
	{

		for(y=0;y<altura;y++)
		{
			for(x=0;x<largura;x++)
			{
				cor=devolveCorPixel(x,y);
				alteraCorPixel(x,y,frequenciaAcumulativaR[cor.R]*alpha,frequenciaAcumulativaG[cor.G]*alpha,frequenciaAcumulativaB[cor.B]*alpha);
			}
		}
	}
	

	printf("freqacum: %ld %ld %ld nP %ld\n",frequenciaAcumulativaR[255],frequenciaAcumulativaG[255],frequenciaAcumulativaB[255],numeroPixeis);
}

int Imagem::pontoTreshold()
{

	long frequenciaAcumulativa[256];
	long frequencia[256];

	int a,x,y,m;

	Cor cor;


	for(a=0;a<256;a++) // colocar frequencias a zero
		frequencia[a]=0;
	
	for(y=0;y<altura;y++) //para cada pixel da imagem contabilizar a ocurrencia de cada quantidade de cada componente
	{
		for(x=0;x<largura;x++)
		{
			cor=devolveCorPixel(x,y);
			m=componenteCinzento(cor.R,cor.G,cor.B);
		
			frequencia[m]++;
		}
	}

	frequenciaAcumulativa[0]=frequencia[0];
	for(a=1;a<256;a++)
	{
		frequenciaAcumulativa[a]=(frequenciaAcumulativa[a-1]+frequencia[a]); //somar as frequencias de moda a obter as frequencias acumulativas
	}

	printf("%ld\n",frequenciaAcumulativa[255]);
	
    int threshold = 0;   // the current threshold
    int tnew = 128;      // the new threshold
    long cumtotal = 0;   // the current cumulative total
    double m1, m2;       // the two means
        
    do {
        threshold = tnew;
        m1 = m2 = 0.0;
        for (a=0; a<threshold; a++)
            m1 += (frequencia[a] * a);
            
        m1 /= frequenciaAcumulativa[threshold-1];
            
        for ( a=threshold; a<256; a++)
            m2 += (frequencia[a] * a);
          
        m2 /= frequenciaAcumulativa[255];
            
        tnew = (int)((m1 + m2) / 2.0);
    } while (tnew != threshold);
        
    return tnew;
}


void Imagem::treshold(int ponto)
{
	int x,y;
	Cor cor;
	int m,a;

	numeroBits=1;
	numeroCores=2;
	
	alteraCor(0,0,0,0);
	alteraCor(1,(char)255,(char)255,(char)255);
	
	for(y=0;y<altura;y++)
	{
		for(x=0;x<largura;x++)
		{
			cor=devolveCorPixel(x,y);
			m=componenteCinzento(cor.R,cor.G,cor.B);
			
			if(m>=ponto) a=1;
			else a=0;
			alteraPixel(x,y,a);
		}
	}	
}



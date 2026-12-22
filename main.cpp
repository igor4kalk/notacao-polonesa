/*
 * Trabalho: Listas/Pilhas/Filas - Expressoes Numericas
 * Aluno: Igor Kalkmann Tomazoni (trabalho individual)
 *
 * Calculadora de expressoes numericas com variaveis de UMA letra (a-z) e
 * numeros inteiros:
 *
 * Operadores: + - * / ^   e parenteses.
 * Maiusculas e minusculas sao a mesma variavel (A = a).
 * Numero colado em variavel ou em parenteses e multiplicacao implicita:
 *   3a  =  3*a        2(a+1)  =  2*(a+1)
 *
 * Para trocar a estrutura (estatica <-> dinamica), basta trocar os dois
 * #include abaixo.
 */
#include <iostream>
#include <cmath>      // pow(), usada na potencia
using namespace std;

#define TAM 200

#include "FilaEstatica.hpp"
#include "PilhaEstatica.hpp"
//#include "FilaDinamica.hpp"
//#include "PilhaDinamica.hpp"

// Tamanho maximo da expressao digitada (em caracteres)
#define MAX_EXPR 200
// Maximo de digitos de um numero inteiro (cabe em int)
#define MAX_DIGITOS 9
// Quantidade de letras do alfabeto (variaveis a-z)
#define NUM_LETRAS 26

struct Token{
    char tipo;      // 'N' = numero, 'V' = variavel, 'O' = operador
    int numero;     // valor, quando tipo == 'N'
    char simbolo;   // letra (a-z) quando tipo == 'V'; + - * / ^ quando tipo == 'O'
};

Token criarToken(char tipo, int numero, char simbolo){
    Token t;
    t.tipo = tipo;
    t.numero = numero;
    t.simbolo = simbolo;
    return t;
}

// Precedencia dos operadores: ^ vence * e /, que vencem + e -
int precedencia(char op){
    if( op == '^' ) return 3;
    if( op == '*' || op == '/' ) return 2;
    if( op == '+' || op == '-' ) return 1;
    return 0; // '(' nao tem precedencia (nunca e desempilhado por operador)
}

bool ehOperador(char c){
    return (c == '+' || c == '-' || c == '*' || c == '/' || c == '^');
}

bool ehDigito(char c){
    return (c >= '0' && c <= '9');
}

bool ehLetra(char c){
    return ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z'));
}

char minuscula(char c){
    if( c >= 'A' && c <= 'Z' ) return c - 'A' + 'a';
    return c;
}

bool tratarOperador(Pilha <char> &pilha, Fila <Token> &saida, char c){
    char t;
    while( top(pilha, t) && t != '(' &&
           ( precedencia(t) > precedencia(c) ||
             ( precedencia(t) == precedencia(c) && c != '^' ) ) ){
        pop(pilha, t);
        if( !queue(saida, criarToken('O', 0, t)) ) return false;
    }
    return push(pilha, c);
}

/*
 * ETAPA 1: infixa -> NPI.
 * Le a expressao caractere a caractere e coloca o resultado na fila "saida".
 * Regras (as do quadro):
 *   - operando (numero ou variavel) vai direto para a fila de resultado;
 *   - operador vai para a pilha, mas antes desempilha (para a fila) os
 *     operadores do topo com precedencia maior ou igual (nunca fica um
 *     operador de menor precedencia sobre um de maior);
 *   - '(' vai para a pilha;
 *   - ')' desempilha tudo para a fila ate achar o '('.
 */
bool converter(char expr[], Fila <Token> &saida, bool usada[]){
    Pilha <char> pilha;
    inicializar(pilha);

    bool esperaOperando = true;   // no inicio, a expressao precisa comecar por operando
    bool temConteudo = false;     // para detectar expressao vazia
    const char *erro = NULL;
    int posErro = 0;
    char c, t;
    int i = 0;
    int avanco;                   // quantos caracteres o simbolo atual ocupa

    for( int k = 0; k < NUM_LETRAS; k++ ) usada[k] = false;

    while( expr[i] != '\0' && erro == NULL ){
        c = expr[i];
        avanco = 1;

        // O Word troca o hifen por travessao (–) ao digitar "a - b".
        // Se a expressao vier copiada dele, aceitamos o travessao como menos
        // (em UTF-8 sao 3 bytes: E2 80 93/94; no Windows, 1 byte: 96/97).
        if( (unsigned char) c == 0xE2 && (unsigned char) expr[i+1] == 0x80 &&
            ( (unsigned char) expr[i+2] == 0x93 || (unsigned char) expr[i+2] == 0x94 ) ){
            c = '-';
            avanco = 3;
        }
        else if( (unsigned char) c == 0x96 || (unsigned char) c == 0x97 ){
            c = '-';
        }

        if( c == ' ' || c == '\t' ){   // ignora espacos
            i += avanco;
            continue;
        }
        temConteudo = true;

        if( ehDigito(c) ){
            // NUMERO inteiro (um ou mais digitos): vai direto para a fila
            int inicio = i;
            int valor = 0, qtd = 0;
            while( ehDigito(expr[i]) ){
                qtd++;
                if( qtd <= MAX_DIGITOS ) valor = valor * 10 + (expr[i] - '0');
                i++;
            }
            if( !esperaOperando ){
                erro = "numero no lugar errado (falta operador antes dele)";
                posErro = inicio + 1;
            }
            else if( qtd > MAX_DIGITOS ){
                erro = "numero grande demais (maximo de 9 digitos)";
                posErro = inicio + 1;
            }
            else if( !queue(saida, criarToken('N', valor, ' ')) ){
                erro = "expressao grande demais para a estrutura";
                posErro = inicio + 1;
            }
            else{
                esperaOperando = false;
                // MULTIPLICACAO IMPLICITA: numero colado em variavel ou em '('
                // (ex.: 3a vira 3*a, 2(a+1) vira 2*(a+1))
                if( ehLetra(expr[i]) || expr[i] == '(' ){
                    if( !tratarOperador(pilha, saida, '*') ){
                        erro = "expressao grande demais para a estrutura";
                        posErro = i + 1;
                    }
                    else esperaOperando = true;
                }
            }
            continue;   // "i" ja esta no caractere seguinte ao numero
        }
        else if( ehLetra(c) ){
            // VARIAVEL (operando): vai direto para a fila de resultado
            c = minuscula(c);
            if( !esperaOperando ){
                erro = "variavel no lugar errado (falta operador antes dela)";
                posErro = i + 1;
            }
            else if( !queue(saida, criarToken('V', 0, c)) ){
                erro = "expressao grande demais para a estrutura";
                posErro = i + 1;
            }
            else{
                esperaOperando = false;
                usada[c - 'a'] = true;
            }
        }
        else if( c == '(' ){
            // ABRE PARENTESES: vai para a pilha
            if( !esperaOperando ){
                erro = "'(' no lugar errado (falta operador antes dele)";
                posErro = i + 1;
            }
            else if( !push(pilha, c) ){
                erro = "expressao grande demais para a estrutura";
                posErro = i + 1;
            }
        }
        else if( c == ')' ){
            // FECHA PARENTESES: retira da pilha ate achar o '('
            if( esperaOperando ){
                erro = "')' sem operando antes dele";
                posErro = i + 1;
            }
            else{
                bool achou = false;
                while( !achou && erro == NULL ){
                    if( !pop(pilha, t) ){
                        erro = "')' sem '(' correspondente";
                        posErro = i + 1;
                    }
                    else if( t == '(' ) achou = true;
                    else if( !queue(saida, criarToken('O', 0, t)) ){
                        erro = "expressao grande demais para a estrutura";
                        posErro = i + 1;
                    }
                }
                // depois de ')' o proximo item precisa ser operador ou outro ')'
            }
        }
        else if( ehOperador(c) ){
            // OPERADOR: vai para a pilha, respeitando a precedencia
            if( esperaOperando ){
                erro = "operador sem operando antes dele";
                posErro = i + 1;
            }
            else if( !tratarOperador(pilha, saida, c) ){
                erro = "expressao grande demais para a estrutura";
                posErro = i + 1;
            }
            else esperaOperando = true;
        }
        else if( c == '[' || c == ']' || c == '{' || c == '}' ){
            erro = "colchetes e chaves nao sao aceitos (use apenas parenteses)";
            posErro = i + 1;
        }
        else{
            erro = "caractere nao permitido (use letras, numeros inteiros, + - * / ^ e parenteses)";
            posErro = i + 1;
        }
        i += avanco;
    }

    // Verificacoes finais (so se ainda nao houve erro)
    if( erro == NULL && !temConteudo ){
        erro = "expressao vazia";
    }
    else if( erro == NULL && esperaOperando ){
        erro = "a expressao termina com operador ou com '(' (falta operando)";
    }

    // Esvazia a pilha para a fila; se sobrar '(' e porque faltou ')'
    while( erro == NULL && pop(pilha, t) ){
        if( t == '(' ){
            erro = "'(' sem ')' correspondente";
        }
        else if( !queue(saida, criarToken('O', 0, t)) ){
            erro = "expressao grande demais para a estrutura";
        }
    }

    liberar(pilha);

    if( erro != NULL ){
        cout << "ERRO";
        if( posErro > 0 ) cout << " (caractere " << posErro << ")";
        cout << ": " << erro << endl;
        return false;
    }
    return true;
}

/*
 * ETAPA 2: avalia a NPI que esta na fila "npi".
 * Le da esquerda para a direita:
 *   - numero: empilha o seu valor;
 *   - variavel: empilha o valor dela (valores[letra - 'a']);
 *   - operador: retira b e depois a (nessa ordem!), calcula a op b e
 *     empilha o resultado.
 * Retorna true e o resultado em "resultado"; false se houver erro de
 * calculo (divisao por zero, potencia sem resultado real).
 */
bool avaliar(Fila <Token> &npi, double valores[], double &resultado){
    Pilha <double> pilha;
    inicializar(pilha);

    Token tk;
    double a, b, r = 0;
    char op;
    bool ok = true;

    while( ok && dequeue(npi, tk) ){
        if( tk.tipo == 'N' ){
            push(pilha, (double) tk.numero);
        }
        else if( tk.tipo == 'V' ){
            push(pilha, valores[tk.simbolo - 'a']);
        }
        else{
            op = tk.simbolo;
            pop(pilha, b);   // o ultimo empilhado e o operando da DIREITA
            pop(pilha, a);
            if( op == '+' ) r = a + b;
            else if( op == '-' ) r = a - b;
            else if( op == '*' ) r = a * b;
            else if( op == '/' ){
                if( b == 0 ){
                    cout << "ERRO: divisao por zero" << endl;
                    ok = false;
                }
                else r = a / b;
            }
            else{ // '^' (potencia)
                if( a == 0 && b < 0 ){
                    cout << "ERRO: zero elevado a expoente negativo (divisao por zero)" << endl;
                    ok = false;
                }
                else{
                    r = pow(a, b);
                    if( r != r ){   // NaN: ex. base negativa com expoente fracionario
                        cout << "ERRO: potencia sem resultado real" << endl;
                        ok = false;
                    }
                }
            }
            if( ok ) push(pilha, r);
        }
    }

    if( ok ) pop(pilha, resultado);   // sobra um unico valor: o resultado final
    liberar(pilha);
    return ok;
}

/*
 * Converte o texto digitado em numero real. Aceita sinal e ponto OU virgula
 * como separador decimal (2.5 ou 2,5). Retorna false se o texto nao for um
 * numero valido (ex.: "abc", "3x", vazio).
 */
bool lerReal(char s[], double &valor){
    int i = 0;
    int sinal = 1;
    double inteira = 0, fracao = 0, divisor = 1;
    bool temDigito = false;

    while( s[i] == ' ' || s[i] == '\t' ) i++;
    if( s[i] == '-' ){
        sinal = -1;
        i++;
    }
    else if( s[i] == '+' ) i++;

    while( ehDigito(s[i]) ){
        inteira = inteira * 10 + (s[i] - '0');
        temDigito = true;
        i++;
    }
    if( s[i] == '.' || s[i] == ',' ){
        i++;
        while( ehDigito(s[i]) ){
            fracao = fracao * 10 + (s[i] - '0');
            divisor = divisor * 10;
            temDigito = true;
            i++;
        }
    }
    while( s[i] == ' ' || s[i] == '\t' ) i++;   // espacos no final

    if( !temDigito || s[i] != '\0' ) return false;
    valor = sinal * (inteira + fracao / divisor);
    return true;
}

int main(){
    char expr[MAX_EXPR];
    char linha[MAX_EXPR];
    bool usada[NUM_LETRAS];
    double valores[NUM_LETRAS];
    Fila <Token> resultado;   // fila com a NPI
    Fila <Token> copia;       // fila auxiliar (a de cima e consumida ao mostrar)
    double valorFinal;
    bool ok = true;
    Token tk;

    cout << "=== Calculadora de expressoes (NPI) ===" << endl;
    cout << "Operadores: + - * / ^   parenteses ( )   numeros inteiros" << endl;
    cout << "Variaveis: uma letra (a-z)" << endl;
    cout << "Exemplo: 3 + ((5 * a) - (b / (3 + c)))" << endl;
    cout << "Digite a expressao: ";
    cin.getline(expr, MAX_EXPR);
    if( cin.fail() ){
        cout << "ERRO: expressao muito longa (maximo de " << MAX_EXPR - 1 << " caracteres)" << endl;
        return 1;
    }

    inicializar(resultado);
    inicializar(copia);

    // 1) Conversao para NPI (com validacao). Se der erro, o processo termina aqui.
    if( !converter(expr, resultado, usada) ){
        liberar(resultado);
        liberar(copia);
        return 1;
    }

    // Mostra a NPI. Ao mostrar, a fila e consumida, entao copiamos cada
    // elemento para a fila auxiliar, que sera usada na avaliacao.
    cout << "Expressao em NPI: ";
    while( dequeue(resultado, tk) ){
        if( tk.tipo == 'N' ) cout << tk.numero << " ";
        else cout << tk.simbolo << " ";   // variavel ou operador
        queue(copia, tk);
    }
    cout << endl;

    // 2) Pede o valor de cada variavel que aparece na expressao (uma vez so)
    for( int k = 0; k < NUM_LETRAS && ok; k++ ){
        if( usada[k] ){
            cout << "Digite o valor de " << (char) ('a' + k) << ": ";
            cin.getline(linha, MAX_EXPR);
            if( !lerReal(linha, valores[k]) ){
                cout << "ERRO: valor invalido para " << (char) ('a' + k)
                     << " (digite um numero real)" << endl;
                ok = false;
            }
        }
    }

    // 3) Avalia e mostra o resultado
    if( ok && avaliar(copia, valores, valorFinal) ){
        cout.precision(12);   // evita notacao cientifica em resultados grandes
        cout << "Resultado: " << valorFinal << endl;
    }

    liberar(resultado);
    liberar(copia);
    return ok ? 0 : 1;
}

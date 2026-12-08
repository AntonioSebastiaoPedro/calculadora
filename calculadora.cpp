#include <iostream>
#include <limits>

// Mini calculadora recursiva (C++98).
// Trabalha com números naturais (inteiros >= 0) para que a recursão
// convirja sempre para o caso base.
class Calculadora
{
public:
    int somar(int a, int b);
    int subtrair(int a, int b);
    int multiplicar(int a, int b);
    int dividir(int a, int b);
};

// Soma recursiva: a + b = (a + (b - 1)) + 1
int Calculadora::somar(int a, int b)
{
    int parcial;

    if (b == 0)
        return a;

    parcial = somar(a, b - 1);

    return parcial + 1;
}

// Subtração recursiva: a - b = (a - (b - 1)) - 1
int Calculadora::subtrair(int a, int b)
{
    int parcial;

    if (b == 0)
        return a;

    parcial = subtrair(a, b - 1);

    return parcial - 1;
}

// Multiplicação recursiva: a * b = a + a * (b - 1)
int Calculadora::multiplicar(int a, int b)
{
    int parcial;

    if (b == 0)
        return 0;

    parcial = multiplicar(a, b - 1);

    return a + parcial;
}

// Divisão inteira recursiva: a / b = 1 + (a - b) / b
int Calculadora::dividir(int a, int b)
{
    int parcial;

    if (a < b)
        return 0;

    parcial = dividir(a - b, b);

    return 1 + parcial;
}

// Lê um número natural do teclado, repetindo até a entrada ser válida.
static int lerNatural(const char *mensagem)
{
    int valor;

    while (true)
    {
        std::cout << mensagem;
        if (std::cin >> valor && valor >= 0)
            return valor;
        if (std::cin.eof())
            return -1;
        std::cout << "Valor invalido: introduza um inteiro >= 0." << std::endl;
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}

int main()
{
    Calculadora calc;
    int         opcao;
    int         a;
    int         b;

    while (true)
    {
        std::cout << std::endl
                  << "=== Mini calculadora recursiva ===" << std::endl
                  << "1) Adicao" << std::endl
                  << "2) Subtracao" << std::endl
                  << "3) Multiplicacao" << std::endl
                  << "4) Divisao inteira" << std::endl
                  << "0) Sair" << std::endl;

        opcao = lerNatural("Opcao: ");
        if (opcao == 0 || opcao == -1)
            break;
        if (opcao > 4)
        {
            std::cout << "Opcao inexistente." << std::endl;
            continue;
        }

        a = lerNatural("a = ");
        b = lerNatural("b = ");
        if (a == -1 || b == -1)
            break;

        if (opcao == 1)
            std::cout << a << " + " << b << " = " << calc.somar(a, b) << std::endl;
        else if (opcao == 2)
            std::cout << a << " - " << b << " = " << calc.subtrair(a, b) << std::endl;
        else if (opcao == 3)
            std::cout << a << " * " << b << " = " << calc.multiplicar(a, b) << std::endl;
        else if (b == 0)
            std::cout << "Erro: divisao por zero." << std::endl;
        else
            std::cout << a << " / " << b << " = " << calc.dividir(a, b) << std::endl;
    }
    std::cout << "Ate a proxima!" << std::endl;
    return 0;
}

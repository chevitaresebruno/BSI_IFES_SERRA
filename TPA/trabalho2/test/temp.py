def transformar(valor):
    # Transforma o valor de [1, 200] para [-100, 100]
    return int((valor - 1) * (200 / 199) - 100)

def extrair_inteiros_transformados(nome_arquivo):
    inteiros_transformados = []

    with open(nome_arquivo, 'r') as arquivo:
        for linha in arquivo:
            partes = linha.strip().split(' ')
            try:
                inteiro = int(partes[0])
                if 1 <= inteiro <= 200:
                    inteiro_transformado = transformar(inteiro)
                    inteiros_transformados.append(inteiro_transformado)
            except ValueError:
                continue  # ignora linhas com dados inválidos

    print(inteiros_transformados)

# Exemplo de uso:
extrair_inteiros_transformados('./arvore.txt')


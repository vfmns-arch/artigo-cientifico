# ANÁLISE EXPERIMENTAL DE UM ALGORITMO DE EXCLUSÃO MÚTUA ENTRE THREADS: UMA AVALIAÇÃO INCONCLUSIVA

## RESUMO

Este trabalho apresenta uma análise experimental de um algoritmo de exclusão mútua implementado em linguagem C utilizando a biblioteca POSIX Threads (pthreads). O objetivo foi avaliar o comportamento de cinco threads concorrentes durante operações de incremento sobre uma variável compartilhada, considerando o limite estabelecido de 100 operações.

Foram realizadas cinco execuções, cujos resultados demonstraram que o contador ultrapassou o limite previsto, atingindo valores entre 102 e 103. Os resultados indicam possíveis problemas na sincronização das threads, impossibilitando afirmar que o algoritmo garante corretamente a exclusão mútua. Portanto, a avaliação é considerada inconclusiva quanto à sua eficácia.

**Palavras-chave:** Concorrência; Threads; Exclusão mútua; Sincronização; Sistemas operacionais.

---

## 1. INTRODUÇÃO

A programação concorrente permite que múltiplas threads executem tarefas simultaneamente, compartilhando recursos computacionais. Entretanto, o acesso simultâneo a variáveis compartilhadas pode provocar condições de corrida (race conditions), comprometendo a integridade dos dados.

A exclusão mútua é um mecanismo utilizado para garantir que apenas uma thread execute determinada seção crítica por vez.

Este estudo investiga experimentalmente um algoritmo de exclusão mútua implementado em C, com cinco threads concorrentes, buscando verificar seu comportamento durante operações de incremento de uma variável compartilhada.

---

## 2. METODOLOGIA

O experimento foi desenvolvido em linguagem C, utilizando a biblioteca pthreads para criação e gerenciamento das threads.

O programa utiliza:

- Cinco threads concorrentes;
- Uma variável compartilhada denominada `count`;
- Dois vetores de sinalização para controlar a entrada na região crítica;
- Um limite esperado de 100 incrementos;
- Cinco execuções independentes.

Durante a execução, cada thread tenta acessar a região crítica e incrementar o contador. Os estados dos vetores de sinalização também são registrados para permitir a observação do comportamento da sincronização.

Os resultados foram obtidos a partir do arquivo `results.txt`, disponibilizado no repositório experimental.

---

## 3. RESULTADOS E DISCUSSÃO

A análise dos cinco testes demonstrou que o contador ultrapassou o limite esperado em todas as execuções.

### 3.1 RESULTADOS QUANTITATIVOS

A Tabela 1 apresenta os valores finais registrados em cada execução, bem como a quantidade de incrementos excedentes em relação ao limite estabelecido.

**Tabela 1 – Resultados das execuções experimentais**

| Execução | Contador final | Incrementos excedentes |
|-----------|----------------|------------------------|
| Teste 1   | 103            | 3                      |
| Teste 2   | 103            | 3                      |
| Teste 3   | 102            | 2                      |
| Teste 4   | 102            | 2                      |
| Teste 5   | 102            | 2                      |

A média dos resultados foi de **102,4 incrementos**, representando um excesso médio de **2,4 operações** em relação ao limite estabelecido.

### 3.2 GRÁFICO 1 – CONTADOR FINAL POR EXECUÇÃO

**Título:** Contador final por teste.

| Execução | Contador final |
|-----------|----------------|
| Teste 1   | 103            |
| Teste 2   | 103            |
| Teste 3   | 102            |
| Teste 4   | 102            |
| Teste 5   | 102            |

Observa-se que nenhuma execução terminou exatamente no valor esperado de 100. A repetição desse comportamento sugere que o mecanismo de controle de acesso à variável compartilhada apresenta limitações.

### 3.3 GRÁFICO 2 – OPERAÇÕES EXCEDENTES

**Título:** Incrementos além do limite.

| Execução | Incrementos excedentes |
|-----------|------------------------|
| Teste 1   | 3                      |
| Teste 2   | 3                      |
| Teste 3   | 2                      |
| Teste 4   | 2                      |
| Teste 5   | 2                      |

O gráfico demonstra que as execuções apresentaram entre duas e três operações excedentes. Embora a diferença seja pequena, ela representa uma violação do limite definido no experimento.

### 3.4 DISCUSSÃO TÉCNICA

A análise do código-fonte permite identificar um possível problema na implementação: a verificação da condição `count < 100` ocorre fora de uma região efetivamente protegida por um mecanismo de sincronização reconhecido pela linguagem.

Além disso, o incremento `++count` é realizado sobre uma variável compartilhada sem o uso de operações atômicas ou mutexes POSIX.

Consequentemente, a existência dos vetores de sinalização não é suficiente para demonstrar que todos os acessos compartilhados estão livres de condições de corrida.

Também é importante considerar que o comportamento observado pode depender do escalonamento das threads e das características do ambiente de execução.

---

## 4. CONCLUSÃO

Os experimentos realizados não permitiram comprovar a eficácia do algoritmo de exclusão mútua implementado.

As cinco execuções apresentaram resultados superiores ao limite de 100 incrementos, indicando que o mecanismo de sincronização não impediu completamente as operações excedentes.

Embora os resultados evidenciem um comportamento consistente de ultrapassagem do limite, não são suficientes, isoladamente, para determinar todas as causas do problema ou estabelecer uma avaliação definitiva das propriedades do algoritmo.

Conclui-se, portanto, que os resultados são inconclusivos quanto à garantia de exclusão mútua, mas indicam falhas na implementação experimental que precisam ser investigadas.

Como trabalhos futuros, recomenda-se:

- Realizar novos experimentos com diferentes quantidades de threads;
- Aumentar o número de execuções independentes;
- Avaliar o comportamento sob diferentes condições de escalonamento;
- Utilizar ferramentas de detecção de condições de corrida;
- Comparar a implementação com algoritmos clássicos de exclusão mútua.

---

## 5. REFERÊNCIAS

VFMNS-ARCH. *artigo-cientifico: teste de um algoritmo de exclusão de threads*. Repositório GitHub. Disponível em: https://github.com/vfmns-arch/artigo-cientifico. Acesso em: 28 nov. 2026.

POSIX. *Threads (pthreads)*. Especificação POSIX para programação concorrente.

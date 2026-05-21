# Sistema de Triagem Digital - Plataforma Blua (Care Plus)

Este projeto implementa um sistema de gerenciamento de fila de atendimento e teleconsultas, desenvolvido na linguagem C como parte da Sprint de Estruturas de Dados Aplicadas à Saúde Digital.

## Autores
* Alice Soares Lima  - RM 567371
* André Henrique Camponucci - RM 568048
* Dante Daher Garçon - RM 567727
* Gabriel Kenishi Furuzawa - RM 568245
* Jéssica Karolina Xavier Cavalcante - RM 568173
* Carlos Marques - RM 567798

## Descrição do Sistema
O software foi construído sem a utilização de bibliotecas nativas de estruturas de dados. Ele gerencia o fluxo de pacientes remotamente operando sobre duas estruturas principais criadas via Listas Encadeadas e manipulação de ponteiros:
1. Filas (FIFO): Fila Comum e Fila Emergencial para priorização de chamadas médicas baseadas em métricas vitais (BPM e SpO2).
2. Pilha (LIFO): Utilizada para a Auditoria e armazenamento do Histórico de Consultas.
3. Máquina de Estados: O fluxo do usuário é gerido por 20 telas independentes, garantindo uma navegação segura (Cadastro, Triagem, Ações Administrativas e Reinicialização).

## Como Executar (OnlineGDB)
1. Acesse [OnlineGDB](https://www.onlinegdb.com/).
2. No canto superior direito, selecione a linguagem C.
3. Copie o conteúdo do arquivo `main.c` e cole no editor principal.
4. Clique em Run (ou pressione a tecla F9).
5. Interaja com os menus numéricos diretamente pelo terminal inferior.

## Como Executar (Terminal / GCC)
```bash
gcc main.c -o sistema_careplus
./sistema_careplus
```
## Link Vídeo (Google Drive)
https://drive.google.com/file/d/1Nx8_K4h1G6lQOML2R50fy6kuiz8iaefl/view?usp=sharing

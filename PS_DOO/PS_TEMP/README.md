# Executando a aplicação
## Pré-requisitos
- Node.js na versão 23.8.0 ou similar
- npm na versão 11.1.0 ou similar
- git
## Instalação
Baixe o repositório
```shell
git clone https://github.com/lukevds/modularch.git
cd modularch
```

Instale as dependências
```shell
npm install
```

Para executar o ambiente de desenvolvimento
```shell
npm run dev
```
Em uma porta diferente
```shell
npx vite --port 3030
```

## Estrutura de diretórios
```
├── README.md
├── components.d.ts
├── env.d.ts
├── index.html
├── package-lock.json
├── package.json
    Diretório com arquivos estáticos que será copiada diretamente para o projeto compilado
├── public
│   └── favicon.ico
    Diretório com principais arquivos do projeto. Tudo definido aqui pode ser consumido
    por todos os módulos e submódulos.
├── src
        Componente ponto de entrada da aplicação. Nele podem ser incluídos elementos que estarão
        presentes por toda a aplicação. No entanto, note que redirecionamento de rotas, por exemplo,
        é melhor localizado nas configurações de roteador.
│   ├── App.vue
        Diretório com pontos de entradas de api e suas configurações, como url e headers de
        autenticação. Aqui não são feitas validações específicas de requisição.
│   ├── api
            Api para backend-admin
│   │   └── admin.ts
        Possui arquivos estáticos que serão copiados para projeto compilado sob nomes diferentes.
│   ├── assets
│   │   ├── logo.png
│   │   └── logo.svg
        Componentes cujo estado depende inteiramente ou quase inteiramente das props passadas e
        emits enviados. Finalidade é serem utilizados por views, layouts.
│   ├── components
│   │   └── README.md
        Componentes que servirão de layout. Devem possuir um RouterView. Esses componentes são o
        lugar ideal para incluir dialogs, snackbars, barras de navegação.
│   ├── layouts
│   │   └── Plain.vue
        Ponto de partida da aplicação, onde plugins e rotas são registradas. Configurações globais
        vão aqui.
│   ├── main.ts
        Módulos da aplicação. Nome do diretório do módulo deve estar em CamelCase. Dentro deste diretório 
        pode existir uma seleção dos diretórios do diretório src.
│   ├── modules
│   │   ├── ModalidadeBolsa
│   │   │   ├── api
│   │   │   │   └── modalidadeBolsa.ts
│   │   │   ├── controllers
│   │   │   │   └── modalidadeBolsa.ts
│   │   │   ├── index.ts
│   │   │   ├── layouts
│   │   │   │   └── Default.vue
│   │   │   ├── routes
│   │   │   │   └── index.ts
│   │   │   ├── types
│   │   │   │   └── modalidadeBolsa.ts
│   │   │   └── views
│   │   │       ├── Criar.vue
│   │   │       └── Listar.vue
│   │   ├── AreaTecnica
│   │   │   ├── index.ts
│   │   │   └── routes
│   │   │       └── index.ts
            Arquivo de declaração dos módulos presentes. Exporta rotas para módulo pai. Veja
            src/plugins/router.ts.
│   │   └── index.ts
        Plugins são bibliotecas que adicionam funcionalidades ao Vue.
│   ├── plugins
│   │   ├── README.md
            Registra todos os plugins.
│   │   ├── index.ts
            Gerenciamento de estado entre componentes diferentes.
│   │   ├── pinia.ts
            Rotas de navegação.
│   │   ├── router.ts
            Componentes de interface.
│   │   └── vuetify.ts
        Rotas que não pertencem a nenhum módulo.
│   ├── routes
│   │   └── index.ts
        Stores são objetos do plugin Pinia que guardam estado. São úteis, mas devem ser utilizadas
        com cautela pois não é imposta hierarquia entre elas, é fácil tornar difícil a compreensão
        do código. Prefira provide/inject.
│   ├── stores
│   │   ├── auth.ts
│   │   └── ui.ts
        Tipos são informações sobre nosso programa que facilitam sua compreensão, desenvolvimento,
        mantenebilidade. É o "formato" de uma parte do programa.
│   ├── types
│   │   └── ui.ts
        Programas gerais. Novos arquivos devem ser incluídos aqui apenas se não houver outro lugar
        apropriado para eles. Se muitos arquivos de um tipo começarem a ser incluídos aqui, é um
        bom sinal de que é apropriado criar um diretório fora do 'util' para esses arquivos.
│   ├── utils
            Regras de validação de campos de entrada de dados.
│   │   └── regras.ts
        Componentes que formam uma página específica.
│   └── views
│       └── Login.vue
├── tsconfig.app.json
├── tsconfig.json
├── tsconfig.node.json
└── vite.config.mts
```
package brunocodes.refractoring.app.view;

import java.io.File;
import java.io.FileNotFoundException;
import java.util.List;
import java.util.Scanner;
import java.util.Set;
import java.util.Stack;

import brunocodes.refractoring.app.model.Curso;
import brunocodes.refractoring.app.model.GradeCurricular;
import brunocodes.refractoring.lib.Node;


public class GerenciadorDeCursos
{
    private final GradeCurricular grade;
    private final Scanner input;

    public GerenciadorDeCursos() {
        this.grade = new GradeCurricular();
        this.input = new Scanner(System.in);
    }

    public void executar() {
        while (true) {
            mostrarMenu();
            String opcao = input.nextLine().trim();

            switch (opcao)
            {
                case "1" -> adicionarCursoViaTeclado();
                case "2" -> removerCursoViaTeclado();
                case "3" -> adicionarDependenciaViaTeclado();
                case "4" -> removerDependenciaViaTeclado();
                case "5" -> listarCursosComCiclo();
                case "6" -> listarOrdemPossivelDeCursos();
                case "7" -> lerComandosDeArquivo();
                case "8" -> {System.out.println("Saindo..."); return;}
                default -> System.out.println("Opção inválida.");
            }
        }
    }

    private void mostrarMenu() {
        System.out.println("\n--- GERENCIADOR DE CURSOS ---");
        System.out.println("1. Adicionar curso");
        System.out.println("2. Remover curso");
        System.out.println("3. Adicionar dependência entre cursos");
        System.out.println("4. Remover dependência entre cursos");
        System.out.println("5. Listar cursos com ciclo de dependência");
        System.out.println("6. Listar uma ordem possível de organizar os cursos");
        System.out.println("7. Ler comandos de arquivo");
        System.out.println("8. Sair");
        System.out.print("Escolha uma opção: ");
    }

    private void adicionarCursoViaTeclado() {
        System.out.print("Nome do curso: ");
        String nome = input.nextLine().trim();
        System.out.print("Carga horária: ");
        int carga = Integer.parseInt(input.nextLine().trim());

        Curso curso = new Curso(nome, carga);
        grade.addVertex(curso);
        System.out.println("Curso adicionado.");
    }

    private void removerCursoViaTeclado() {
        System.out.print("Nome do curso a remover: ");
        String nome = input.nextLine().trim();
        Curso curso = this.grade.findCourseByName(nome);

        if (curso != null && grade.removeVertex(curso)) {
            System.out.println("Curso removido.");
        } else {
            System.out.println("Curso não encontrado.");
        }
    }

    private void adicionarDependenciaViaTeclado() {
        System.out.print("Nome do curso pré-requisito: ");
        String origem = input.nextLine().trim();
        System.out.print("Nome do curso dependente: ");
        String destino = input.nextLine().trim();

        Curso o = new Curso(origem, 0);
        Curso d = new Curso(destino, 0);
        if(grade.addEdge(o, d, 1.0f))
            { System.out.println("Dependência adicionada."); }
        else
            { System.out.println("Cursos Não Encontrados"); }
    }

    private void removerDependenciaViaTeclado() {
        System.out.print("Nome do curso pré-requisito: ");
        String origem = input.nextLine().trim();
        System.out.print("Nome do curso dependente: ");
        String destino = input.nextLine().trim();

        Curso o = new Curso(origem, 0);
        Curso d = new Curso(destino, 0);

        if (grade.removeEdge(o, d)) {
            System.out.println("Dependência removida.");
        } else {
            System.out.println("Dependência ou cursos não encontrados.");
        }
    }

    public void listarCursosComCiclo()
    {
        Set<Stack<Node<Curso>>> ciclos = this.grade.findAllCycles();
        if (ciclos.isEmpty())
            { System.out.println("Nenhum ciclo encontrado."); }
        else
        {
            System.out.println("Ciclos encontrados:");
            for (Stack<Node<Curso>> ciclo : ciclos)
            {
                System.out.print("Ciclo: ");
                for(Node<Curso> node : ciclo)
                    { System.out.print(node + " "); }
                System.out.println("");
            }
        }
    }

    public void listarOrdemPossivelDeCursos()
    {
        try
        {
            List<Curso> ordenacao = this.grade.topologicalSort();
            System.out.println("Ordenação topológica: " + ordenacao);
        }
        catch (RuntimeException e)
        {
            System.out.println("Erro ao ordenar topologicamente: " + e.getMessage());
        }
    }

    private void lerComandosDeArquivo() {
        System.out.print("Digite o caminho do arquivo: ");
        String caminho = input.nextLine();
        this.lerComandosDeArquivo(caminho);
    }

    private void lerComandosDeArquivo(String caminho)
    {
        try (Scanner fileScanner = new Scanner(new File(caminho))) {
            while (fileScanner.hasNextLine()) {
                String linha = fileScanner.nextLine().trim();
                if (linha.isEmpty()) continue;
                executarComando(linha);
            }
            System.out.println("Comandos do arquivo executados com sucesso.");
        } catch (FileNotFoundException e) {
            System.out.println("Arquivo não encontrado: " + caminho);
        }
    }

    private void executarComando(String comando) {
        String[] partes = comando.split("\\s+");
        if (partes.length == 0) return;

        switch (partes[0]) {
            case "addCurso" -> {
                if (partes.length >= 3) {
                    String nome = partes[1];
                    int carga = Integer.parseInt(partes[2]);
                    grade.addVertex(new Curso(nome, carga));
                    System.out.println("Curso '" + nome + "' adicionado.");
                }
            }
            case "remCurso" -> {
                if (partes.length >= 2) {
                    Curso c = new Curso(partes[1], 0);
                    if (grade.removeVertex(c)) {
                        System.out.println("Curso '" + partes[1] + "' removido.");
                    } else {
                        System.out.println("Curso não encontrado.");
                    }
                }
            }
            case "addDep" -> {
                if (partes.length >= 3) {
                    Curso o = new Curso(partes[1], 0);
                    Curso d = new Curso(partes[2], 0);
                    if ( grade.addEdge(o, d, 1.0f)) {
                        System.out.println("Dependência adicionada entre '" + o.getNome() + "' -> '" + d.getNome() + "'");
                    } else {
                        System.out.println("Cursos não encontrados.");
                    }
                }
            }
            case "remDep" -> {
                if (partes.length >= 3) {
                    Curso o = new Curso(partes[1], 0);
                    Curso d = new Curso(partes[2], 0);
                    if (grade.removeEdge(o, d)) {
                        System.out.println("Dependência removida.");
                    } else {
                        System.out.println("Dependência ou cursos não encontrados.");
                    }
                }
            }
            case "listarCiclos" -> {
                this.listarCursosComCiclo();
            }
            case "listarOrdem" -> {
                this.listarOrdemPossivelDeCursos();
            }
            case "import" -> {
                this.lerComandosDeArquivo(partes[1]);
            }
            default -> System.out.println("Comando desconhecido: " + comando);
        }
    }
}

/*
 * Click nbfs://nbhost/SystemFileSystem/Templates/Licenses/license-default.txt to change this license
 */

package brunocodes;

import java.util.List;
import java.util.Set;
import java.util.Stack;

import brunocodes.refractoring.app.view.GerenciadorDeCursos;
import brunocodes.refractoring.lib.Graph;
import brunocodes.refractoring.lib.Node;


/**
 *
 * @author Bruno
 */
public class Trabalho3
{
    public static void main(String[] args)
    {
        Trabalho3.testApp();
        // Trabalho3.testLib(); // Funfando
    }

    private static void testApp()
    {
        GerenciadorDeCursos g = new GerenciadorDeCursos();
        g.executar();
    }

    private static void testLib()
    {
        Graph<Integer> graph = new Graph<>();

        // Adiciona vértices
        graph.addVertex(1);
        graph.addVertex(2);
        graph.addVertex(3);
        graph.addVertex(4);
        graph.addVertex(5);

        // Adiciona arestas (grafo acíclico, DAG)
        graph.addEdge(1, 2, 1);
        graph.addEdge(1, 3, 1);
        graph.addEdge(3, 4, 1);
        graph.addEdge(2, 4, 1);
        graph.addEdge(4, 5, 1);

        graph.addEdge(5, 2, 1); // ciclo 5->2
        graph.addEdge(4, 3, 1); // ciclo 4->3

        // Verifica ciclos
        Set<Stack<Node<Integer>>> ciclos = graph.findAllCycles();
        if (ciclos.isEmpty())
            { System.out.println("Nenhum ciclo encontrado."); }
        else
        {
            System.out.println("Ciclos encontrados:");
            for (Stack<Node<Integer>> ciclo : ciclos)
            {
                System.out.print("Ciclo: ");
                for(Node<Integer> node : ciclo)
                    { System.out.print(node + " "); }
                System.out.println("");
            }
        }

        // Testa ordenação topológica
        try
        {
            List<Integer> ordenacao = graph.topologicalSort();
            System.out.println("Ordenação topológica: " + ordenacao);
        }
        catch (RuntimeException e)
        {
            System.out.println("Erro ao ordenar topologicamente: " + e.getMessage());
        }
    }
}


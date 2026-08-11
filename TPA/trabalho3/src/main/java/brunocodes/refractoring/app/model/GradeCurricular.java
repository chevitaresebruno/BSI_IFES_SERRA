package brunocodes.refractoring.app.model;

import java.util.List;

import brunocodes.refractoring.lib.Graph;
import brunocodes.refractoring.lib.Node;


public class GradeCurricular extends Graph<Curso>
{
    public GradeCurricular()
    {
        super();
    }

    public boolean removeVertex(Curso value) {
        Node<Curso> toRemove = null;
        for (Node<Curso> node : this.conn) {
            if (node.compareTo(value) == 0) {
                toRemove = node;
                break;
            }
        }
        if (toRemove == null) return false;

        conn.remove(toRemove);
        for (Node<Curso> node : this.conn) {
            node.removeEdge(toRemove.getValue());
        }
        return true;
    }

    public Curso findCourseByName(String name)
    {
        for(Node<Curso> n : this.conn)
        {
            if(n.getValue().equals(name))
                { return n.getValue(); }
        }

        for(Node<Curso> n : this.unconn)
        {
            if(n.getValue().equals(name))
                { return n.getValue(); }
        }

        return null;
    }

    public boolean removeEdge(Curso origin, Curso destination) {
        for (Node<Curso> node : this.conn) {
            if (node.compareTo(origin) == 0) {
                return node.removeEdge(destination);
            }
        }
        return false;
    }

    public List<Node<Curso>> getConectados()
    {
        return this.conn;
    }
}


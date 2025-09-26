
#include <iostream>
#include <array>
#include <list>
#include <algorithm>
#include <optional>

// En este ejemplo cada que observes size_t, entonces se trata de un índice.


template<typename T>
struct Vertex
{
   // son los datos (enteros o cadenas, por lo pronto)
   T data;

   // lista de vecinos que guarda el ÍNDICE de los vecinos:
   std::list<size_t> neighbors;

   // le enseñamos a comparar objetos Vertex, ya que es un tipo compuesto. 
   // Lo que nos importa es comparar el campo |data| de dos objetos Vertex
   // (esta operación la requiere la función de biblioteca std::find()):
   bool operator==( const T& other ) const
   {
      return data == other;
   }
};

template<typename T, size_t SIZE>
class Graph
{
   private:
      std::array<Vertex<T>, SIZE> m_adj_list;
      size_t m_num_nodes{0};

      // devuelve el ÍNDICE en la tabla de adyacencia del nodo con valor |u|, o 
      // nada en caso de que el nodo no exista:
      std::optional<size_t> get_node_id( const T& u ) const
      {
         // find() devuelve un iterador (apuntador):
         auto it = std::find( m_adj_list.begin(), m_adj_list.end(), u );

         // si el iterador vale .end() significa que no encontró ninguna coincidencia:
         if( it == m_adj_list.end() )
            return std::nullopt;

         return std::distance( m_adj_list.begin(), it );
      }

   public:
      Graph() = default;

      bool add_vertex( const T& u )
      {
         // no aceptamos nodos duplicados:
         if( get_node_id( u ).has_value() == true )
            return false;

         m_adj_list[ m_num_nodes ].data = u;
         ++m_num_nodes;

         return true;
      }

      bool add_edge( const T& u, const T& v )
      {
         // get_node_id() devuelve un índice o "NADA":
         auto u_id = get_node_id( u );
         auto v_id = get_node_id( v );

         if( u_id.has_value() == false or v_id.has_value() == false )
            return false;

         // no aceptamos aristas duplicadas:
         if( has_edge( u, v ) )
            return false;

         m_adj_list[ u_id.value() ].neighbors.push_back( v_id.value() );
         m_adj_list[ v_id.value() ].neighbors.push_back( u_id.value() );

         return true;
      }

      void print_structure() const
      {
         std::cout << "\nGraph structure\n";

         for( size_t i = 0; i < m_num_nodes; ++i )
         {
            // para simplificar la notación:
            auto vertex = m_adj_list[i];

            std::cout << vertex.data << ": { ";
            
            if( vertex.neighbors.empty() )
            {
               std::cout << "EMPTY";
            }
            else
            {
               for( size_t id : vertex.neighbors )
               {
                  std::cout << m_adj_list[ id ].data << "->";
               }
            }
            std::cout << " }\n";
         }
      }

      bool has_edge( const T& u, const T& v ) const
      {
         // verificamos que ambos nodos existan:
         auto u_id = get_node_id( u );
         auto v_id = get_node_id( v );
         if( u_id.has_value() == false or v_id.has_value() == false )
            return false;

         // recorremos la lista de vecinos de |u| buscando a |v|:
         for( size_t neighbor_idx : m_adj_list[ u_id.value() ].neighbors )
         {
            if( neighbor_idx == v_id.value() )
            {
               return true;
            }
         }

         return false;
      }

};


int main()
{
   // grafo de enteros:
   Graph<int, 5> g;

   std::cout << "Inserting 10: " << (g.add_vertex( 10 ) ? "INSERTED" : "DUPLICATED") << "\n";
   g.add_vertex( 20 );
   g.add_vertex( 30 );
   g.add_vertex( 40 );
   std::cout << "Inserting 10: " << (g.add_vertex( 10 ) ? "INSERTED" : "DUPLICATED") << "\n";

   std::cout << "Adding edge (10,20): " << (g.add_edge( 10, 20 ) ? "ADDED" : "DOESN'T EXIST") << "\n";
   g.add_edge( 10, 30 );
   g.add_edge( 20, 30 );
   g.add_edge( 20, 30 );
   std::cout << "Adding edge (10,90): " << (g.add_edge( 10, 90 ) ? "ADDED" : "DOESN'T EXIST") << "\n";
   std::cout << "Adding edge (10,20): " << (g.add_edge( 10, 20 ) ? "ADDED" : "DUPLICATED") << "\n";

   g.print_structure();

   std::cout << "(30,10) are connected: " << (g.has_edge( 30, 10 ) ? "YES" : "NO") << "\n";
   std::cout << "(40,20) are connected: " << (g.has_edge( 40, 20 ) ? "YES" : "NO") << "\n";


   // grafo de cadenas (pueden ser palabras o frases):
   Graph<std::string, 5> gs;

   gs.add_vertex( "a" );
   gs.add_vertex( "b" );
   gs.add_vertex( "c" );

   gs.add_edge( "a", "b" ); 
   gs.add_edge( "a", "c" ); 
   gs.add_edge( "b", "c" ); 

   gs.print_structure();
}

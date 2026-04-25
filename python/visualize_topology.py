import networkx as nx
import matplotlib.pyplot as plt
import json, sys

def visualize(topology_file, path=None):
    with open(topology_file) as f:
        topo = json.load(f)

    G = nx.Graph()
    for node in topo["nodes"]:
        G.add_node(node["id"], label=f"{node['id']}\n{node['ip']}")
    
    if "links" in topo:
        for link in topo["links"]:
            G.add_edge(link["from"], link["to"], weight=link["cost"])

    pos = nx.spring_layout(G, seed=42)
    labels = nx.get_edge_attributes(G, "weight")
    node_labels = {n: d['label'] for n, d in G.nodes(data=True)}

    nx.draw(G, pos, with_labels=True, labels=node_labels,
            node_color="lightblue", node_size=1500, font_size=10)
    nx.draw_networkx_edge_labels(G, pos, edge_labels=labels)

    if path:
        path_edges = list(zip(path, path[1:]))
        nx.draw_networkx_edges(G, pos, edgelist=path_edges, edge_color="red", width=3)

    plt.title(f"Network Topology: {topology_file}")
    plt.savefig("topology_visualization.png", dpi=150, bbox_inches="tight")
    # plt.show() # Not showing in UI because it will block execution

if __name__ == "__main__":
    if len(sys.argv) < 2:
        print("Usage: python visualize_topology.py <topology_file.json>")
        sys.exit(1)
    
    visualize(sys.argv[1], path=sys.argv[2].split(",") if len(sys.argv) > 2 else None)

#include "..\Headers\Tree\TreeVis.h"

void visualizeList(const token_t* const root_p){

    assert(root_p);

    FILE* out_dot_file_p = fopen(NAME_OF_DOT_DATA_FILE, "w");

    if(out_dot_file_p == NULL){

        printError("ERROR: can't open a dot file for visualization");
    }
    static int num_of_vis = 0;
    num_of_vis++;

    char name_of_svg_file[LEN_OF_STR_BUFFER] = "";
    sprintf(name_of_svg_file, ".\\Dump\\Log\\%d.svg", num_of_vis);

    fprintf(out_dot_file_p,

    "digraph {\n"
    "\n"
    "    graph [\n"
    "        rankdir=TB,\n"
    "        nodesep=0.5,\n"
    "        ranksep=0.8,\n"
    "        bgcolor=\"#312d4b\"\n"
    "    ]\n"
    "\n"
    "    edge [\n"
    "        penwidth=5,\n"
    "        color=\"#0e6fbe\",\n"
    "    ]\n"
    "\n"
    "    node [\n"
    "        shape=Mrecord\n"
    "        style = filled\n"
    "        fillcolor = \"yellow\"\n"
    "    ]\n"

    );

    addListToVisualization(root_p, out_dot_file_p);

    endAndCompileDotFile(out_dot_file_p, name_of_svg_file, num_of_vis);
}

void addListToVisualization(const token_t* const root_p, FILE* const out_file_p){

    assert(root_p);
    assert(out_file_p);

    addTokenToVisualization(root_p, out_file_p);

    if(root_p->next_token_p == NULL){

        return;
    }

    addTreeToVisualization(root_p->next_token_p, out_file_p);
    fprintf(out_file_p, "   \"%p\"->\"%p\"\n", root_p, root_p->next_token_p);


    // addTreeToVisualization(root_p->left_p , out_file_p);
    // addTreeToVisualization(root_p->right_p, out_file_p);

    // ON_DEBUG_VIS( fprintf(out_file_p, "   \"%p\":left->\"%p\"\n" , root_p, root_p->left_p );)
    // OFF_DEBUG_VIS(fprintf(out_file_p, "   \"%p\"->\"%p\"\n"      , root_p, root_p->left_p );)
    // ON_DEBUG_VIS( fprintf(out_file_p, "   \"%p\":right->\"%p\"\n" , root_p, root_p->right_p);)
    // OFF_DEBUG_VIS(fprintf(out_file_p, "   \"%p\"->\"%p\"\n"       , root_p, root_p->right_p);)

    // fprintf(out_file_p, "   {rank=same; \"%p\"; \"%p\"}\n", root_p->left_p, root_p->left_p);
}

void addTokenToVisualization(const token_t* const root_p, FILE* const out_file_p){

    assert(root_p);
    assert(out_file_p);

    const char* node_color = getNodeColor(root_p);

    ON_DEBUG_VIS(

    fprintf(out_file_p,
    "    \"%p\" [label= \"{\n"
    "               <parent> parent = \\\"%p\\\" |\n"
    "               node type = ",
    root_p, root_p->parent_p);

    printNodeType(out_file_p, root_p->full_value);

    fprintf(out_file_p,
    "|\n               value = "
    );

    printValueOfNode(out_file_p, root_p->full_value);

    fprintf(out_file_p,
    "|\n               { <left> left = \\\"%p\\\"| pointer = \\\"%p\\\" | <right> right = \\\"%p\\\"}\n"
    "           }\", fillcolor = \"%s]\n\n",
    root_p->left_p, root_p, root_p->right_p, node_color);

    )
}

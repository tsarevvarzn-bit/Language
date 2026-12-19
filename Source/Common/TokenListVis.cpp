#include "..\..\Headers\Common\Vis.h"

void visListOfTokens(const tokens_array_t tok_array){

    assert(tok_array.first_token_p);

    FILE* out_dot_file_p = fopen(NAME_OF_DOT_DATA_FILE, "w");

    if(out_dot_file_p == NULL){

        printError("ERROR: can't open a dot file for visualization");
    }
    static int num_of_vis = 0;
    num_of_vis++;

    char name_of_svg_file[LEN_OF_STR_BUFFER] = "";
    sprintf(name_of_svg_file, ".\\Dump\\Log\\List_%d.svg", num_of_vis);

    fprintf(out_dot_file_p,

    "digraph {\n"
    "\n"
    "    graph [\n"
    "        rankdir=LR,\n"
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

    addListToVisualization(tok_array, out_dot_file_p);
    endAndCompileDotFile(out_dot_file_p, name_of_svg_file, num_of_vis);
}

void addListToVisualization(const tokens_array_t tok_array, FILE* const out_file_p){

    for(int i = 0; i < tok_array.num_of_tokens; i++){

        addTokenToVisualization(&(tok_array.first_token_p[i]), out_file_p);

        if(tok_array.num_of_tokens - i > 1){

            fprintf(out_file_p, 
                "   \"%p\"->\"%p\"\n"
                , tok_array.first_token_p + i, tok_array.first_token_p + i + 1);
        }
    }
}

void addTokenToVisualization(node_t* const node_p, FILE* const out_file_p){

    assert(out_file_p);

    const char* node_color = getNodeColor(node_p);

    fprintf(out_file_p,
    "    \"%p\" [label= \"{{\n"
    "               token_str = %d |\n"
    "               token_symbol = %d |\n"
    "               node type = ",
    node_p, node_p->position.str, node_p->position.symbol);

    printNodeType(out_file_p, node_p->full_value);
    
    fprintf(out_file_p,
    "|\n               value = \\<"
    );

    if(node_p->full_value.node_type == OPERATOR_NODE && 
      (node_p->full_value.value.operator_code == L_P_CURLY_CODE || node_p->full_value.value.operator_code == R_P_CURLY_CODE)){

        fprintf(out_file_p, "\\");
    }

    printValueOfNode(out_file_p, node_p->full_value);

    fprintf(out_file_p,
    "\\>}}\", fillcolor = \"%s\"]\n\n",
    node_color);
}

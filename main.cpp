#include <stdio.h>
#include <math.h>
#include <stdlib.h> 

#include "diff_types.h"
#include "differencator.h"

int main() {
 

    Node_d* node = CreateNode(UN_OP, SIN, NULL,
                             CreateNode(BI_OP, POW,
                                       CreateNode(VAR, 0, NULL, NULL), CreateNode(NUM, 2, NULL, NULL)));
    
    printf("Выражение: ");
    PrintExpression(node); //  sin((x ^ 2))
    printf("\n");
    
    Node_d* diff = Differentiate(node);
    printf("Производная: ");
    PrintExpression(diff); 
    // ((1 * (2 * (x ^ (1)))) * cos((x ^ 2)))
    printf("\n");

    diff = TreeSimplify(diff);
    printf("После упрощения: ");
    PrintExpression(diff);
    printf("\n");
 

    NodeDestroy(node);
    NodeDestroy(diff);
    return 0;
}
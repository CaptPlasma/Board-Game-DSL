#include "ast/ASTNode.h"
#include "ast/ASTVisitor.h"
#include "ast/DumpASTVisitor.h"

std::ostream& operator<<(std::ostream& os, const ASTNode& node) {
    DumpASTVisitor visitor(os);
    const_cast<ASTNode&>(node).accept(visitor); 
    return os;
}

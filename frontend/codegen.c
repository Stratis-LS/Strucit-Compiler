#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
#include "codegen.h"
#include "ast.h"
#include "symtable.h"


static GenResult make_result(const char *name, TypeKind type, int is_addr) {
    GenResult r;
    r.name    = strdup(name);
    r.type    = type;
    r.is_addr = is_addr;
    return r;
}

static void free_result(GenResult r) {
    free(r.name);
}


CodeGen *codegen_create(SymTable *st, FILE *out) {
    CodeGen *cg          = (CodeGen *)malloc(sizeof(CodeGen));
    cg->symtable         = st;
    cg->out              = out;
    cg->tmp_count        = 0;
    cg->label_count      = 0;
    cg->current_func     = NULL;
    cg->error_compil     = 0;
    return cg;
}

void codegen_destroy(CodeGen *cg) {
    if (!cg) return;
    free(cg->current_func);
    free(cg);
}


void codegen_emit(CodeGen *cg, const char *fmt, ...) {
    va_list args;
    fprintf(cg->out, "  ");
    va_start(args, fmt);
    vfprintf(cg->out, fmt, args);
    va_end(args);
    fprintf(cg->out, "\n");
}

void codegen_emit_label(CodeGen *cg, const char *label) {
    fprintf(cg->out, "%s:\n", label);
}

char *codegen_new_tmp(CodeGen *cg) {
    char buf[64];
    snprintf(buf, sizeof(buf), "_t%d", ++cg->tmp_count);
    return strdup(buf);
}

char *codegen_new_label(CodeGen *cg, const char *prefix) {
    char buf[64];
    snprintf(buf, sizeof(buf), "%s%d", prefix, ++cg->label_count);
    return strdup(buf);
}


const char *typekind_to_backend(TypeKind t) {
    switch (t) {
        case TYPE_INT:        return "int";
        case TYPE_VOID:       return "void";
        case TYPE_VOID_PTR:   return "void *";
        case TYPE_STRUCT_PTR: return "void *";
        case TYPE_FUNC_PTR:   return "void *";
        case TYPE_INT_PTR:    return "void *";
        default:              return "void *";
    }
}

TypeKind codegen_type_of(CodeGen *cg, ASTNode *node) {
    if (!node) return TYPE_UNKNOWN;
    switch (node->kind) {
        case NODE_INT_CONST:  return TYPE_INT;
        case NODE_IDENT: {
            Symbol *s = symtable_lookup(cg->symtable, node->sval);
            return s ? s->type : TYPE_UNKNOWN;
        }
        case NODE_BINOP: {
            TypeKind lt = codegen_type_of(cg, node->left);
            TypeKind rt = codegen_type_of(cg, node->right);
            if (lt == TYPE_STRUCT_PTR || lt == TYPE_VOID_PTR ||
                lt == TYPE_INT_PTR) {
                if (strcmp(node->sval, "-") == 0 &&
                    (rt == TYPE_STRUCT_PTR || rt == TYPE_VOID_PTR))
                    return TYPE_INT;
                return lt;
            }
            return TYPE_INT;
        }
        case NODE_UNOP:
            if (strcmp(node->sval, "*") == 0) return TYPE_VOID_PTR;
            if (strcmp(node->sval, "&") == 0) return TYPE_VOID_PTR;
            return TYPE_INT;
        case NODE_ARROW:   return TYPE_VOID_PTR;
        case NODE_SIZEOF:  return TYPE_INT;
        case NODE_ASSIGN:  return codegen_type_of(cg, node->left);
        case NODE_CALL: {
            if (node->left && node->left->kind == NODE_IDENT) {
                Symbol *s = symtable_lookup(cg->symtable,
                                            node->left->sval);
                if (s) return s->ret_type;
            }
            return TYPE_VOID_PTR;
        }
        default: return TYPE_UNKNOWN;
    }
}


void codegen_program(CodeGen *cg, ASTNode *root) {
    if (!root) return;

    ASTNode *decl = root->left;
    while (decl) {
        switch (decl->kind) {
            case NODE_EXTERN_DECL: codegen_extern_decl(cg, decl); break;
            case NODE_FUNC_DECL:   codegen_func_decl(cg, decl);   break;
            case NODE_VAR_DECL:
                fprintf(cg->out, "%s %s;\n",
                        typekind_to_backend(decl->type), decl->sval);
                break;
            default: break;
        }
        decl = decl->next;
    }
}


void codegen_extern_decl(CodeGen *cg, ASTNode *node) {
    if (!node) return;
    if (node->left) {
        fprintf(cg->out, "extern %s %s(",
                typekind_to_backend(node->type), node->sval);
        ASTNode *p = node->left;
        int first = 1;
        while (p) {
            if (!first) fprintf(cg->out, ", ");
            fprintf(cg->out, "%s", typekind_to_backend(p->type));
            if (p->sval) fprintf(cg->out, " %s", p->sval);
            first = 0;
            p = p->next;
        }
        fprintf(cg->out, ");\n");
    } else {
        fprintf(cg->out, "extern %s %s;\n",
                typekind_to_backend(node->type), node->sval);
    }
}


void codegen_func_decl(CodeGen *cg, ASTNode *node) {
    if (!node) return;

    free(cg->current_func);
    cg->current_func = strdup(node->sval);
    cg->tmp_count    = 0;
    cg->label_count  = 0;

    symtable_enter_scope(cg->symtable);

    fprintf(cg->out, "%s %s(",
            typekind_to_backend(node->type), node->sval);

    ASTNode *param = node->left;
    int first = 1;
    while (param) {
        if (!first) fprintf(cg->out, ", ");
        fprintf(cg->out, "%s %s",
                typekind_to_backend(param->type),
                param->sval ? param->sval : "");

        const char *sname = NULL;
        if (param->extra && param->extra->sval)
            sname = param->extra->sval;

        symtable_add_param(cg->symtable,
                           param->sval,
                           param->type,
                           sname);   
        first = 0;
        param = param->next;
    }
    fprintf(cg->out, ") {\n");

    ASTNode *body = node->right;
    if (body) {
        ASTNode *decl = body->left;
        while (decl) {
            fprintf(cg->out, "  %s %s;\n",
                    typekind_to_backend(decl->type), decl->sval);

            const char *sname = NULL;
            if (decl->extra && decl->extra->sval)
                sname = decl->extra->sval;

            symtable_add_var(cg->symtable,
                             decl->sval,
                             decl->type,
                             sname, 
                             0);
            decl = decl->next;
        }
        fprintf(cg->out, "\n");

        ASTNode *stmt = body->right;
        while (stmt) {
            codegen_stmt(cg, stmt);
            stmt = stmt->next;
        }
    }

    fprintf(cg->out, "}\n\n");
    symtable_leave_scope(cg->symtable);
}



/* Construit dynamiquement la chaine "a, b, c" des arguments d'un appel
   (plus de limite de taille fixe). L'appelant doit faire free(). */
static char *build_args(CodeGen *cg, ASTNode *args) {
    size_t cap = 64, len = 0;
    char *buf = (char *)malloc(cap);
    buf[0] = '\0';
    for (ASTNode *arg = args; arg; arg = arg->next) {
        GenResult ar = codegen_expr(cg, arg);
        size_t need = len + strlen(ar.name) + 3;
        if (need > cap) {
            while (need > cap) cap *= 2;
            buf = (char *)realloc(buf, cap);
        }
        if (len > 0) { memcpy(buf + len, ", ", 2); len += 2; }
        strcpy(buf + len, ar.name);
        len += strlen(ar.name);
        free_result(ar);
    }
    return buf;
}

/* Verifie qu'un appel f(...) designe une fonction declaree et respecte
   le nombre de parametres. Pour un pointeur de fonction on ne verifie rien. */
static void check_call(CodeGen *cg, ASTNode *call) {
    if (!call || !call->left || call->left->kind != NODE_IDENT) return;
    const char *name = call->left->sval;
    Symbol *s = symtable_lookup(cg->symtable, name);
    if (!s) {
        /* Declaration implicite (comme en C89, ex. malloc dans les tests
           du professeur) : simple avertissement, pas une erreur. */
        fprintf(stderr,
                "Avertissement ligne %d : fonction '%s' non déclarée "
                "(déclaration implicite)\n",
                call->left->line, name);
        return;
    }
    if (s->kind == SYM_FUNC && s->nparams >= 0) {
        int nargs = list_length(call->right);
        if (nargs != s->nparams) {
            fprintf(stderr,
                    "Erreur sémantique ligne %d : '%s' attend %d argument(s), %d fourni(s)\n",
                    call->left->line, name, s->nparams, nargs);
            cg->error_compil = 1;
        }
    }
}

static void codegen_call_stmt(CodeGen *cg, ASTNode *node) {
    if (!node || node->kind != NODE_CALL) return;

    check_call(cg, node);
    char *args_buf = build_args(cg, node->right);

    if (node->left->kind == NODE_IDENT) {
        codegen_emit(cg, "%s(%s);", node->left->sval, args_buf);
        free(args_buf);
        return;
    }

    GenResult fptr = codegen_expr(cg, node->left);
    codegen_emit(cg, "%s(%s);", fptr.name, args_buf);
    free_result(fptr);
    free(args_buf);
}

void codegen_stmt(CodeGen *cg, ASTNode *node) {
    if (!node) return;
    switch (node->kind) {
        case NODE_EXPR_STMT: {
            ASTNode *expr = node->left;


            if (expr && expr->kind == NODE_IDENT) {
                Symbol *s = symtable_lookup(cg->symtable,
                                            expr->sval);
                if (!s) {
                    fprintf(stderr,
                        "Erreur sémantique ligne %d : "
                        "identifiant '%s' non déclaré\n",
                        expr->line, expr->sval);
                        cg->error_compil = 1;
                    return;
                }

                fprintf(stderr,
                    "Avertissement : expression '%s' "
                    "sans effet ignorée\n",
                    expr->sval);
                return;
            }

            if (expr && expr->kind == NODE_CALL) {
                codegen_call_stmt(cg, expr);
                return;
            }

            /* Affectation seule */
            if (expr && expr->kind == NODE_ASSIGN) {
                GenResult r = codegen_expr(cg, expr);
                free_result(r);
                return;
            }

            /* Cas général */
            GenResult r = codegen_expr(cg, expr);
            free_result(r);
            break;
        }
        case NODE_IF:
        case NODE_IF_ELSE:   codegen_if(cg, node);     break;
        case NODE_FOR:       codegen_for(cg, node);    break;
        case NODE_WHILE:     codegen_while(cg, node);  break;
        case NODE_RETURN:    codegen_return(cg, node); break;
        case NODE_BLOCK:     codegen_block(cg, node);  break;
        default: {
            GenResult r = codegen_expr(cg, node);
            free_result(r);
            break;
        }
    }
}



void codegen_block(CodeGen *cg, ASTNode *node) {
    if (!node) return;
    symtable_enter_scope(cg->symtable);

    ASTNode *decl = node->left;
    while (decl) {
        fprintf(cg->out, "  %s %s;\n",
                typekind_to_backend(decl->type), decl->sval);

        const char *sname = NULL;
        if (decl->extra && decl->extra->sval)
            sname = decl->extra->sval;

        symtable_add_var(cg->symtable,
                         decl->sval,
                         decl->type,
                         sname,   
                         0);
        decl = decl->next;
    }

    ASTNode *stmt = node->right;
    while (stmt) {
        codegen_stmt(cg, stmt);
        stmt = stmt->next;
    }
    symtable_leave_scope(cg->symtable);
}

static int block_ends_with_return(ASTNode *stmt) {
    if (!stmt) return 0;

    ASTNode *cur = stmt;
    while (cur->next) cur = cur->next;
    if (cur->kind == NODE_RETURN) return 1;
    if (cur->kind == NODE_BLOCK)
        return block_ends_with_return(cur->right);
    return 0;
}

void codegen_if(CodeGen *cg, ASTNode *node) {
    if (!node) return;
    ASTNode *cond      = node->left;
    ASTNode *then_body = node->right;
    ASTNode *else_body = node->extra;

    if (else_body) {
        char *lelse = codegen_new_label(cg, "Lelse");
        char *lend  = codegen_new_label(cg, "Lend");

        codegen_cond(cg, cond, NULL, lelse);
        codegen_stmt(cg, then_body);

        int then_returns = block_ends_with_return(then_body);
        if (!then_returns)
            codegen_emit(cg, "goto %s;", lend);

        codegen_emit_label(cg, lelse);
        codegen_stmt(cg, else_body);


        if (!then_returns)
            codegen_emit_label(cg, lend);

        free(lelse);
        free(lend);
    } else {
        char *lend = codegen_new_label(cg, "Lend");
        codegen_cond(cg, cond, NULL, lend);
        codegen_stmt(cg, then_body);
        codegen_emit_label(cg, lend);
        free(lend);
    }
}


void codegen_for(CodeGen *cg, ASTNode *node) {
    if (!node) return;
    ASTNode *init = node->left;
    ASTNode *cond = node->right;
    ASTNode *incr = node->extra;
    ASTNode *body = node->extra2;

    char *lfor  = codegen_new_label(cg, "Lfor");
    char *ltest = codegen_new_label(cg, "Ltest");

    if (init) {
        GenResult r = codegen_expr(cg, init);
        free_result(r);
    }

    codegen_emit(cg, "goto %s;", ltest);
    codegen_emit_label(cg, lfor);
    codegen_stmt(cg, body);

    if (incr) {
        GenResult r = codegen_expr(cg, incr);
        free_result(r);
    }

    codegen_emit_label(cg, ltest);
    codegen_cond(cg, cond, lfor, NULL);

    free(lfor);
    free(ltest);
}



void codegen_while(CodeGen *cg, ASTNode *node) {
    if (!node) return;
    ASTNode *cond = node->left;
    ASTNode *body = node->right;

    char *lwhile = codegen_new_label(cg, "Lwhile");
    char *lend   = codegen_new_label(cg, "Lend");

    codegen_emit_label(cg, lwhile);
    codegen_cond(cg, cond, NULL, lend);
    codegen_stmt(cg, body);
    codegen_emit(cg, "goto %s;", lwhile);
    codegen_emit_label(cg, lend);

    free(lwhile);
    free(lend);
}


void codegen_return(CodeGen *cg, ASTNode *node) {
    if (!node) return;
    if (node->left) {
        /* Pour p->champ, codegen_expr charge la VALEUR du champ
           (et non son adresse) avant le return. */
        GenResult r = codegen_expr(cg, node->left);
        codegen_emit(cg, "return %s;", r.name);
        free_result(r);
    } else {
        codegen_emit(cg, "return;");
    }
}


GenResult codegen_expr(CodeGen *cg, ASTNode *node) {
    if (!node) return make_result("0", TYPE_INT, 0);

    switch (node->kind) {

        case NODE_INT_CONST: {
            char buf[32];
            snprintf(buf, sizeof(buf), "%d", node->ival);
            return make_result(buf, TYPE_INT, 0);
        }


        case NODE_IDENT: {
        Symbol *s = symtable_lookup(cg->symtable, node->sval);
        if (!s) {
            fprintf(stderr,
                    "Erreur sémantique ligne %d : identifiant '%s' non déclaré\n",
                    node->line, node->sval);
                    cg->error_compil = 1;
        }
        return make_result(node->sval,
                        s ? s->type : TYPE_UNKNOWN, 0);
    }

        case NODE_BINOP: {
            GenResult l = codegen_expr(cg, node->left);
            GenResult r = codegen_expr(cg, node->right);
            char *tmp   = codegen_new_tmp(cg);
            TypeKind t  = codegen_type_of(cg, node);

            fprintf(cg->out, "  %s %s;\n",
                    typekind_to_backend(t), tmp);
            codegen_emit(cg, "%s = %s %s %s;",
                         tmp, l.name, node->sval, r.name);

            free_result(l);
            free_result(r);
            GenResult res = make_result(tmp, t, 0);
            free(tmp);
            return res;
        }


        case NODE_UNOP: {
            GenResult operand = codegen_expr(cg, node->left);
            char *tmp         = codegen_new_tmp(cg);
            TypeKind t        = codegen_type_of(cg, node);

            fprintf(cg->out, "  %s %s;\n",
                    typekind_to_backend(t), tmp);
            codegen_emit(cg, "%s = %s%s;",
                         tmp, node->sval, operand.name);

            free_result(operand);
            GenResult res = make_result(tmp, t, 0);
            free(tmp);
            return res;
        }

        case NODE_ASSIGN: {

            if (node->left->kind == NODE_IDENT &&
                node->right->kind == NODE_CALL) {

                check_call(cg, node->right);
                char *args_buf = build_args(cg, node->right->right);

                const char *lname = node->left->sval;

                if (node->right->left->kind == NODE_IDENT) {
                    Symbol *s = symtable_lookup(cg->symtable,
                                                node->right->left->sval);
                    if (s && (s->type == TYPE_FUNC_PTR ||
                              s->type == TYPE_VOID_PTR) &&
                              s->kind == SYM_PARAM) {
                        codegen_emit(cg, "%s = (*%s)(%s);",
                                     lname,
                                     node->right->left->sval,
                                     args_buf);
                    } else {
                        codegen_emit(cg, "%s = %s(%s);",
                                     lname,
                                     node->right->left->sval,
                                     args_buf);
                    }
                } else {
                    GenResult fptr = codegen_expr(cg, node->right->left);
                    codegen_emit(cg, "%s = (*%s)(%s);",
                                 lname, fptr.name, args_buf);
                    free_result(fptr);
                }

                free(args_buf);
                return make_result(lname,
                                   codegen_type_of(cg, node->left), 0);
            }


            if (node->left->kind == NODE_ARROW) {
                ASTNode *ptr      = node->left->left;
                const char *field = node->left->sval;

                Symbol *s = NULL;
                if (ptr->kind == NODE_IDENT)
                    s = symtable_lookup(cg->symtable, ptr->sval);

                StructInfo *si = NULL;
                if (s && s->struct_name)
                    si = symtable_lookup_struct(cg->symtable,
                                               s->struct_name);
                if (!si) {
                    StructInfo *cur = cg->symtable->structs;
                    while (cur) {
                        if (symtable_lookup_field(cur, field)) {
                            si = cur; break;
                        }
                        cur = cur->next;
                    }
                }

                int offset = 0;
                if (si) {
                    FieldInfo *f = symtable_lookup_field(si, field);
                    if (f) offset = f->offset;
                }


                GenResult pres = codegen_expr(cg, ptr);
                char *tmp_addr = codegen_new_tmp(cg);
                fprintf(cg->out, "  void *%s;\n", tmp_addr);
                codegen_emit(cg, "%s = %s + %d;",
                             tmp_addr, pres.name, offset);

                GenResult rhs = codegen_expr(cg, node->right);

                codegen_emit(cg, "*%s = %s;", tmp_addr, rhs.name);


                free_result(pres);
                free_result(rhs);

                GenResult res = make_result(tmp_addr, TYPE_VOID_PTR, 1);
                free(tmp_addr);
                return res;
            }

            if (node->left->kind == NODE_UNOP &&
                strcmp(node->left->sval, "*") == 0) {
                GenResult rhs = codegen_expr(cg, node->right);
                GenResult lhs = codegen_expr(cg, node->left->left);
                codegen_emit(cg, "*%s = %s;", lhs.name, rhs.name);
                free_result(lhs);
                GenResult res = make_result(rhs.name, rhs.type, 0);
                free_result(rhs);
                return res;
            }


            GenResult rhs = codegen_expr(cg, node->right);
            GenResult lhs = codegen_expr(cg, node->left);
            codegen_emit(cg, "%s = %s;", lhs.name, rhs.name);
            GenResult res = make_result(lhs.name, lhs.type, 0);
            free_result(lhs);
            free_result(rhs);
            return res;
        }


        case NODE_ARROW: {
            ASTNode *ptr      = node->left;
            const char *field = node->sval;

            Symbol *s = NULL;
            if (ptr->kind == NODE_IDENT)
                s = symtable_lookup(cg->symtable, ptr->sval);

            StructInfo *si = NULL;
            if (s && s->struct_name)
                si = symtable_lookup_struct(cg->symtable,
                                           s->struct_name);
            if (!si) {
                StructInfo *cur = cg->symtable->structs;
                while (cur) {
                    if (symtable_lookup_field(cur, field)) {
                        si = cur; break;
                    }
                    cur = cur->next;
                }
            }

            int offset = 0;
            if (si) {
                FieldInfo *f = symtable_lookup_field(si, field);
                if (f) offset = f->offset;
            }

            GenResult pres = codegen_expr(cg, ptr);
            char *tmp_addr = codegen_new_tmp(cg);
            char *tmp_val  = codegen_new_tmp(cg);

            fprintf(cg->out, "  void *%s;\n", tmp_addr);
            fprintf(cg->out, "  void *%s;\n", tmp_val);

            codegen_emit(cg, "%s = %s + %d;",
                         tmp_addr, pres.name, offset);
            codegen_emit(cg, "%s = *%s;",
                         tmp_val, tmp_addr);

            free_result(pres);
            GenResult res = make_result(tmp_val, TYPE_VOID_PTR, 0);
            free(tmp_addr);
            free(tmp_val);
            return res;
        }


        case NODE_SIZEOF: {
            /* Toutes les valeurs scalaires (int, pointeurs) font 4 octets.
               sizeof(struct X) (ival == 1) = somme des champs de X. */
            int size = 4;

            if (node->ival == 1 && node->left) {
                StructInfo *si = symtable_lookup_struct(cg->symtable,
                                                        node->left->sval);
                if (!si) {
                    fprintf(stderr,
                        "Erreur sémantique ligne %d : struct '%s' inconnue\n",
                        node->line, node->left->sval);
                    cg->error_compil = 1;
                } else {
                    size = si->size;
                }
            }
            else if (node->left && node->left->kind == NODE_IDENT &&
                     node->type == TYPE_UNKNOWN &&
                     !symtable_lookup(cg->symtable, node->left->sval)) {
                fprintf(stderr,
                    "Erreur sémantique ligne %d : identifiant '%s' non déclaré\n",
                    node->line, node->left->sval);
                cg->error_compil = 1;
            }

            char buf[32];
            snprintf(buf, sizeof(buf), "%d", size);
            return make_result(buf, TYPE_INT, 0);
        }


        case NODE_CALL: {
            check_call(cg, node);
            char *args_buf = build_args(cg, node->right);

            TypeKind ret = codegen_type_of(cg, node);
            char *tmp    = codegen_new_tmp(cg);
            fprintf(cg->out, "  %s %s;\n",
                    typekind_to_backend(ret), tmp);

            if (node->left->kind == NODE_IDENT) {
                Symbol *s = symtable_lookup(cg->symtable,
                                            node->left->sval);
                if (s && (s->type == TYPE_FUNC_PTR ||
                          s->type == TYPE_VOID_PTR) &&
                          s->kind == SYM_PARAM) {
                    codegen_emit(cg, "%s = (*%s)(%s);",
                                 tmp, node->left->sval, args_buf);
                } else {
                    codegen_emit(cg, "%s = %s(%s);",
                                 tmp, node->left->sval, args_buf);
                }
            } else {
                GenResult fptr = codegen_expr(cg, node->left);
                codegen_emit(cg, "%s = (*%s)(%s);",
                             tmp, fptr.name, args_buf);
                free_result(fptr);
            }

            GenResult res = make_result(tmp, ret, 0);
            free(args_buf);
            free(tmp);
            return res;
        }

        default:
            return make_result("0", TYPE_INT, 0);
    }
}



static const char *invert_op(const char *op) {
    if (strcmp(op, "==") == 0) return "!=";
    if (strcmp(op, "!=") == 0) return "==";
    if (strcmp(op, "<")  == 0) return ">=";
    if (strcmp(op, ">")  == 0) return "<=";
    if (strcmp(op, "<=") == 0) return ">";
    if (strcmp(op, ">=") == 0) return "<";
    return "!=";
}

void codegen_cond(CodeGen *cg, ASTNode *cond,
                  const char *label_true,
                  const char *label_false) {
    if (!cond) return;

    if (cond->kind == NODE_BINOP) {

        if (strcmp(cond->sval, "&&") == 0) {
            if (label_false) {
                codegen_cond(cg, cond->left,  NULL, label_false);
                codegen_cond(cg, cond->right, NULL, label_false);
                if (label_true)
                    codegen_emit(cg, "goto %s;", label_true);
            } else if (label_true) {
                char *lf = codegen_new_label(cg, "Lfalse");
                codegen_cond(cg, cond->left,  NULL, lf);
                codegen_cond(cg, cond->right, label_true, NULL);
                codegen_emit_label(cg, lf);
                free(lf);
            }
            return;
        }

        if (strcmp(cond->sval, "||") == 0) {
            if (label_true) {
                codegen_cond(cg, cond->left,  label_true, NULL);
                codegen_cond(cg, cond->right, label_true, NULL);
                if (label_false)
                    codegen_emit(cg, "goto %s;", label_false);
            } else if (label_false) {
                char *lt = codegen_new_label(cg, "Ltrue");
                codegen_cond(cg, cond->left,  lt, NULL);
                codegen_cond(cg, cond->right, NULL, label_false);
                codegen_emit_label(cg, lt);
                free(lt);
            }
            return;
        }

        GenResult l = codegen_expr(cg, cond->left);
        GenResult r = codegen_expr(cg, cond->right);

        if (label_true) {
            codegen_emit(cg, "if (%s %s %s) goto %s;",
                         l.name, cond->sval, r.name, label_true);
        }
        if (label_false) {
            codegen_emit(cg, "if (%s %s %s) goto %s;",
                         l.name, invert_op(cond->sval),
                         r.name, label_false);
        }

        free_result(l);
        free_result(r);
    }
}
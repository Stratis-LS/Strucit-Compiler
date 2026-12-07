#ifndef SYMTABLE_H
#define SYMTABLE_H

#include "ast.h"


typedef struct FieldInfo {
    char            *name;      
    TypeKind         type;     
    int              offset;
    struct FieldInfo *next;
} FieldInfo;


typedef struct StructInfo {
    char            *name;      
    int              size;        
    FieldInfo       *fields;     
    struct StructInfo *next;
} StructInfo;



typedef enum {
    SYM_VAR,
    SYM_FUNC,
    SYM_PARAM,
} SymKind;

typedef struct Symbol {
    char          *name;        
    SymKind        kind;   
    TypeKind       type;     
    char          *struct_name;  
    int            is_extern;   

    TypeKind       ret_type;    
    int            nparams;      /* nb de parametres (-1 = inconnu) */
    struct Symbol *params; 
    struct Symbol *next;
} Symbol;


typedef struct Scope {
    Symbol       *symbols;        
    struct Scope *parent;        
} Scope;

typedef struct {
    Scope      *current;          
    StructInfo *structs;          
} SymTable;

extern int symtable_errors;   /* nb d'erreurs semantiques detectees */

SymTable  *symtable_create(void);
void       symtable_destroy(SymTable *st);

void       symtable_enter_scope(SymTable *st);
void       symtable_leave_scope(SymTable *st);

Symbol    *symtable_add_var(SymTable   *st,
                            const char *name,
                            TypeKind    type,
                            const char *struct_name,
                            int         is_extern);

Symbol    *symtable_add_func(SymTable   *st,
                             const char *name,
                             TypeKind    ret_type,
                             int         is_extern);

Symbol    *symtable_add_param(SymTable   *st,
                              const char *name,
                              TypeKind    type,
                              const char *struct_name);


Symbol    *symtable_lookup(SymTable *st, const char *name);
Symbol    *symtable_lookup_local(SymTable *st, const char *name);


StructInfo *symtable_add_struct(SymTable   *st,
                                const char *name);

FieldInfo  *symtable_add_field(StructInfo *si,
                               const char *name,
                               TypeKind    type);

StructInfo *symtable_lookup_struct(SymTable   *st,
                                   const char *name);

FieldInfo  *symtable_lookup_field(StructInfo *si,
                                  const char *name);


void        symtable_compute_offsets(StructInfo *si);
int         symtable_sizeof_type(SymTable   *st,
                                 TypeKind    type,
                                 const char *struct_name);

#endif 
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "symtable.h"


int symtable_errors = 0;

static char *xstrdup(const char *s) {
    if (!s) return NULL;
    char *d = strdup(s);
    if (!d) { fprintf(stderr, "Erreur strdup\n"); exit(1); }
    return d;
}

static void *xmalloc(size_t n) {
    void *p = malloc(n);
    if (!p) { fprintf(stderr, "Erreur malloc\n"); exit(1); }
    return p;
}



SymTable *symtable_create(void) {
    SymTable *st = (SymTable *)xmalloc(sizeof(SymTable));
    st->current  = NULL;
    st->structs  = NULL;
    symtable_enter_scope(st);
    return st;
}


static void free_symbols(Symbol *s) {
    while (s) {
        Symbol *next = s->next;
        free(s->name);
        if (s->struct_name) free(s->struct_name);
        free_symbols(s->params);
        free(s);
        s = next;
    }
}


static void free_scope(Scope *sc) {
    if (!sc) return;
    free_symbols(sc->symbols);
    free(sc);
}


static void free_fields(FieldInfo *f) {
    while (f) {
        FieldInfo *next = f->next;
        free(f->name);
        free(f);
        f = next;
    }
}


static void free_structs(StructInfo *si) {
    while (si) {
        StructInfo *next = si->next;
        free(si->name);
        free_fields(si->fields);
        free(si);
        si = next;
    }
}

void symtable_destroy(SymTable *st) {
    if (!st) return;
    while (st->current) {
        Scope *parent = st->current->parent;
        free_scope(st->current);
        st->current = parent;
    }
    free_structs(st->structs);
    free(st);
}



void symtable_enter_scope(SymTable *st) {
    Scope *sc    = (Scope *)xmalloc(sizeof(Scope));
    sc->symbols  = NULL;
    sc->parent   = st->current;
    st->current  = sc;
}

void symtable_leave_scope(SymTable *st) {
    if (!st->current) {
        fprintf(stderr, "Erreur : aucune portée à fermer\n");
        return;
    }
    Scope *sc   = st->current;
    st->current = sc->parent;
    free_scope(sc);
}

static Symbol *make_symbol(const char *name,
                           SymKind     kind,
                           TypeKind    type,
                           const char *struct_name,
                           int         is_extern) {
    Symbol *s      = (Symbol *)xmalloc(sizeof(Symbol));
    s->name        = xstrdup(name);
    s->kind        = kind;
    s->type        = type;
    s->struct_name = xstrdup(struct_name);
    s->is_extern   = is_extern;
    s->ret_type    = TYPE_UNKNOWN;
    s->nparams     = -1;
    s->params      = NULL;
    s->next        = NULL;
    return s;
}


static Symbol *insert_symbol(SymTable *st, Symbol *s) {
    if (!st->current) {
        fprintf(stderr, "Erreur : pas de portée courante\n");
        exit(1);
    }
    Symbol *existing = symtable_lookup_local(st, s->name);
    if (existing) {
        fprintf(stderr,
                "Erreur sémantique : '%s' déjà déclaré dans cette portée\n",
                s->name);
        symtable_errors++;
        free(s->name);
        if (s->struct_name) free(s->struct_name);
        free(s);
        return existing;
    }
    s->next              = st->current->symbols;
    st->current->symbols = s;
    return s;
}

Symbol *symtable_add_var(SymTable   *st,
                         const char *name,
                         TypeKind    type,
                         const char *struct_name,
                         int         is_extern) {
    Symbol *s = make_symbol(name, SYM_VAR, type, struct_name, is_extern);
    return insert_symbol(st, s);
}

Symbol *symtable_add_func(SymTable   *st,
                          const char *name,
                          TypeKind    ret_type,
                          int         is_extern) {
    Symbol *s   = make_symbol(name, SYM_FUNC,
                              TYPE_UNKNOWN, NULL, is_extern);
    s->ret_type = ret_type;
    return insert_symbol(st, s);
}

Symbol *symtable_add_param(SymTable   *st,
                           const char *name,
                           TypeKind    type,
                           const char *struct_name) {
    Symbol *s = make_symbol(name, SYM_PARAM, type, struct_name, 0);
    return insert_symbol(st, s);
}


Symbol *symtable_lookup(SymTable *st, const char *name) {
    Scope *sc = st->current;
    while (sc) {
        Symbol *s = sc->symbols;
        while (s) {
            if (strcmp(s->name, name) == 0) return s;
            s = s->next;
        }
        sc = sc->parent;
    }
    return NULL;
}

Symbol *symtable_lookup_local(SymTable *st, const char *name) {
    if (!st->current) return NULL;
    Symbol *s = st->current->symbols;
    while (s) {
        if (strcmp(s->name, name) == 0) return s;
        s = s->next;
    }
    return NULL;
}


StructInfo *symtable_add_struct(SymTable *st, const char *name) {
    if (symtable_lookup_struct(st, name)) {
        fprintf(stderr,
                "Erreur sémantique : struct '%s' déjà déclarée\n", name);
        symtable_errors++;
        return symtable_lookup_struct(st, name);
    }
    StructInfo *si = (StructInfo *)xmalloc(sizeof(StructInfo));
    si->name       = xstrdup(name);
    si->size       = 0;
    si->fields     = NULL;
    si->next       = st->structs;
    st->structs    = si;
    return si;
}

FieldInfo *symtable_add_field(StructInfo *si,
                              const char *name,
                              TypeKind    type) {
    if (symtable_lookup_field(si, name)) {
        fprintf(stderr,
                "Erreur sémantique : champ '%s' déjà déclaré dans struct '%s'\n",
                name, si->name);
        symtable_errors++;
        return symtable_lookup_field(si, name);
    }
    FieldInfo *f = (FieldInfo *)xmalloc(sizeof(FieldInfo));
    f->name      = xstrdup(name);
    f->type      = type;
    f->offset    = 0;
    f->next      = NULL;

    if (!si->fields) {
        si->fields = f;
    } else {
        FieldInfo *cur = si->fields;
        while (cur->next) cur = cur->next;
        cur->next = f;
    }
    return f;
}

StructInfo *symtable_lookup_struct(SymTable *st, const char *name) {
    StructInfo *si = st->structs;
    while (si) {
        if (strcmp(si->name, name) == 0) return si;
        si = si->next;
    }
    return NULL;
}

FieldInfo *symtable_lookup_field(StructInfo *si, const char *name) {
    FieldInfo *f = si->fields;
    while (f) {
        if (strcmp(f->name, name) == 0) return f;
        f = f->next;
    }
    return NULL;
}


int symtable_sizeof_type(SymTable   *st,
                         TypeKind    type,
                         const char *struct_name) {
    (void)st;
    (void)struct_name;
    switch (type) {
        case TYPE_INT:        return 4;
        case TYPE_VOID_PTR:   return 4;
        case TYPE_STRUCT_PTR: return 4;
        case TYPE_FUNC_PTR:   return 4;
        case TYPE_INT_PTR:    return 4;
        case TYPE_VOID:       return 0;
        default:              return 4;
    }
}


void symtable_compute_offsets(StructInfo *si) {
    int offset   = 0;
    FieldInfo *f = si->fields;
    while (f) {
        f->offset = offset;
        switch (f->type) {
            case TYPE_INT:        offset += 4; break;
            case TYPE_VOID_PTR:   offset += 4; break;
            case TYPE_STRUCT_PTR: offset += 4; break;
            case TYPE_FUNC_PTR:   offset += 4; break;
            case TYPE_INT_PTR:    offset += 4; break;
            default:              offset += 4; break;
        }
        f = f->next;
    }
    si->size = offset;
}


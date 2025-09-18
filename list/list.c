// list/list.c
// 
// Implementation for linked list.
//
// <Author>

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "list.h"

list_t *list_alloc() { 
    list_t* mylist = (list_t *) malloc(sizeof(list_t)); 
    mylist->head = NULL;
    return mylist;
}

void list_free(list_t *l) {
    if (l == NULL) return;
    
    node_t *current = l->head;
    node_t *next;
    
    while (current != NULL) {
        next = current->next;
        free(current);
        current = next;
    }
    
    l->head = NULL;
    free(l);
}

void list_print(list_t *l) {
    if (l == NULL || l->head == NULL) {
        printf("NULL\n");
        return;
    }
    
    node_t *current = l->head;
    while (current != NULL) {
        printf("%d", current->value);
        if (current->next != NULL) {
            printf("->");
        }
        current = current->next;
    }
    printf("->NULL\n");
}

char * listToString(list_t *l) {
    char* buf = (char *) malloc(sizeof(char) * 10024);
    char tbuf[20];
    buf[0] = '\0';

    if (l == NULL || l->head == NULL) {
        strcpy(buf, "NULL");
        return buf;
    }

    node_t* curr = l->head;
    while (curr != NULL) {
        sprintf(tbuf, "%d->", curr->value);
        curr = curr->next;
        strcat(buf, tbuf);
    }
    strcat(buf, "NULL");
    return buf;
}

int list_length(list_t *l) { 
    if (l == NULL || l->head == NULL) return 0;
    
    int count = 0;
    node_t *current = l->head;
    while (current != NULL) {
        count++;
        current = current->next;
    }
    return count;
}

void list_add_to_back(list_t *l, elem value) {
    if (l == NULL) return;
    
    node_t *new_node = getNode(value);
    
    if (l->head == NULL) {
        l->head = new_node;
        return;
    }
    
    node_t *current = l->head;
    while (current->next != NULL) {
        current = current->next;
    }
    
    current->next = new_node;
}

void list_add_to_front(list_t *l, elem value) {
    if (l == NULL) return;
    
    node_t *cur_node = getNode(value);
    cur_node->next = l->head;
    l->head = cur_node;
}

node_t * getNode(elem value) {
    node_t *mynode;
    mynode = (node_t *) malloc(sizeof(node_t));
    mynode->value = value;
    mynode->next = NULL;
    return mynode;
}

void list_add_at_index(list_t *l, elem value, int index) {
    if (l == NULL || index < 0) return;
    
    // If adding at index 0, add to front
    if (index == 0) {
        list_add_to_front(l, value);
        return;
    }
    
    // Get current length
    int length = list_length(l);
    
    // If index equals length, add to back
    if (index == length) {
        list_add_to_back(l, value);
        return;
    }
    
    // If index is beyond length, don't add
    if (index > length) {
        return;
    }
    
    node_t *new_node = getNode(value);
    node_t *current = l->head;
    int i;
    
    // Find the node at index-1
    for (i = 0; i < index - 1 && current != NULL; i++) {
        current = current->next;
    }
    
    if (current == NULL) {
        free(new_node);
        return;
    }
    
    // Insert new node
    new_node->next = current->next;
    current->next = new_node;
}

elem list_remove_from_back(list_t *l) { 
    if (l == NULL || l->head == NULL) return -1;
    
    // If only one node
    if (l->head->next == NULL) {
        elem value = l->head->value;
        free(l->head);
        l->head = NULL;
        return value;
    }
    
    // Find second to last node
    node_t *current = l->head;
    while (current->next->next != NULL) {
        current = current->next;
    }
    
    elem value = current->next->value;
    free(current->next);
    current->next = NULL;
    return value;
}

elem list_remove_from_front(list_t *l) { 
    if (l == NULL || l->head == NULL) return -1;
    
    node_t *old_head = l->head;
    elem value = old_head->value;
    l->head = old_head->next;
    free(old_head);
    return value;
}

elem list_remove_at_index(list_t *l, int index) { 
    if (l == NULL || l->head == NULL || index < 0) return -1;
    
    // If removing from front
    if (index == 0) {
        return list_remove_from_front(l);
    }
    
    // Find the node at index-1
    node_t *current = l->head;
    int i;
    for (i = 0; i < index - 1 && current != NULL; i++) {
        current = current->next;
    }
    
    // If index is out of bounds
    if (current == NULL || current->next == NULL) {
        return -1;
    }
    
    node_t *node_to_remove = current->next;
    elem value = node_to_remove->value;
    current->next = node_to_remove->next;
    free(node_to_remove);
    return value;
}

bool list_is_in(list_t *l, elem value) { 
    if (l == NULL || l->head == NULL) return false;
    
    node_t *current = l->head;
    while (current != NULL) {
        if (current->value == value) {
            return true;
        }
        current = current->next;
    }
    return false;
}

elem list_get_elem_at(list_t *l, int index) { 
    if (l == NULL || l->head == NULL || index < 1) return -1;  // 1-based indexing
    
    node_t *current = l->head;
    int i;
    for (i = 1; i < index && current != NULL; i++) {  // Start from 1
        current = current->next;
    }
    
    if (current == NULL) return -1;
    return current->value;
}

int list_get_index_of(list_t *l, elem value) { 
    if (l == NULL || l->head == NULL) return -1;
    
    node_t *current = l->head;
    int index = 0; 
    
    while (current != NULL) {
        if (current->value == value) {
            return index;
        }
        current = current->next;
        index++;
    }
    return -1;
}
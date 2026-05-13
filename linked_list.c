#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int data;
    struct Node *next;
} Node;

static Node *create_node(int value) {
    Node *node = (Node *)malloc(sizeof(Node));
    if (node == NULL) {
        fprintf(stderr, "malloc failed\n");
        exit(EXIT_FAILURE);
    }
    node->data = value;
    node->next = NULL;
    return node;
}

void append(Node **head, int value) {
    Node *node = create_node(value);
    if (*head == NULL) {
        *head = node;
        return;
    }
    Node *cur = *head;
    while (cur->next != NULL) {
        cur = cur->next;
    }
    cur->next = node;
}

int insert_at(Node **head, int index, int value) {
    if (index < 0) return -1;
    if (index == 0) {
        Node *node = create_node(value);
        node->next = *head;
        *head = node;
        return 0;
    }
    Node *cur = *head;
    for (int i = 0; i < index - 1 && cur != NULL; i++) {
        cur = cur->next;
    }
    if (cur == NULL) return -1;
    Node *node = create_node(value);
    node->next = cur->next;
    cur->next = node;
    return 0;
}

int delete_value(Node **head, int value) {
    Node *cur = *head;
    Node *prev = NULL;
    while (cur != NULL) {
        if (cur->data == value) {
            if (prev == NULL) {
                *head = cur->next;
            } else {
                prev->next = cur->next;
            }
            free(cur);
            return 0;
        }
        prev = cur;
        cur = cur->next;
    }
    return -1;
}

Node *find(Node *head, int value) {
    Node *cur = head;
    while (cur != NULL) {
        if (cur->data == value) return cur;
        cur = cur->next;
    }
    return NULL;
}

int update_value(Node *head, int old_value, int new_value) {
    Node *node = find(head, old_value);
    if (node == NULL) return -1;
    node->data = new_value;
    return 0;
}

void print_list(Node *head) {
    Node *cur = head;
    printf("[");
    while (cur != NULL) {
        printf("%d", cur->data);
        if (cur->next != NULL) printf(" -> ");
        cur = cur->next;
    }
    printf("]\n");
}

void free_list(Node **head) {
    Node *cur = *head;
    while (cur != NULL) {
        Node *next = cur->next;
        free(cur);
        cur = next;
    }
    *head = NULL;
}

int main(void) {
    Node *head = NULL;

    printf("== 追加节点 (Create) ==\n");
    append(&head, 10);
    append(&head, 20);
    append(&head, 30);
    append(&head, 40);
    print_list(head);

    printf("\n== 在索引 0 插入 5, 在索引 2 插入 15 (Create) ==\n");
    insert_at(&head, 0, 5);
    insert_at(&head, 2, 15);
    print_list(head);

    printf("\n== 查找值 30 (Read) ==\n");
    Node *found = find(head, 30);
    if (found != NULL) {
        printf("找到节点, 值 = %d\n", found->data);
    } else {
        printf("未找到\n");
    }

    printf("\n== 把值 20 改为 200 (Update) ==\n");
    if (update_value(head, 20, 200) == 0) {
        printf("更新成功\n");
    } else {
        printf("更新失败\n");
    }
    print_list(head);

    printf("\n== 删除值 5 (头) 和值 40 (尾) (Delete) ==\n");
    delete_value(&head, 5);
    delete_value(&head, 40);
    print_list(head);

    printf("\n== 删除一个不存在的值 999 ==\n");
    if (delete_value(&head, 999) != 0) {
        printf("未找到 999, 删除失败 (符合预期)\n");
    }
    print_list(head);

    printf("\n== 释放整个链表 ==\n");
    free_list(&head);
    print_list(head);

    return 0;
}

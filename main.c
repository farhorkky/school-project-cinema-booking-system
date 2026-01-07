/* Main program: menus and control flow (simple comments) */
//gcc -std=c11 -Wall -Wextra -Werror -I. *.c -o cinema.exe
#include <stdio.h>
#include <stdlib.h>
#include "types.h"
#include "graph.h"
#include "io.h"
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <time.h>
#include "types.h"
#include "graph.h"
#include "io.h"
#include "queue.h"
#include "admin.h"
#include "comments.h"
#include "rate.h"
#include"hashtable.h"
bool validation=true;
void adminsmenu(admin* admin, stack* s, queue* queue, graph* g, hash *H, Mhead* RT) {
if (s->front == -1 || s->front > s->top)
          creatadmin(admin, s, H);
        else {
          int d = 0;
          d = conformation(admin, s, H);
          if (d != -1) {
            int choice3 = -1;
            do {
              printf(BLUE"\n---%s Admin Services---\n"normal, admin[d].username);
              adminmenu();
              printf("Enter your choice: ");
              scanf("%d", &choice3);
              getchar();
              switch (choice3) {
                case 1:
                clear();
                  printadmins(admin, s);
                  break;
                case 2:
                clear();
                  creatadmin(admin, s, H);
                  break;
                case 3:
                clear();
                  deleteAdmin(admin, s, H);
                  break;
                  case 4:
                  clear();
                  addbackup(&H, d);
                  break;
                case 5:
                clear();
                  adminfile_LOgins();
                  printf("Press Enter to continue");
                  getchar();
                  clear();
                  break;
                case 6:
                clear();
                  adminfile_comentsandfoods();
                  printf("Press Enter to continue");
                  getchar();
                  clear();
                  break;
                case 7:
                clear();
                createmailblacklist(queue, g);
                  break;
                  case 8:
                  clear();
                  addedgebw(g);
                  break;
                case 0:
                clear();
                  printf("Returning to main menu");
                  animations();
                  ani_helper("Returning to main menu...");
                  break;
                  case 9:
                  clear();
                  display_ratings(RT);
                  getchar();
                  clear();
                  break;
                default:
                clear();
                  printf(YELLOW"Invalid choice.\n"normal);
                  break;
              }
            } while (choice3 != 0&&s->front !=-1);
          }
        }
}
void customer(node *temp, graph *g, Mhead* RT, queue*queue) {
  clear();
  int choice2 = -1;
                int idx=temp->movie_info->movie_number-1;
              int idn=(temp->movie_info->time_slot=='A')?0:(temp->movie_info->time_slot=='B')?1:2;
printf(GREEN"<---Customer found--->\n"normal);
        while (choice2 != 0) {
          customermenu(temp, idn, idx);
          printf("---customer services---\n");
          printf("Enter your choice: ");
          scanf("%d", &choice2);
          switch (choice2) {
            case 1:
            clear();
            display_helper(temp);
            printf("Press Enter to continue");
              getchar();getchar();
              clear();
            break;
            case 2:
            clear();
              temp = want_to_eat(temp, RT);
              clear();
              break;
            case 3:
            clear();
            {
              if (temp->rated) {
                ratings *r = change_rating_for_node(temp, RT);
                if (r) {
                  temp->statue = 3;
                  cffile(temp, "", RT);
                  printf(GREEN"Your rating has been updated successfully.\n"normal);
                }
              } else {
                ratings *r = add_rating(temp, RT);
                if (r) {
                  temp->statue = -3;
                  cffile(temp, "", RT);
                  temp->rated = true;
                }
              }
            }
            clear();
            break;
            case 5:
            clear();
              temp = get_comment(temp, g, RT);
              break;
              case 4:
              clear();
              printf("%s: \n",movies[idn][idx]);
              movierate(RT, temp);
              displaycomments(queue,temp);
              printf("Press Enter to continue");
              getchar();getchar();
              clear();
              break;
            case 0:
            clear();
            {
              if (!temp->rated) {
                ratings *r = add_rating(temp, RT);
                if (r) {
                  temp->statue = -3;
                  cffile(temp, "", RT);
                  temp->rated = true;
                }
              }
            }
            clear();
              printf("Returning to main menu");
              animations();
              ani_helper("RetuSrning to main menu...");
              temp = NULL;
              break;
            case 6:
            clear();
              if (temp->root) {
                int c = 0;
                printf("your comments:\n");
                int counting =0;
                inorderprint(temp->root, &counting);
                do {
                  if (c > counting || c < 0)
                    printf(YELLOW"please enter a valid number\n"normal);
                  printf("Enter the comment you want to delete (Enter 0 to cancel): ");
                  scanf("%d", &c);
                } while (c > counting || c < 0);
                if (c != 0){
                  temp->root = delete(temp->root, c);
                }
                clear();
            }
            else{
              clear();
              printf(YELLOW"there is no comments to delete\n"normal);
            }
            break;
            default:clear();printf(YELLOW"invalid choice.\n"normal);break;}}}
int main() {
  clear();
  hash *H=creat_hash_table();
  Mhead* RT=Creat_heads();
  graph *g=creatgraph();
  admin admin[MAX_ADMIN];
  stack* s = malloc(sizeof(*s));
  s->front = -1;
  s->top = -1;
  srand(time(0));
  queue* queue = NULL;
  queue = calloc(1, sizeof(*queue));
  if (!queue)
    exit(EXIT_FAILURE); 
  queue->front = queue->rear = NULL;
  node* flag = NULL;
  int x = 0, choice = -1, count = 1, minor=0;
  printf("How many customers: ");
  scanf("%d", &x);
  getchar();
  clear();
  if (x != 0)
    menu();
  for (int i = 0; i < x; i++) {
    flag = enqueue(queue, count, g, &minor);
    if (flag&& minor != -5)count++;
    else if( minor == -5){minor=0;
    continue;}
    else if (!flag){
      clear();
      printf(GREY"You have canceled the Operation.\n"normal);
      break;
    }
      clear();
  }
  while (choice != 0) {
    mainmenu(s);
    printf("Enter choice: ");
    scanf("%d", &choice);
    getchar();
    switch (choice) {
      case 1:
      clear();
      menu();
      printf("Press Enter to continue");
      getchar();
      if(x==0){
        x++;}
        clear();
      break;
      case 2:
        clear();
        displayqueue(queue);
        printf("Press Enter to continue");
        getchar();
        clear();
        break;
      case 3:
      clear();
        if (x == 0){
          menu();
          x++;
        }
        flag = enqueue(queue, count, g, &minor);
        if (flag&& minor != -5)count++;
          else if( minor == -5){minor=0; break;}
        else{
          clear();
          printf(GREY"You have canceled the Operation.\n"normal);
          break;
        }
        clear();
        break;
      case 4:
      clear();
        if (queue->front){queue->front->statue = -1;printf(GREEN"Customer #1 deleted\n"normal);count--;}
          queue->front = dequeue(queue->front);
        break;
      case 5: 
        clear();
        node* temp = find_customer(queue, g);
        if (temp) 
          customer(temp, g, RT,queue);
        break;
      case 6:
      clear();
        adminsmenu(admin, s, queue, g, H, RT);
        break;
      case 0:
      clear();
        printf("Exiting");
        ratingfile(RT);
        int total=0;
        while (queue->front) {
          total+=queue->front->price;
          queue->front->statue = 0;
          queue->front = dequeue(queue->front);
        }
        free(s);
        graph_free(g);
        free_all_ratings(RT);
        free(queue);
        freehashtable(H);
        animations();
        ani_helper("Exiting...");
        totals(total);
        return 0;
      default:
      clear();
        printf(YELLOW"Invalid choice\n"normal);
        break;
    }
  }
}


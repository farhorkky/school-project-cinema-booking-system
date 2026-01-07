/* Queue and enqueue/dequeue helpers */
#include "queue.h"
#include "io.h"
#include "comments.h"
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

bool checkEmailvalid(node* newnode) {
  int k = 0;
  int len = strlen(newnode->mail);

  for (int i = 0; i < len - 1; i++) {
    if (newnode->mail[i] == ' ') {
      printf(YELLOW"The email should not contain spaces.\n"normal);
      return false;
    }
    if (newnode->mail[0] == '@' || newnode->mail[0] == '.' ||
        newnode->mail[len - 1] == '@' || newnode->mail[len - 1] == '.') {
      printf(YELLOW"Email cannot start or end with '@' or '.'\n"normal);
      return false;
    }
    if (newnode->mail[i] == '@' &&
        ((len >= 3 && strcmp(&newnode->mail[len - 3], ".ma") == 0) ||
         (len >= 4 && strcmp(&newnode->mail[len - 4], ".com") == 0) ||
         (len >= 4 && strcmp(&newnode->mail[len - 4], ".net") == 0))) {
      k++;
    }
    for (int j = 1; j < 3; j++) {
      if ((newnode->mail[i] == '.' && newnode->mail[i - j] == '.') ||
          (newnode->mail[i] == '.' && newnode->mail[i - 1] == '@') ||
          (newnode->mail[i] == '.' && newnode->mail[i + 1] == '@')) {
        printf(YELLOW"Email contains invalid '.' or '@' pattern\n"normal);
        return false;
      }
    }
  }
  if (k == 1)
    return true;
  printf(YELLOW"Email must contain one '@' and end with '.com','.ma' or '.net'\n"normal);
  return false;
}

// Validate email length and format
bool emailvalidation(node* newnode) {
  if (strlen(newnode->mail) < 10 || strlen(newnode->mail) > 30) {
    printf(YELLOW"Email must be between 10-30 characters.\n"normal);
    return false;
  }
  return checkEmailvalid(newnode);
}

// Ensure email isn't already in queue
bool is_unique_in_queue(queue* queue, node* newnode) {
  node* ptr = queue->front;
  while (ptr != NULL) {
    if (strcmp(ptr->mail, newnode->mail) == 0) {
      printf(YELLOW"This Email is already used.\n"normal);
      return false;
    }
    ptr = ptr->link;
  }
  return true;
}

static int read_customer_age(node* newnode) {
  for (;;) {
    printf("Age: ");
    if (scanf("%d", &newnode->age) != 1) {
      while (getchar() != '\n');
      printf(YELLOW"Invalid input, try again.\n"normal);
      continue;
    }
    if (newnode->age == 0) return -1;
    if (validation&&(newnode->age < 0 || newnode->age > 120)) {
      printf(YELLOW"invalid age, please try again\n"normal);
      continue;
    }
    if (validation&&newnode->age < 5) {
      clear();
      printf(RED"You are not allowed to watch any movie\n"normal);
      return -5;
    }
    return 0;
  }
}

static void generate_ticket_code(node* newnode, queue* queue, graph* g) {
  newnode->ticket_code = (rand() % (99999 - 10000) + 10000);
  while (!is_unique_ticket(queue, newnode, g)) {
    newnode->ticket_code = (rand() % (99999 - 10000) + 10000);
  }
}

static struct seat* create_seat_from_input(void) {
  struct seat* s = malloc(sizeof(struct seat));
  if (!s) exit(EXIT_FAILURE);
  s->next = NULL;
  printf("Enter seat: ");
  scanf("%2s", s->seat_id);
  if(strcmp(s->seat_id, "0")==0)
  {
    free(s);
    return NULL;
  }
  s->seat_id[0] = toupper(s->seat_id[0]);
  return s;
} 

static void append_seat_to_seatq(struct seat_queue* q, struct seat* s) {
  if (!q->head) q->head = q->tail = s;
  else {
    q->tail->next = s;
    q->tail = s;
  }
} 

static food* create_food_from_choice(void) {
  int c = 0;
  food* newfood = malloc(sizeof(food));
  if (!newfood) exit(EXIT_FAILURE);
  newfood->link = NULL;
  while (!c) {
    printf("1. Popcorn\n2. Cola\n3. Sandwich\nWhich one?: ");
    scanf(" %d", &c);
    getchar();
    switch (c) {
      case 1:
        strcpy(newfood->food, "Popcorn");
        newfood->itsprice = 7;
        break;
      case 2:
        strcpy(newfood->food, "Cola");
        newfood->itsprice = 5;
        break;
      case 3:
        strcpy(newfood->food, "Sandwich");
        newfood->itsprice = 10;
        break;
        case 0:
        free(newfood);
        return NULL;
        break;
      default:
        printf(YELLOW"Invalid choice.\n"normal);
        c = 0;
        break;
    }
  }
  return newfood;
}

static void append_food_to_node(node* temp, food* newfood) {
  if (!temp->food_list) temp->food_list = calloc(1, sizeof(*temp->food_list));
  if (!temp->food_list->feats) temp->food_list->feats = temp->food_list->reats = newfood;
  else { temp->food_list->reats->link = newfood; temp->food_list->reats = newfood; }
}

void status(struct seat* snew) {
  if (snew->seat_id[0] >= 'B' && snew->seat_id[0] <= 'D' &&
      snew->seat_id[1] >= '2' && snew->seat_id[1] <= '4') {
    strcpy(snew->status, "<=VIP=>");
  } else {
    strcpy(snew->status, "<Regular>");
  }
} 

bool checkFromfront(node* newnode, queue* queue) {
  node* ptr = queue->front;
  while (ptr) {
    if (ptr->movie_info->movie_number == newnode->movie_info->movie_number &&
        ptr->movie_info->time_slot == newnode->movie_info->time_slot)
      return false;
    ptr = ptr->link;
  }
  return true;
}

// Count seats already booked for the requested show
int count_taken_seats(node* newnode, queue* queue, int reall) {
  reall = 0;
  node* ptr = queue->front;
  while (ptr) {
    ptr->current_seat = ptr->seatq.head;
    while (ptr->current_seat) {
      if (ptr->movie_info->movie_number == newnode->movie_info->movie_number &&
          ptr->movie_info->time_slot == newnode->movie_info->time_slot) {
        reall++;
      }
      ptr->current_seat = ptr->current_seat->next;
    }
    ptr = ptr->link;
  }
  return reall;
} 
static bool seat_helper(node* newnode, queue* queue, struct seat* snew) {
node* ptr;
    for (int i = 0; i < 2; i++) {
      ptr = (i == 1) ? newnode : (!checkFromfront(newnode, queue)) ? queue->front: NULL;
      if(!ptr){
        continue;
      }
      while (ptr != NULL) {
        ptr->current_seat = ptr->seatq.head;
        while (ptr->current_seat != NULL) {
          if ((strcmp(ptr->current_seat->seat_id, snew->seat_id) == 0)&&
              (ptr->movie_info->movie_number == newnode->movie_info->movie_number) &&
              (ptr->movie_info->time_slot == newnode->movie_info->time_slot)) {
            return false;
          }
          ptr->current_seat = ptr->current_seat->next;
        }
        ptr = ptr->link;
      }
    }
    return true;
}
// Check seat availability
bool is_seat_available(node* newnode, queue* queue, struct seat* snew) {
  if (snew->seat_id[0] >= 'A' && snew->seat_id[0] <= 'E' &&
      snew->seat_id[1] >= '1' && snew->seat_id[1] <= '5' &&
      strlen(snew->seat_id) < 3) {
    if (seat_helper(newnode, queue, snew))
    return true;
    else{
    printf(YELLOW"This seat is already taken.\n"normal);
    return false;
    }
  }
  printf(YELLOW"Invalid seat, please try again.\n"normal);
  return false;
} 

// Check if node/email is banned
bool banned(graph *g, node* newnode){
  if (!g) return true;
  if (graph_find_by_id(g, newnode->ticket_code) != NULL) return false;
  if (graph_find_by_email(g, newnode->mail) != NULL) {
    printf(YELLOW"this account is banned\n"normal);
    return false;
  }
  return true;
} 

node* clear_seats(node* temp) {
  while (temp->seatq.head != NULL) {
    temp->current_seat = temp->seatq.head;
    temp->seatq.head = temp->seatq.head->next;
    free(temp->current_seat);
  }
  temp->seatq.head = temp->seatq.tail = NULL;
  return temp;
}   

node* clear_foods(node* temp) {
  food* fptr;
  while (temp->food_list->feats != NULL) {
    fptr = temp->food_list->feats;
    temp->food_list->feats = temp->food_list->feats->link;
    free(fptr);
  }
  temp->food_list->feats = temp->food_list->reats = NULL;
  return temp;
}

// Add chosen food to customer's order
node* want_to_eat(node* temp, Mhead* RT) {
  food* newfood = create_food_from_choice();
  if(newfood){
    temp->price+=newfood->itsprice;
  append_food_to_node(temp, newfood);
  temp->statue = -2;
  cffile(temp, "", RT);
  }
  return temp;
}

// Remove node and free its resources
node* dequeue(node* ptr) {
  if (!ptr) {
    printf(YELLOW"The list is already empty\n"normal);
    return NULL;
  }
  node* temp = ptr;
  ptr = ptr->link;
  temp->link = NULL;
  if (temp->statue)
    file(temp);
  freetree(temp->root);
  free(temp->movie_info);
  if (temp->food_list) {
    temp = clear_foods(temp);
    free(temp->food_list);
  }
  if (temp->seatq.head) {
    temp = clear_seats(temp);
  }
  free(temp);
  return ptr;
}
  void display_helper(node* ptr) {
  if (!ptr) {
    printf(YELLOW"The list is already empty\n"normal);
    return;
  }
  int timeIndex = (ptr->movie_info->time_slot == 'A') ? 0 : (ptr->movie_info->time_slot == 'B') ? 1 : 2;
    int movieIndex = ptr->movie_info->movie_number - 1;
    printf("%-9s: %s\n","ID", ptr->id);
    printf("%-9s: %s\n","Movie", movies[timeIndex][movieIndex]);
    printf("%-9s: %d\n","Age", ptr->age);
    printf("%-9s: %s\n","Email", ptr->mail);
    printf("%-9s: %d %s\n","Room", ptr->movie_info->room, ptr->movie_info->time_str);
    if (ptr->food_list) {
      food* f = ptr->food_list->feats;
      if(f)
      printf("%-9s:", "Foods");
      while (f) {
        printf("  %-9s $%d\n", f->food, f->itsprice);
        if(f->link)
        printf("\t  ");
        f = f->link;
      }
    }
    int seatNum = 1;
    ptr->current_seat = ptr->seatq.head;
    while (ptr->current_seat) {
      printf("  Seat#%-2d: %s %s\n", seatNum++, ptr->current_seat->seat_id, ptr->current_seat->status);
      ptr->current_seat = ptr->current_seat->next;
    }
    printf("current price:"ORANGE" %d $\n"normal, ptr->price);
    printf("---------------------------\n");
  
}
// Show queued customers and total revenue
void displayqueue(queue* queue) {
  if (!queue->front) {
    printf(YELLOW"The list is already empty\n"normal);
    return;
  }
  int customerNum = 1, total=0;
  node* ptr = queue->front;
  while (ptr){
    total+=ptr->price;
    printf("Processing customer");
    animations();
    ani_helper("Processing customer...");
    printf(" ----Customer %d----\n", customerNum);
    display_helper(ptr);
    ptr = ptr->link;
    customerNum++;
  }
  printf("total: "BLUE"%d $"normal" |\n", total);
} 

void freePartialNode(node* n) {
  if (!n)
    return;
  if (n->movie_info)
    free(n->movie_info);
  if (n->food_list) {
    n = clear_foods(n);
    free(n->food_list);
  }
  if (n->seatq.head != NULL)
    n = clear_seats(n);
  free(n);
} 

void seatmenu(node* newnode, queue* queue) {
  struct seat* snew = malloc(sizeof(struct seat));
  char did[5][5][20] = {{"A1", "A2", "A3", "A4", "A5"},
                      {"B1", "B2", "B3", "B4", "B5"},
                      {"C1", "C2", "C3", "C4", "C5"},
                      {"D1", "D2", "D3", "D4", "D5"},
                      {"E1", "E2", "E3", "E4", "E5"}};
    for(int i=0;i<5;i++){
    for(int j=0;j<5;j++){
      strcpy(snew->seat_id, did[i][j]);
      if(!seat_helper(newnode, queue, snew))
      strcpy(did[i][j],RED "XX" normal);
      else{
      status(snew);
      if(strcmp(snew->status,"<=VIP=>")==0)
      sprintf(did[i][j],GREEN "%s" normal,snew->seat_id);
      else
      sprintf(did[i][j],ORANGE "%s" normal,snew->seat_id);
  }
}
}
  printf("(                         SCREEN                         )\n");printf("\n");
  printf("<%s>         <%s>          <%s>          <%s>         <%s>\n", did[0][0], did[0][1], did[0][2], did[0][3], did[0][4]);printf("\n");
  printf("<%s>        <=%s=>        <=%s=>        <=%s=>        <%s>\n", did[1][0], did[1][1], did[1][2], did[1][3], did[1][4]);printf("\n");
  printf("<%s>        <=%s=>        <=%s=>        <=%s=>        <%s>\n", did[2][0], did[2][1], did[2][2], did[2][3], did[2][4]);printf("\n");
  printf("<%s>        <=%s=>        <=%s=>        <=%s=>        <%s>\n", did[3][0], did[3][1], did[3][2], did[3][3], did[3][4]);printf("\n");
  printf("<%s>         <%s>          <%s>          <%s>         <%s>\n", did[4][0], did[4][1], did[4][2], did[4][3], did[4][4]);printf("\n");
  printf("NOTE:'<="GREEN"GREEN"normal"=>' VIP seats '<"ORANGE"ORANGE"normal">' Regular '"RED"XX"normal"' taken seats.\n");
  free(snew);
}

// Read seat selections and attach them to node
node* getseats(node* newnode, queue* queue, int ab) {
  for (int tj = 0; tj < ab; tj++) {
    clear();
    seatmenu(newnode, queue);
    struct seat* snew = NULL;
    do {
      if (snew) free(snew);
      snew = create_seat_from_input();
      if(!snew)
      return NULL;
    } while (validation&&!is_seat_available(newnode, queue, snew));
    status(snew);
    if(strcmp(snew->status,"<=VIP=>")==0)
    newnode->price+=10;
    else
    newnode->price+=5;
    append_seat_to_seatq(&newnode->seatq, snew);
  }
  return newnode;
} 

// Prompt and validate email
node* getemail(queue* queue, node* newnode, graph *g) {
  printf("Example@Example.(com/ma/net)\n");
  printf("Enter your Email: ");
  getchar();
  fgets(newnode->mail, sizeof(newnode->mail), stdin);
  newnode->mail[strcspn(newnode->mail, "\n")] = '\0';
  while (!banned(g, newnode) ||(validation&&(
  strcmp(newnode->mail, "0") == 0 ||
  !is_unique_in_queue(queue, newnode) || 
  !emailvalidation(newnode)))) {
      if(strcmp(newnode->mail, "0") == 0) {
    return NULL;
  }
    printf("Enter your Email again: ");
    fgets(newnode->mail, sizeof(newnode->mail), stdin);
    newnode->mail[strcspn(newnode->mail, "\n")] = '\0';
  }
  return newnode;
}
static node* agemovie(node* newnode, int index, bool isadulte) {
        if(isadulte){
          printf("Available movies for 18 and above:\n");
        for(int m=0;m<5;m++)
          printf("%d.%s\n",m+1,movies[index][m]);
        }else{
          printf("Available movies for under 18:\n");
          for(int m=5;m<8;m++)
          printf("%d.%s\n",m-4,movies[index][m]);
        }
        printf("Movie Number: ");
        for(int j=0;j<1;j++){
        printf("Movie Number: ");
        if(scanf("%d", &newnode->movie_info->movie_number)!=1){
          printf(YELLOW"Invalid input\n"normal);
          j--;
          while (getchar() != '\n');
          continue;
        }}
  return newnode;
      }
// Select movie and time
node* getmovieandtime(queue* queue, node* newnode, char d[]) {
  bool isadulte = (newnode->age<18) ? false : true;
  struct tm* t=NULL;
  t=currenttime(t);
  (void)queue;
  for (int i = 0; i < 1; i++) {
    printf("A. 7:00Am\nB. 3:00Pm\nC. 7:00Pm\n");
    printf("At What time is the movie(A,B,C)?: ");
    scanf(" %c", &newnode->movie_info->time_slot);
    newnode->movie_info->time_slot = toupper(newnode->movie_info->time_slot);
    switch (newnode->movie_info->time_slot) {
      case '0':
        freePartialNode(newnode);
        return NULL;
      case 'A': {
        strcpy(newnode->movie_info->time_str, "(7:00Am)");
        strcpy(d, "Mm");
        printf("Available movies at 7:00Am\n");
        newnode->price=13;
        agemovie(newnode, 0, isadulte);
        break;
      }
      case 'B': {
        strcpy(newnode->movie_info->time_str, "(3:00Pm)");
        strcpy(d, "An");
        printf("Available movies at 3:00Pm\n");
        newnode->price=17;
        agemovie(newnode, 1, isadulte);
        break;
      }
      case 'C': {
        strcpy(newnode->movie_info->time_str, "(7:00Pm)");
        strcpy(d, "Nn");
        printf("Available movies at 7:00Pm\n");
        newnode->price=20;
        agemovie(newnode, 2, isadulte);
        break;
      }
      default: {
        printf(YELLOW"Invalid time selection\n"normal);
        i--;
        continue;
        break;
      }
    }
  }
  int di= isadulte ? 5 : 3;
  while ((isadulte&&(newnode->movie_info->movie_number < 0 || newnode->movie_info->movie_number > 5))
        ||(!isadulte&&(newnode->movie_info->movie_number < 0 || newnode->movie_info->movie_number > 3))) {
          if(newnode->movie_info->movie_number==0){
            freePartialNode(newnode);
            return NULL;
          }
          printf(YELLOW"Wrong input"normal", select movie number(1-%d): ", di);
    for(int j=0;j<1;j++){
        if(scanf("%d", &newnode->movie_info->movie_number)!=1){
          printf(YELLOW"Invalid input\n"normal);
          j--;
          while (getchar() != '\n');
          printf("Movie Number: ");
          continue;
        }}
  }
  newnode->price+=(newnode->movie_info->movie_number==1)?10:(newnode->movie_info->movie_number==2)?14:(newnode->movie_info->movie_number==3)?9:(newnode->movie_info->movie_number==4)?6:(newnode->movie_info->movie_number==5)?12:(newnode->movie_info->movie_number==6)?11:(newnode->movie_info->movie_number==7)?17:8;
if(!isadulte){
    newnode->movie_info->movie_number+=5;
    newnode->price-= 7;
}
  return newnode;
} 

// Create a new customer and enqueue into queue
node* enqueue(queue* queue, int count,  graph *g, int* minor) {
  char d[3] = "";
  node* newnode = NULL;
  newnode = calloc(1, sizeof(node));
  newnode->movie_info = NULL;
  newnode->movie_info = calloc(1, sizeof(movie));
  if (newnode == NULL || newnode->movie_info == NULL) {
    freePartialNode(newnode);
    exit(EXIT_FAILURE);
    return NULL;
  }
  newnode->link = NULL;
  newnode->food_list = NULL;
  newnode->seatq.head = newnode->seatq.tail = NULL;
  newnode->statue = 0;
  strcpy(newnode->id, "");
  printf(GREY"To cancel the operation, Enter '0'\n"normal);
  printf("Customer #%d:\n", count);
  printf(YELLOW"under 5 years olds are note allowed to watch any movies\n"normal);
  int age_res = read_customer_age(newnode);
  if (age_res == -1) {
    freePartialNode(newnode);
    return NULL;
  }
  else if(age_res == -5) {
    *minor = -5;
    freePartialNode(newnode);
    return NULL;
  }
  clear();
  generate_ticket_code(newnode, queue, g);
  int reall = 0;
  for(int i=0;i<1;i++){
  newnode = getmovieandtime(queue, newnode, d);
  if (!newnode){
    return NULL;}
    reall = count_taken_seats(newnode, queue, 0);
    if(reall==25){
      clear();
      printf(RED"Sorry, this show is fully booked. Please choose another movie/time.\n"normal);
      i--;
    }
  }
  clear();
  newnode->movie_info->room = 101 * newnode->movie_info->movie_number;
  sprintf(newnode->id, "%s%d-%d", d, newnode->movie_info->movie_number, newnode->ticket_code);
  printf("There are %d seats available.\n", 25 - reall);
  int ab = 0;
  printf("Enter how many seats you want to book: ");
  scanf("%d", &ab);
  getchar();
  while (ab < 1 || ab > 25 - reall) {
    if (ab == 0) {
      freePartialNode(newnode);
      return NULL;
    }
    printf(YELLOW"Invalid number of seats, try again: "normal);
    scanf("%d", &ab);
    getchar();
  }
  clear();
  newnode = getseats(newnode, queue, ab);
  if(!newnode){
    freePartialNode(newnode);
    return NULL;
  }
  clear();
  newnode = getemail(queue, newnode, g);
  if(!newnode){
    freePartialNode(newnode);
    return NULL;
  }
  if (!queue->front) {
    queue->front = queue->rear = newnode;
  } else {
    queue->rear->link = newnode;
    queue->rear = newnode;
  }
  newnode->food_list = calloc(1, sizeof(*newnode->food_list));
  if (!newnode->food_list)
    exit(EXIT_FAILURE);
  newnode->food_list->feats = newnode->food_list->reats = NULL; 
  newnode->statue = 1;
  newnode->rated=false;
  file(newnode);
  return queue->rear;
} 

// Check that email/id is not banned
bool is_not_banned(graph *g, char emid[]){
  if (!g) return true;
  if (graph_find_by_email(g, emid)){
    clear();
    printf(YELLOW"this account is banned\n"normal);
    return false;
  }
  int id = atoi(emid);
  if (id != 0 && graph_find_by_id(g, id)){
    clear();
    printf(YELLOW"this account is banned\n"normal);
    return false;
  }
  return true;
}  

// Find customer by email or id
node* find_customer(queue* queue, graph *g) {
  if (!queue->front) {
    printf(YELLOW"Customers List is Empty\n"normal);
    return NULL;
  }
  node* temp = NULL;
  char emid[MAX_EMAIL];
  printf("Enter the email or last 5 digits of ID: ");
  fgets(emid, sizeof(emid), stdin);
  emid[strcspn(emid, "\n")] = '\0';
  temp = queue->front;
  printf("Searching");
  animations();
  ani_helper("searching...");
  if(!is_not_banned(g, emid))
  return NULL;
  while (temp != NULL) {
    char cusid[6];
    sprintf(cusid, "%d", temp->ticket_code);
    if (strcmp(temp->mail, emid) == 0 || strcmp(cusid, emid) == 0) 
      return temp;
    temp = temp->link;
  }
  clear();
  printf(RED"<-Customer not found->\n"normal);
  return NULL;
} 
void displaycomments(queue *queue, node *temp){
node*ptr=queue->front;
int count=0;
while(ptr){
  if((ptr->movie_info->movie_number==temp->movie_info->movie_number&&
    ptr->movie_info->time_slot==temp->movie_info->time_slot)&&(ptr->root)){
        char G[MAX_EMAIL+1];
    strcpy(G, ptr->mail);
    char* at = strchr(G, '@');
    if (at) *at='\0';
    printf("%s :\n", G);
      inorderprint(ptr->root, &count);
    }
      ptr=ptr->link;
}
if(!count)printf("No comment shown\n");
}
// Create email blacklist (ban customer)
void createmailblacklist(queue* queue, graph *g) {
  node *temp = find_customer(queue, g);
  if (temp == NULL) return;
  char G[MAX_EMAIL+1];
  strcpy(G, temp->mail);
  char* at = strchr(G, '@');
  if (at) *at='\0';

  vertex *user_v = graph_add_user(g, temp->ticket_code, temp->mail);
  if (!user_v) {
    printf(RED"Internal error: graph not initialized.\n"normal);
    return;
  }

  if (temp == queue->front) {
    queue->front->statue = -3;
    queue->front = dequeue(queue->front);
  } else {
    node *temp2 = queue->front;
    while (temp2->link != temp) temp2 = temp2->link;
    temp2->link = temp->link;
    temp->link = NULL;
    temp->statue = -3;
    temp = dequeue(temp);
  }
clear();
  if (!graph_add_edge(g->groups[0], user_v)){
    printf(YELLOW"%s was already in the banned group.\n"normal , G);
    return;
  }
  else
    graph_add_edge(user_v, g->groups[0]);
  printf(GREEN"%s has been banned successfully\n"normal, G);
} 

// Read comment, censor banned words, and insert into user's BST
node* get_comment(node* temp, graph *g, Mhead* RT) {
  char usrcoment[MAX_COMMENT + 5] = "";
  size_t f=0;
  do {
    while(getchar()!='\n');
    printf("the comment should be less than %d characters\n", MAX_COMMENT);
    printf("Enter your comment: ");
    fgets(usrcoment, sizeof(usrcoment), stdin);
    usrcoment[strcspn(usrcoment, "\n")] = '\0';
    for(size_t i=0;i<strlen(usrcoment);i++){if(usrcoment[i]==' ')f++;}
    if (strlen(usrcoment) > MAX_COMMENT) {printf("please try again, ");}
    else if(usrcoment[0]=='\0'||strcmp(usrcoment,"0")==0){clear();printf("Comment canceled\n");return temp;}
    else if(f==strlen(usrcoment))printf("Invalid input\n");
    clear();
  } while (strlen(usrcoment) > MAX_COMMENT||f==strlen(usrcoment));
    temp->statue = 2;
    cffile(temp, usrcoment, RT);
    if (g) {
      char upc[MAX_COMMENT+1];
      strcpy(upc, usrcoment);
      for (int i = 0; upc[i] != '\0'; i++) upc[i] = tolower(upc[i]);
      vertex *slot_head = (g->groups && g->groups[1]) ? g->groups[1] : NULL;
      edge *be = slot_head ? slot_head->edges : NULL;
      while (be) {
        vertex *v = be->to;
        if (v && v->type == VTYPE_BADWORD) {
          char bads[16] = "";
          strncpy(bads, v->label, sizeof(bads)-1);
          bads[sizeof(bads)-1] = '\0';
          for (int k = 0; bads[k] != '\0'; k++) bads[k] = tolower(bads[k]);
          size_t blen = strlen(bads);
          if (blen > 0 && blen <= strlen(usrcoment)) {
            for (size_t i = 0; i <= strlen(usrcoment) - blen; i++) {
              if (strncmp(&upc[i], bads, blen) == 0) {
                for (size_t k = i; k < i + blen; k++) usrcoment[k] = '*';
              }}}}
        be = be->next;}}
        clear();
printf("%s posted!\n", usrcoment);
    temp->root = bst(temp->root, usrcoment);
    return temp;
} 

// Ensure ticket is unique and not banned
bool is_unique_ticket(queue* queue, node* newnode, graph *g) {
  node* ptr = queue->front;
  while (ptr != NULL) {
    if (ptr->ticket_code == newnode->ticket_code || !banned(g, newnode))
      return false;
    ptr = ptr->link;
  }
  return true;
} 

#define SCREEN_WIDTH 80
#define SCREEN_HEIGHT 25
#define SCREEN_CELLS (SCREEN_WIDTH * SCREEN_HEIGHT)

int cursor = 0;

/*Prototipos de las funciones*/
void clear_screen(void);
void print(const char *text);

/*Debe quedar al principio del kernel*/
void kernel_main(void)
{
   clear_screen();

   /*print("ChildeOS");
   print(" funciona!");*/
   int i;
   for (i = 0; i < 30; i++)
   {
       print("probando scroll\n");
   }

   for (;;)
   {
   }

}

void clear_screen(void)
{
   char *video = (char *)0xB8000;
   int i;
   for (i = 0; i < SCREEN_CELLS; i++)
   {
       video[2 * i] = ' ';
       video[2 * i + 1] = 0x0F;
   }
   cursor = 0;
} 

void scroll(void)
{
   char *video = (char *)0xB8000;
   int i;

   for (i=0; i < SCREEN_CELLS - SCREEN_WIDTH; i++)
   {
      video[2 * i] = video[2 * (i + SCREEN_WIDTH)];
      video[2 * i + 1] = video[2 * (i + SCREEN_WIDTH) + 1];
   }
   
   for (i = SCREEN_CELLS - SCREEN_WIDTH; i < SCREEN_CELLS; i++)
   {
       video[2 * i] = ' ';
       video[2 * i + 1] = 0x0F;
   }
   cursor -= SCREEN_WIDTH;
}

void print(const char *text)
{
   char *video = (char *)0xB8000;
   int i;

   for (i = 0; text[i] != '\0'; i++)
   {
      if (text[i] == '\n')
      {
         cursor += SCREEN_WIDTH - (cursor % SCREEN_WIDTH);  
      }
      else
      {
          video[2 * cursor] = text[i];
          video[2 * cursor + 1] = 0x0F;
          
          cursor++;
      }
      if (cursor >= SCREEN_CELLS)
      {
          scroll();
      }
   }
}




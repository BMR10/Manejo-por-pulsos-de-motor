// CONFIG
//Creado 06/2025
//Brian Michel Ramirez Diez
//Modulador de ancho de pulso para el manejo de velocidad de motrores
#include <16f887.h>
#device  adc=10   //Especifica el convertidor   
#fuses   INTRC_IO,FCMEN,IESO        //fuses de osilador
#fuses   NOWDT,NOBROWNOUT,PUT,MCLR,NODEBUG,NOLVP //fuses de reset
#fuses   NOPROTECT,NOCPD,NOWRT      //fuses de seguridad

#use delay(clock=4000000)

#include <lcd.c>

void derecha(long cont){
   if(input(PIN_A2)){// full pass
      do{
      output_C(0x03);
      delay_ms(25);
      output_C(0x6);
      delay_ms(25);
      output_C(0x0C);
      delay_ms(25);
      output_C(0x09);
      delay_ms(25);
      lcd_gotoxy(0,0);
      printf(lcd_putc, "Full Der");
      cont--;
      if(cont>0){
         lcd_gotoxy(12,0);
         printf(lcd_putc, "1/2");
      }
      }while(cont>0);
   }
   else{  // half pass
      do{
      output_C(0x03);
      delay_ms(25);
      output_C(0x07);
      delay_ms(25);
      output_C(0x06);
      delay_ms(25);
      output_C(0x0E);
      delay_ms(25);
      output_C(0x0C);
      delay_ms(25);
      output_C(0x0D);
      delay_ms(25);
      output_C(0x09);
      delay_ms(25);
      output_C(0x0B);
      delay_ms(25);
      lcd_gotoxy(2,0);
      printf(lcd_putc, "Half Der");
      cont--;
      if(cont>0){
         lcd_gotoxy(12,0);
         printf(lcd_putc, "1/2");
      }
      }while(cont>0);
   }
}

void izquierda(cont){
   if(input(PIN_A2)){//full pass
      do{
      output_C(0x0C);
      delay_ms(25);
      output_C(0x06);
      delay_ms(25);
      output_C(0x03);
      delay_ms(25);
      output_C(0x09);
      delay_ms(25);
      lcd_gotoxy(0,0);
      printf(lcd_putc, "Full Izq");
      cont--;
      if(cont>0){
         lcd_gotoxy(12,0);
         printf(lcd_putc, "1/2");
      }
      }while(cont>0);
   }
   else{//half pass
      do{
      output_C(0x0C);
      delay_ms(25);
      output_C(0x0E);
      delay_ms(25);
      output_C(0x06);
      delay_ms(25);
      output_C(0x07);
      delay_ms(25);
      output_C(0x03);
      delay_ms(25);
      output_C(0x0B);
      delay_ms(25);
      output_C(0x09);
      delay_ms(25);
      output_C(0x0D);
      delay_ms(25);
      lcd_gotoxy(0,0);
      printf(lcd_putc, "Half Izq");
      cont--;
      if(cont>0){
         lcd_gotoxy(12,0);
         printf(lcd_putc, "1/2");
      }
      }while(cont>0);
   }
}

void main(){
   lcd_init();
   set_tris_A(0xff);
   set_tris_C(0x00);
   output_C(0x00);
   printf(lcd_putc, "\fEstado del Motor");
   
   while(1){
      while(input(PIN_A0) && !input(PIN_A1)){// derecha
         derecha(1);
      }
      while(!input(PIN_A0) && input(PIN_A1)){ // izquierda
         izquierda(1); 
      }
      while(input(PIN_A0) && input(PIN_A1)){ //freno y botones
         if(!input(PIN_A4) && input(PIN_A5)){//izquierda 1 y 1/2 vuelta
            izquierda(75); // envia el vaolr para una vuelta y media
         }
         else if (input(PIN_A4) && !input(PIN_A5)){//derecha 1 y 1/2 vuelta
            derecha(75); // envia el vaolr para una vuelta y media
         }
         else{
         output_C(0x00);
      lcd_gotoxy(0,0);
      printf(lcd_putc, "  En espera");
         }
      }
      if(!input(PIN_A0) && !input(PIN_A1))
      {
      output_C(0x00);
      lcd_gotoxy(0,0);
      printf(lcd_putc, "   Apagado");
      }
   }
}

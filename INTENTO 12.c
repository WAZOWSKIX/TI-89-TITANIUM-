#include <tigcclib.h>
#include <math.h>

#define SQRT3 1.7320508f

typedef struct { float re, im; } Cpx;
typedef struct { float mag, ang; } Fasor;

int tipo_valor = 0;
int tipo_entrada = 0;
int tipo_conexion = 0;

Cpx a, a2;

// Prototipos
void menu_principal(void);
void convertir_a_simetrica(void);
void convertir_a_real(void);
void menu_configuracion(void);
Cpx leer_fasor(const char *);
void mostrar_fasor(const char *, Cpx);
int confirmar_matriz_directa(void);
int confirmar_matriz_inversa(void);
float c_abs(Cpx);
float wrap_deg(float);
Fasor to_polar(Cpx);
Cpx from_polar(float, float);
Cpx c_add(Cpx, Cpx);
Cpx c_mul(Cpx, Cpx);
Cpx c_scale(Cpx, float);
Cpx fase_a_secuencia(Cpx, int, int);

// Punto de entrada principal
void _main(void) {
  a.re = -0.5f;  a.im =  0.8660254f;
  a2.re = -0.5f; a2.im = -0.8660254f;
  menu_principal();
}

// Funciones complejas
float c_abs(Cpx z) {
  return sqrt(z.re*z.re + z.im*z.im);
}

float wrap_deg(float ang) {
  while (ang < -180.0f) ang += 360.0f;
  while (ang > 180.0f) ang -= 360.0f;
  return ang;
}

Fasor to_polar(Cpx z) {
  Fasor f;
  f.mag = c_abs(z);
  f.ang = wrap_deg(atan2(z.im, z.re) * 180.0f / 3.14159265f);
  return f;
}

Cpx from_polar(float mag, float ang) {
  Cpx z;
  float rad;
  rad = ang * 3.14159265f / 180.0f;
  z.re = mag * cos(rad);
  z.im = mag * sin(rad);
  return z;
}

Cpx c_add(Cpx a, Cpx b) {
  Cpx r;
  r.re = a.re + b.re;
  r.im = a.im + b.im;
  return r;
}

Cpx c_mul(Cpx a, Cpx b) {
  Cpx r;
  r.re = a.re*b.re - a.im*b.im;
  r.im = a.re*b.im + a.im*b.re;
  return r;
}

Cpx c_scale(Cpx z, float k) {
  Cpx r;
  r.re = z.re * k;
  r.im = z.im * k;
  return r;
}

Cpx fase_a_secuencia(Cpx z, int tipo, int secuencia) {
  Fasor f;
  f = to_polar(z);
  f.mag = f.mag / SQRT3;

  if (tipo == 0) {
    if (secuencia == 1) f.ang = wrap_deg(f.ang - 30.0f);
    if (secuencia == 2) f.ang = wrap_deg(f.ang + 30.0f);
  } else {
    if (secuencia == 1) f.ang = wrap_deg(f.ang + 30.0f);
    if (secuencia == 2) f.ang = wrap_deg(f.ang - 30.0f);
  }

  return from_polar(f.mag, f.ang);
}

// Entrada de fasores
Cpx leer_fasor(const char *etiqueta) {
  char buf[20];
  float mag, ang;
  Cpx z;
  clrscr();
  printf("Ingresar %s\n", etiqueta);
  printf("Magnitud:\n");
  gets(buf);
  sscanf(buf, "%f", &mag);
  printf("Ángulo (°):\n");
  gets(buf);
  sscanf(buf, "%f", &ang);
  z = from_polar(mag, ang);
  return z;
}

// Impresión polar con 4 decimales
void mostrar_fasor(const char *etq, Cpx z) {
  Fasor f;
  f = to_polar(z);
  printf("%s = %.4f ? %.4f°\n", etq, f.mag, f.ang);
}

// Matrices
int confirmar_matriz_directa(void) {
  clrscr();
  printf("Matriz Directa:\n");
  printf("(1/3) · [ 1  1  1 ]\n");
  printf("        [ 1  a  a²]\n");
  printf("        [ 1 a²  a ]\n");
  printf("\na = 1 ? 120°\n");
  printf("a² = 1 ? 240°\n");
  printf("\n¿Aplicar matriz?\n[Enter=Sí] [Esc=No]");
  return ngetchx() != KEY_ESC;
}

int confirmar_matriz_inversa(void) {
  clrscr();
  printf("Matriz Inversa:\n");
  printf("[ 1  1  1 ]\n");
  printf("[ 1  a  a²]\n");
  printf("[ 1 a²  a ]\n");
  printf("\na = 1 ? 120°\n");
  printf("a² = 1 ? 240°\n");
  printf("\n¿Aplicar matriz?\n[Enter=Sí] [Esc=No]");
  return ngetchx() != KEY_ESC;
}

// Conversión real ? simétrica con opción didáctica
void convertir_a_simetrica(void) {
  Cpx Va, Vb, Vc, V0, V1, V2, V0f, V1f, V2f;
  int tecla;
  if (!confirmar_matriz_directa()) return;

  if (tipo_entrada == 0) {
    Va = leer_fasor("Va (fase)");
    Vb = leer_fasor("Vb (fase)");
    Vc = leer_fasor("Vc (fase)");
  } else {
    Va = leer_fasor("Vab (línea)");
    Vb = leer_fasor("Vbc (línea)");
    Vc = leer_fasor("Vca (línea)");
  }

  V0 = c_scale(c_add(c_add(Va, Vb), Vc), 1.0f/3.0f);
  V1 = c_scale(c_add(Va, c_add(c_mul(a,Vb), c_mul(a2,Vc))), 1.0f/3.0f);
  V2 = c_scale(c_add(Va, c_add(c_mul(a2,Vb), c_mul(a,Vc))), 1.0f/3.0f);

  clrscr();
  printf("Componentes Simétricas:\n");
  mostrar_fasor("V0", V0);
  mostrar_fasor("V1", V1);
  mostrar_fasor("V2", V2);
  if (tipo_entrada == 1) {
    printf("\n¿Llevar a fase?\n[Enter=Sí] [Esc=No]");
    tecla = ngetchx();
    if (tecla != KEY_ESC) {
      V0f = fase_a_secuencia(V0, tipo_valor, 0);
      V1f = fase_a_secuencia(V1, tipo_valor, 1);
      V2f = fase_a_secuencia(V2, tipo_valor, 2);

      clrscr();
      printf("Convertidos a fase:\n");
      mostrar_fasor("V0f", V0f);
      mostrar_fasor("V1f", V1f);
      mostrar_fasor("V2f", V2f);
    }
  }

  printf("\n[Enter=Continuar]");
  ngetchx();
}
// Conversión simétrica ? real
void convertir_a_real(void) {
  Cpx V0, V1, V2, Va, Vb, Vc;
  int tecla;
  if (!confirmar_matriz_inversa()) return;

  V0 = leer_fasor("V0");
  V1 = leer_fasor("V1");
  V2 = leer_fasor("V2");

  Va = c_add(c_add(V0, V1), V2);
  Vb = c_add(c_add(V0, c_mul(a,V1)), c_mul(a2,V2));
  Vc = c_add(c_add(V0, c_mul(a2,V1)), c_mul(a,V2));

  clrscr();
  printf("Valores reconstruidos (línea):\n");
  mostrar_fasor("Va", Va);
  mostrar_fasor("Vc", Vb);  // ? corregido
  mostrar_fasor("Vb", Vc);  // ? corregido

  if (tipo_entrada == 1) {
    printf("\n¿Llevar a fase?\n[Enter=Sí] [Esc=No]");
    tecla = ngetchx();
    if (tecla != KEY_ESC) {
      V0 = fase_a_secuencia(V0, tipo_valor, 0);
      V1 = fase_a_secuencia(V1, tipo_valor, 1);
      V2 = fase_a_secuencia(V2, tipo_valor, 2);

      Va = c_add(c_add(V0, V1), V2);
      Vb = c_add(c_add(V0, c_mul(a,V1)), c_mul(a2,V2));
      Vc = c_add(c_add(V0, c_mul(a2,V1)), c_mul(a,V2));

      clrscr();
      printf("Convertidos a fase:\n");
      mostrar_fasor("Va", Va);
      mostrar_fasor("Vc", Vb);  // ? corregido
      mostrar_fasor("Vb", Vc);  // ? corregido
    }
  }

  printf("\n[Enter=Continuar]");
  ngetchx();
}

// Menú de configuración
void menu_configuracion(void) {
  int sel, tecla;
  char *opciones[3];
  opciones[0] = "Tipo de valor";
  opciones[1] = "Tipo de entrada";
  opciones[2] = "Tipo de conexión";
  sel = 0;

  while (1) {
    clrscr();
    printf("Configuración actual:\n");
    printf("Valor: %s\n", tipo_valor==0 ? "Voltaje" : "Corriente");
    printf("Entrada: %s\n", tipo_entrada==0 ? "Fase" : "Línea");
    printf("Conexión: %s\n", tipo_conexion==0 ? "Estrella (Y)" : "Delta (?)");
    printf("\nOpciones:\n");

    if (sel==0) printf(" > %s\n", opciones[0]); else printf("   %s\n", opciones[0]);
    if (sel==1) printf(" > %s\n", opciones[1]); else printf("   %s\n", opciones[1]);
    if (sel==2) printf(" > %s\n", opciones[2]); else printf("   %s\n", opciones[2]);

    printf("\n[Enter=Editar] [Esc=Volver]");
    tecla = ngetchx();
    if (tecla == KEY_UP) sel = (sel+2)%3;
    else if (tecla == KEY_DOWN) sel = (sel+1)%3;
    else if (tecla == KEY_ENTER) {
      if (sel==0) tipo_valor = 1 - tipo_valor;
      else if (sel==1) tipo_entrada = 1 - tipo_entrada;
      else if (sel==2) tipo_conexion = 1 - tipo_conexion;
    } else if (tecla == KEY_ESC) return;
  }
}

// Menú principal
void menu_principal(void) {
  int sel, tecla;
  char *opciones[4];
  opciones[0] = "Configurar entrada";
  opciones[1] = "Real ? Simétrica";
  opciones[2] = "Simétrica ? Real";
  opciones[3] = "Salir";
  sel = 0;

  while (1) {
    clrscr();
    printf("Simulador Fortescue\n\n");

    if (sel==0) printf(" > %s\n", opciones[0]); else printf("   %s\n", opciones[0]);
    if (sel==1) printf(" > %s\n", opciones[1]); else printf("   %s\n", opciones[1]);
    if (sel==2) printf(" > %s\n", opciones[2]); else printf("   %s\n", opciones[2]);
    if (sel==3) printf(" > %s\n", opciones[3]); else printf("   %s\n", opciones[3]);

    printf("\n[Enter=Seleccionar] [Esc=Salir]");
    tecla = ngetchx();
    if (tecla == KEY_UP) sel = (sel+3)%4;
    else if (tecla == KEY_DOWN) sel = (sel+1)%4;
    else if (tecla == KEY_ENTER) {
      if (sel==0) menu_configuracion();
      else if (sel==1) convertir_a_simetrica();
      else if (sel==2) convertir_a_real();
      else if (sel==3) return;
    } else if (tecla == KEY_ESC) return;
  }
}
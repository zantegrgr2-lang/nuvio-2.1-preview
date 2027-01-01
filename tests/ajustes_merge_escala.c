#include "../src/ajustes.c"
#include "nvtmp.h"
#include <assert.h>
#include <math.h>
#include <unistd.h>

static void escrever(const char *dir, const char *conteudo) {
  char caminho[1024];
  snprintf(caminho, sizeof caminho, "%s/ajustes.txt", dir);
  FILE *f = fopen(caminho, "w");
  assert(f && fputs(conteudo, f) >= 0 && !fclose(f));
}

int main(void) {
  char dir[1024];
  snprintf(dir, sizeof dir, "%s/nuvio-escala-merge-XXXXXX", nvt_dir());
  assert(mkdtemp(dir));
  assert(!setenv("NUVIO_DADOS", dir, 1));
  assert(!setenv("NUVIO_PANEL_INCHES", "65", 1));
  dados_iniciar(dir);
  escrever(dir, "tamanhoUiLocal 8\n");
  ajustes_dir(dir);
  assert(tamanhoUiModo() == UI_SIZE_AUTO);
  assert(definirValorDireto(AJ_TAMANHO_UI, UI_SIZE_95));
  assert(tamanhoUiModo() == UI_SIZE_95);
  assert(fabsf(ajustes_tamanho_ui() - .95f) < .001f);
  ajustes_dir(dir);
  assert(tamanhoUiModo() == UI_SIZE_95);
  assert(fabsf(ajustes_tamanho_ui() - .95f) < .001f);
  escrever(dir, "tamanhoUiVersaoLocal 2\ntamanhoUiLocal 8\n");
  ajustes_dir(dir);
  assert(tamanhoUiModo() == UI_SIZE_AUTO);
  puts("ajustes_merge_escala: PASS");
  return 0;
}

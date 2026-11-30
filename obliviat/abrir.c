// Obliviat para Mac: o executavel principal do Obliviat.app.
//
// O conteudo do cliente (init.lua, data, modules, mods) nao pode morar em
// Contents/MacOS -- o codesign trata tudo ali como codigo e recusa o bundle.
// Ele vai embalado em Contents/Resources/cliente, e este lancador o copia para
// ~/Library/Application Support/Obliviat/cliente na primeira abertura (e de
// novo quando o app for de uma versao nova, pela marca .obliviat-versao).
// Depois entra nessa pasta e abre o OTClient, que acha o init.lua no diretorio
// atual (ResourceManager::discoverWorkDir, primeira opcao).
//
// Assim o cliente fica numa pasta normal, como no Windows: o updater grava la
// sem mexer no app, e a assinatura do app continua valendo.
//
// A copia SOBREPOE e nao apaga, de proposito: o que o updater ja baixou e
// mais novo fica, e o updater reconcilia o resto na abertura seguinte.

#include <limits.h>
#include <mach-o/dyld.h>
#include <spawn.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>

extern char **environ;

static void ler_marca(const char *pasta, char *buf, size_t n) {
	char caminho[PATH_MAX];
	snprintf(caminho, sizeof caminho, "%s/.obliviat-versao", pasta);
	buf[0] = '\0';
	FILE *f = fopen(caminho, "r");
	if (!f) {
		return;
	}
	size_t lidos = fread(buf, 1, n - 1, f);
	buf[lidos] = '\0';
	fclose(f);
}

static int copiar(const char *origem, const char *destino) {
	// ditto cria o destino e sobrepoe arquivo a arquivo
	char *args[] = { "/usr/bin/ditto", (char *)origem, (char *)destino, NULL };
	pid_t pid;
	if (posix_spawn(&pid, args[0], NULL, NULL, args, environ) != 0) {
		return -1;
	}
	int estado = 0;
	if (waitpid(pid, &estado, 0) < 0) {
		return -1;
	}
	return (WIFEXITED(estado) && WEXITSTATUS(estado) == 0) ? 0 : -1;
}

int main(int argc, char **argv) {
	(void)argc;
	char exe[PATH_MAX];
	uint32_t tamanho = sizeof exe;
	if (_NSGetExecutablePath(exe, &tamanho) != 0) {
		fprintf(stderr, "Obliviat: caminho do executavel longo demais\n");
		return 1;
	}
	char real[PATH_MAX];
	if (!realpath(exe, real)) {
		fprintf(stderr, "Obliviat: realpath falhou\n");
		return 1;
	}
	char *barra = strrchr(real, '/');
	if (!barra) {
		return 1;
	}
	*barra = '\0'; // real = .../Obliviat.app/Contents/MacOS

	const char *home = getenv("HOME");
	if (!home || !*home) {
		fprintf(stderr, "Obliviat: sem HOME\n");
		return 1;
	}

	char origem[PATH_MAX], destino[PATH_MAX], init[PATH_MAX], motor[PATH_MAX];
	snprintf(origem, sizeof origem, "%s/../Resources/cliente", real);
	snprintf(destino, sizeof destino, "%s/Library/Application Support/Obliviat/cliente", home);
	snprintf(init, sizeof init, "%s/init.lua", destino);
	snprintf(motor, sizeof motor, "%s/OTClient", real);

	char marca_app[256], marca_local[256];
	ler_marca(origem, marca_app, sizeof marca_app);
	ler_marca(destino, marca_local, sizeof marca_local);

	if (access(init, F_OK) != 0 || strcmp(marca_app, marca_local) != 0) {
		fprintf(stderr, "Obliviat: instalando o cliente em %s\n", destino);
		if (copiar(origem, destino) != 0) {
			fprintf(stderr, "Obliviat: a copia do cliente falhou\n");
			return 2;
		}
	}

	if (chdir(destino) != 0) {
		fprintf(stderr, "Obliviat: nao consegui entrar em %s\n", destino);
		return 3;
	}

	argv[0] = motor;
	execv(motor, argv);
	fprintf(stderr, "Obliviat: nao consegui abrir %s\n", motor);
	return 4;
}

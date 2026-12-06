# O arm64-osx do vcpkg com alvo de versao: macOS 13 (Ventura).
#
# Sem isto o vcpkg e o CMake compilam para o macOS do runner (15), e o motor
# saia com minos 15.0 -- num Mac com 13 ou 14 o jogo nao subia (medido em
# 2026-12-06 no LC_BUILD_VERSION do app publicado). O 13 e o piso do launcher
# (Electron 44), entao abaixo disso nao adiantaria.
set(VCPKG_TARGET_ARCHITECTURE arm64)
set(VCPKG_CRT_LINKAGE dynamic)
set(VCPKG_LIBRARY_LINKAGE static)
set(VCPKG_CMAKE_SYSTEM_NAME Darwin)
set(VCPKG_OSX_ARCHITECTURES arm64)
set(VCPKG_OSX_DEPLOYMENT_TARGET 13.0)

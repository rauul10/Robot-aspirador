# Bitácora de Práctica: Almacenamiento Avanzado con RAID, LVM y LUKS en Debian

Este documento registra el proceso de despliegue de dos topologías distintas de almacenamiento seguro y redundante utilizando Debian 13.

## Índice de Contenidos

1. [Fase 1: Máquina 1 (GUI) - Cifrado sobre LVM (LUKS sobre LVM)](#fase-1-máquina-1-gui---cifrado-sobre-lvm-luks-sobre-lvm)
2. [Fase 2: Máquina 2 (CLI) - LVM sobre Cifrado (LVM sobre LUKS)](#fase-2-máquina-2-cli---lvm-sobre-cifrado-lvm-sobre-luks)
3. [Fase 3: Optimización y Pruebas de Tolerancia a Fallos](#fase-3-optimización-y-pruebas-de-tolerancia-a-fallos)

---

## Fase 1: Máquina 1 (GUI) - Cifrado sobre LVM (LUKS sobre LVM)

En este primer enfoque, se crean los volúmenes lógicos primero y luego se cifra cada uno de forma independiente. Esta máquina cuenta con entorno gráfico.

*   **Configuración del RAID base:**
    *   `210849.png` a `211206.png`: Particionado inicial de los discos físicos (`sda` y `sdb`) y configuración del dispositivo RAID 1 por software (`md0` para `/boot` y `md1` para el resto del sistema).
*   **Despliegue de LVM:**
    *   `211222.png` a `211823.png`: Creación del Grupo de Volúmenes (VG) sobre el RAID y subdivisión en Volúmenes Lógicos (LV) separados para la raíz (`root`), el área de intercambio (`swap`) y los datos de usuario (`hogar`).
*   **Cifrado de volúmenes (LUKS):**
    *   `211914.png` a `212040.png`: Aplicación de cifrado LUKS de manera individual a cada uno de los Volúmenes Lógicos creados, requiriendo introducir una frase de paso para cada uno.
*   **Sistemas de archivos e Instalación:**
    *   `212145.png` a `212342.png`: Asignación de sistemas de ficheros (`ext4`) y puntos de montaje a las capas cifradas, confirmando la escritura de la tabla de particiones en los discos.
    *   `212442.png` a `212855.png`: Proceso de instalación del sistema base, selección del entorno de escritorio gráfico (GUI) mediante Tasksel e instalación del cargador de arranque GRUB.
*   **Comprobación de arranque:**
    *   `212940.png` a `213252.png`: Primer inicio del sistema donde se evidencia la principal desventaja de esta topología: el sistema solicita múltiples contraseñas durante el arranque para desbloquear cada volumen por separado.

[⬆️ Volver al índice](#índice-de-contenidos)

---

## Fase 2: Máquina 2 (CLI) - LVM sobre Cifrado (LVM sobre LUKS)

En este segundo enfoque, más eficiente para el arranque, se cifra el contenedor principal y LVM se despliega en su interior. Esta máquina se despliega como servidor (sin GUI).

*   **Preparación del RAID:**
    *   `213316.png` a `213825.png`: Particionado de los discos de la segunda máquina y ensamblaje del nuevo arreglo RAID 1.
*   **Cifrado del contenedor principal:**
    *   `213850.png` a `214037.png`: Aplicación del cifrado LUKS directamente sobre el volumen RAID `md1`, estableciendo una única frase de paso maestra.
*   **Despliegue de LVM encapsulado:**
    *   `214104.png` a `214451.png`: Apertura del volumen cifrado principal y creación del Grupo de Volúmenes (VG) y los Volúmenes Lógicos (`root`, `swap`, `home`) totalmente protegidos dentro de la capa LUKS.
*   **Finalización e Instalación (Modo Servidor):**
    *   `214527.png` a `214849.png`: Asignación de formato a los volúmenes encapsulados e instalación de un sistema base Debian puro por línea de comandos.
*   **Comprobación de arranque optimizado:**
    *   `214928.png` a `215233.png`: Al iniciar, el sistema solicita una única contraseña para desbloquear la capa LUKS que contiene todo el esquema LVM, facilitando enormemente el acceso. Se comprueba la estructura de capas resultante mediante el comando `lsblk`.

[⬆️ Volver al índice](#índice-de-contenidos)

---

## Fase 3: Optimización y Pruebas de Tolerancia a Fallos

Fase dedicada a solucionar los problemas de accesibilidad de la primera máquina y auditar la robustez del sistema.

*   **Automatización de contraseñas (Máquina 1):**
    *   `215309.png` a `215431.png`: Para solucionar el problema de las múltiples contraseñas en la topología "LUKS sobre LVM", se generan archivos de llaves (`/etc/keys/`), se vinculan a los volúmenes con `cryptsetup luksAddKey`, se configuran en `/etc/crypttab` y se actualiza el `initramfs` para lograr un montaje automático transparente en el arranque.
*   **Monitorización y reconstrucción del RAID:**
    *   `215458.png` a `235255.png`: Fase de auditoría y pruebas del sistema utilizando la terminal para verificar el estado de sincronización (`cat /proc/mdstat`) y simulando intervenciones técnicas (fallos de disco) para comprobar la integridad y redundancia de los datos.

[⬆️ Volver al índice](#índice-de-contenidos)
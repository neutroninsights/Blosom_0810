# Simulación de Neutrones Cósmicos con Geant4 y CRY

Este repositorio contiene un proyecto en el que se utiliza Geant4 para modelar el envío de neutrones cósmicos, utilizando el software CRY. La simulación se enfoca en la interacción de los neutrones cósmicos con el suelo, lo que permite estudiar los efectos de éstos en distintos materiales y distintos porcentajes de humedad.

## Descripción
El código implementado utiliza Geant4 para modelar las trayectorias y las interacciones de los neutrones cósmicos generados por el software CRY. CRY es una biblioteca diseñada para simular partículas de rayos cósmicos primarios, y su integración con Geant4 permite generar una simulación detallada del comportamiento de los neutrones en un entorno controlado.

### Características principales:
Simulación de la propagación de neutrones cósmicos.

Interacciones de los neutrones con un suelo específico, modificando la cantidad de humedad en suelo.

Interacciones de los neutrones con el detector enterrado a diferentes profundidades. 

Utilización de la biblioteca CRY para la generación de rayos cósmicos.

### Requisitos

Cmake

Visual Studio 2022

Geant4: Es necesario tener Geant4 instalado para poder compilar y ejecutar el proyecto.

CRY (Cosmic Rays for You): Se debe instalar CRY para la generación de partículas de rayos cósmicos.

### Instalación:
1. Instalación de Geant4
Si aún no tienes Geant4 instalado, sigue los pasos de instalación.

*Antes de instalar Geant4, asegurarse que está correctamente instalado CMake y Visual Studio 2022*

Para Windows :
  1. Descarga el código fuente de https://geant4.web.cern.ch/download/11.3.2.html y descomprimir en una nueva carpeta
  2. La instalación debe realizarse desde la terminal de comandos de Visual Studio (Herramientas -> Línea de Comandos -> Símbolo del sistema para desarrolladores)
  3. Crear una carpeta de compilación "geant4-build"
  4. Comando de compilación desde esta carpeta:
       cmake -DCMAKE_INSTALL_PREFIX=C:\Geant4\geant4-v11.2.1-install -DGEANT4_BUILD_MUYLTITHREADED=ON -DGEANT4_INSTALL_DATA=ON C:\Geant4\geant4-v11.2.1
  
       cmake --build . --config Release
  
       cmake --build . --config Release --target install
     
  5. Configuración del dataset G4NeutronHP para neutrones de < 20 eV. Repositorio https://nds.iaea.org/geant4/  -> ENDF/BVII.1
  6.  Se siguen los pasos en la web con el directorio de datasets en la carpeta base. Posteriormente se compila el software entero y deberían aparecer en la carpeta correspondiente del directorio install. Posteriormente se activa la variable de entorno G4NEUTRONHPDATA a la carpeta con el nuevo dataset   mediante la herramienta de Windows Panel de Control/Sistema/Avanzado/Variables de entorno…).

2. Instalación de CRY
     1. Descargar https://nuclear.llnl.gov/simulation/cry_v1.7.tar.gz
     2. Descomprimir (por ejemplo en C:\cry)
     3. Abrir Visual Studio -> Nuevo -> Proyecto que sea aplicación de consola en C++ y se guarda en la misma carpeta (C:\cry)
     4. En Visual Studio clic derecho sobre el nombre del proyecto en el explorador de soluciones y seleccionar Agregar -> Elemento existente. Seleccionar todos los archivos .cc y .h de cry y se agregan al proyecto
     5. En Visual Studio clic derecho sobre el nombre de proyecto en el explorador de soluciones y seleccionamos Propiedades -> C/C++ -> General -> Directorios de inclusión adicionales y le apregamos la ruta donde estñan los archivos .h de CRY
     6. En la barra superior de Visual Studio seleccionas el modo de compilación (yo Release) y compilas
     7. Si todo va bien, se ha generado un archivo .exe en la carpeta del proyecto
     8. Ya puedes configurar las condiciones iniciales de tu generador de neutrones y generar un archivo .txt que será el input de tus simulaciones

3. Para poder utilizar el archivo .txt que hemos generado es necesario configurar las bibliotecas de CRY y añadirlas a nuestro código de Geant4. Para ello, abrimos la terminal y accedemos a la carpeta /src de cry, desde allí:
   ```
   cl /c *.cc
   lib *.obj /OUT:libCRY.lib
   ```

4.  Añadir la ruta en CMakeLists de nuestro proyecto
   ```
    # Donde están los .h de CRY
    include_directories("C:/CRY/cry_v1.7/src")
    
    # Donde está libCRY.lib
    link_directories("C:/CRY/cry_v1.7/src")

    target_link_libraries(exampleB4a libCRY)

    add_definitions(-DCRY_DATA_DIR="${CRY_PATH}/data")

  ```

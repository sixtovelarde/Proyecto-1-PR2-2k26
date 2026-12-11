CXX = g++
CXXFLAGS = -Wall -Wextra -std=c++17 -MMD -MP
TARGET = taller.exe

SRCS = main.cpp \
       taller/Taller.cpp \
       vehiculos/Vehiculo.cpp \
       vehiculos/OperacionesVehiculos.cpp \
       mecanicos/Mecanico.cpp \
       mecanicos/OperacionesMecanicos.cpp \
       repuestos/Repuesto.cpp \
       repuestos/OperacionesRepuestos.cpp \
       ordenes/DetalleOrden.cpp \
       ordenes/OrdenServicio.cpp \
       ordenes/OperacionesOrdenes.cpp \
       interfaz/Interfaz.cpp \
       utilidades/Validaciones.cpp \
       utilidades/Formatos.cpp

OBJS = $(SRCS:.cpp=.o)
DEPS = $(SRCS:.cpp=.d)

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $(OBJS)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

-include $(DEPS)

clean:
	rm -f $(OBJS) $(DEPS) $(TARGET)
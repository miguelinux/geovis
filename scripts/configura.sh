#!/bin/bash
# Script para configurar geovis lib

ARCHIVO=.config

DEPURACION=n

echo -n "Compilar con información para Depurar (Debug) [s/N] : "
read Depur

if [ $Depur ] && [ $Depur == 's' ]; then
	DEPURACION=s
fi


# Escritoura del archivo
echo > $ARCHIVO
echo "# Depurar (Debug) los archivos" >> $ARCHIVO
echo "DEPURACION=$DEPURACION" >> $ARCHIVO


import os

def leer_frecuencias(nombre_archivo):
    """Lee 60 valores desde el archivo (soportando separadores coma, espacio o saltos de línea)."""
    with open(nombre_archivo, 'r', encoding='utf-8') as f:
        contenido = f.read()
    # Reemplazar saltos de línea por espacios y luego dividir por comas o espacios
    for sep in [',', '\n', ' ']:
        contenido = contenido.replace(sep, ' ')
    numeros = [int(x) for x in contenido.split() if x.strip()]
    if len(numeros) != 60:
        raise ValueError(f"El archivo debe contener exactamente 60 valores. Encontrados {len(numeros)}")
    return numeros

def detectar_taquicardia_sostenida(fc):
    """Devuelve (True, minuto_inicio, minuto_fin) si existe bloque >5 consecutivos >100."""
    max_consec = 0
    inicio = 0
    mejor_inicio = -1
    mejor_fin = -1
    i = 0
    while i < len(fc):
        if fc[i] > 100:
            j = i
            while j < len(fc) and fc[j] > 100:
                j += 1
            largo = j - i
            if largo > 5:   # más de 5 = al menos 6
                # Guardar el primer bloque encontrado (podría pedirse el más largo)
                if mejor_inicio == -1:
                    mejor_inicio = i
                    mejor_fin = j - 1
            i = j
        else:
            i += 1
    if mejor_inicio != -1:
        return True, mejor_inicio + 1, mejor_fin + 1   # convertir a minutos (1‑indexados)
    return False, None, None

def detectar_fatiga_esfuerzo(fc):
    """Devuelve (True, promedio_primeros10, promedio_ultimos10) si último > primero*1.20."""
    primeros = fc[:10]
    ultimos = fc[-10:]
    prom_primeros = sum(primeros) / 10
    prom_ultimos = sum(ultimos) / 10
    if prom_ultimos > prom_primeros * 1.20:
        return True, prom_primeros, prom_ultimos
    return False, prom_primeros, prom_ultimos

def main():
    while True:
        archivo = input("\n📂 Ingrese el nombre del archivo con las FC (ej: hulk.txt): ").strip()
        if not os.path.exists(archivo):
            print("❌ Archivo no encontrado. Intente de nuevo.")
            continue
        try:
            fc = leer_frecuencias(archivo)
        except Exception as e:
            print(f"❌ Error al leer: {e}")
            continue

        print(f"\n🔍 Analizando {archivo} ...\n")

        # Taquicardia sostenida
        taqui, min_ini, min_fin = detectar_taquicardia_sostenida(fc)
        if taqui:
            print(f"✅ Taquicardia Sostenida: desde el minuto {min_ini} hasta el minuto {min_fin}.")
        else:
            print("❌ No se detectó Taquicardia Sostenida.")

        # Fatiga por esfuerzo
        fatiga, prom_primeros, prom_ultimos = detectar_fatiga_esfuerzo(fc)
        if fatiga:
            print(f"✅ Fatiga por Esfuerzo:")
            print(f"   Promedio primeros 10 min: {prom_primeros:.2f} bpm")
            print(f"   Promedio últimos 10 min : {prom_ultimos:.2f} bpm")
            print(f"   Incremento >20% ({(prom_ultimos/prom_primeros - 1)*100:.1f}%)")
        else:
            print("❌ No se detectó Fatiga por Esfuerzo.")
            print(f"   Promedio primeros 10 min: {prom_primeros:.2f} bpm")
            print(f"   Promedio últimos 10 min : {prom_ultimos:.2f} bpm")

        if not taqui and not fatiga:
            print("\n🟢 Paciente sin complicaciones cardiacas.")

        # Preguntar por otro paciente
        opcion = input("\n🔄 ¿Evaluar otro paciente? (s/n): ").lower()
        if opcion != 's':
            print("👋 Programa finalizado.")
            break

if __name__ == "__main__":
    main()
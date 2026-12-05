import asyncio
import serial
import websockets

URL_SERIAL = "rfc2217://localhost:4000"  # porta do wokwi.toml
PORTA_WS = 8765                           # porta que o painel usa

clientes = set()


async def ao_conectar_painel(ws):
    clientes.add(ws)
    print(f"Painel conectado ({len(clientes)} aberto(s))")
    try:
        await ws.wait_closed()
    finally:
        clientes.discard(ws)
        print("Painel desconectado")


def abrir_serial():
    return serial.serial_for_url(URL_SERIAL, baudrate=9600, timeout=1)


async def ler_simulador():
    while True:
        try:
            ser = await asyncio.to_thread(abrir_serial)
            print("Conectado ao simulador Wokwi")
        except Exception:
            print("Aguardando o simulador Wokwi iniciar...")
            await asyncio.sleep(2)
            continue

        try:
            while True:
                linha = await asyncio.to_thread(ser.readline)
                texto = linha.decode(errors="ignore").strip()
                if not texto:
                    continue
                print(texto)
                if clientes:
                    websockets.broadcast(clientes, texto)
        except Exception as e:
            print("Conexão com o simulador caiu:", e)
            ser.close()
            await asyncio.sleep(2)


async def main():
    async with websockets.serve(ao_conectar_painel, "localhost", PORTA_WS):
        print(f"Ponte pronta em ws://localhost:{PORTA_WS}")
        await ler_simulador()


asyncio.run(main())
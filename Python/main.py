import tkinter as tk
from tkinter import ttk, messagebox

try:
    import serial
    import serial.tools.list_ports
    HAS_SERIAL = True
except ImportError:
    HAS_SERIAL = False

BG = "#FFF0F5"
CARD = "#E6E6FA"
BTN_JUEGO = "#FFC0CB"
BTN_PUNTAJE = "#ADD8E6"
BTN_NIVEL = "#D8BFD8"
BTN_ACTIVO = "#F48FB1"
BTN_ACCION = "#B5EAD7"
TEXTO = "#2B2D42"

MAPA_MODO_CMD = {
    "Niveles": "MODO:0",
    "Campal": "MODO:1",
    "Infinito": "MODO:2",
}

MAPA_NIVEL_CMD = {
    "Fácil": "NIVEL:1",
    "Medio": "NIVEL:2",
    "Difícil": "NIVEL:3",
    "God": "NIVEL:4",
}


class App(tk.Tk):
    def __init__(self):
        super().__init__()
        self.title("MemoLed - Control")
        self.geometry("760x560")
        self.configure(bg=BG)

        self.ser = None
        self.modo_actual = tk.StringVar(value="Infinito")
        self.nivel_actual = tk.StringVar(value="Fácil")
        self.ultimo_puntaje = tk.StringVar(value="--")
        self.puntaje_global = tk.StringVar(value="--")
        self.estado_puerto = tk.StringVar(value="Desconectado")

        # Barra superior compacta para conectar a la ESP32
        barra = tk.Frame(self, bg=CARD, relief="groove", bd=2, padx=10, pady=6)
        barra.pack(fill="x", padx=20, pady=(12, 0))

        tk.Label(barra, text="Puerto:", font=("Arial", 10, "bold"), bg=CARD, fg=TEXTO).pack(side="left")
        self.combo_puerto = ttk.Combobox(barra, values=self._listar_puertos(), width=10, state="readonly")
        if self.combo_puerto["values"]:
            self.combo_puerto.current(0)
        self.combo_puerto.pack(side="left", padx=(4, 8))

        self.btn_conectar = tk.Button(
            barra,
            text="Conectar ESP32",
            font=("Arial", 10, "bold"),
            bg=BTN_ACCION,
            fg=TEXTO,
            relief="groove",
            bd=2,
            cursor="hand2",
            command=self.toggle_conexion,
        )
        self.btn_conectar.pack(side="left", padx=4)

        tk.Button(
            barra,
            text="↻",
            font=("Arial", 10, "bold"),
            bg=BTN_PUNTAJE,
            fg=TEXTO,
            relief="groove",
            bd=2,
            cursor="hand2",
            command=self.refrescar_puertos,
        ).pack(side="left", padx=2)

        tk.Label(barra, textvariable=self.estado_puerto, font=("Arial", 10, "bold"), bg=CARD, fg=TEXTO).pack(
            side="right"
        )

        # Una sola división principal donde cambian las páginas
        self.area = tk.Frame(self, bg=BG)
        self.area.pack(fill="both", expand=True, padx=20, pady=14)
        self.area.grid_rowconfigure(0, weight=1)
        self.area.grid_columnconfigure(0, weight=1)

        self.paginas = {}
        for Pagina in (Inicio, ModoJuego, Puntaje):
            frame = Pagina(self.area, self)
            self.paginas[Pagina.__name__] = frame
            frame.grid(row=0, column=0, sticky="nsew")

        self.ir_a("Inicio")
        self.after(100, self._leer_serial_loop)

    def _listar_puertos(self):
        if not HAS_SERIAL:
            return ["sin pyserial"]
        return [p.device for p in serial.tools.list_ports.comports()] or ["COM3"]

    def refrescar_puertos(self):
        self.combo_puerto["values"] = self._listar_puertos()
        if self.combo_puerto["values"]:
            self.combo_puerto.current(0)

    def toggle_conexion(self):
        if self.ser and self.ser.is_open:
            self.ser.close()
            self.ser = None
            self.btn_conectar.config(text="Conectar ESP32", bg=BTN_ACCION)
            self.estado_puerto.set("Desconectado")
            return

        if not HAS_SERIAL:
            messagebox.showwarning("Falta pyserial", "Instalalo con: pip install pyserial")
            return

        puerto = self.combo_puerto.get()
        try:
            self.ser = serial.Serial(puerto, 115200, timeout=0.05)
            self.btn_conectar.config(text="Desconectar", bg=BTN_JUEGO)
            self.estado_puerto.set(f"Conectado ({puerto})")
            self.enviar_comando("GET_SCORE")
        except Exception as e:
            messagebox.showerror("Error de conexión", f"No se pudo abrir {puerto}:\n{e}")

    def enviar_comando(self, cmd: str):
        """Envía una línea de comando a la ESP32 si está conectada."""
        if self.ser and self.ser.is_open:
            try:
                self.ser.write((cmd.strip() + "\n").encode("utf-8"))
            except Exception as e:
                self.estado_puerto.set(f"Error envío: {e}")

    def _leer_serial_loop(self):
        """Lee líneas enviadas por la ESP32, ej: SCORE:4:15"""
        if self.ser and self.ser.is_open:
            try:
                while self.ser.in_waiting:
                    linea = self.ser.readline().decode("utf-8", errors="ignore").strip()
                    if linea.startswith("SCORE:"):
                        partes = linea.split(":")
                        if len(partes) >= 3:
                            self.set_puntajes(partes[1], partes[2])
            except Exception:
                pass
        self.after(100, self._leer_serial_loop)

    def ir_a(self, nombre):
        self.paginas[nombre].tkraise()
        if nombre == "Puntaje":
            self.enviar_comando("GET_SCORE")

    def set_puntajes(self, ultimo, global_pts):
        self.ultimo_puntaje.set(str(ultimo))
        self.puntaje_global.set(str(global_pts))


class Inicio(tk.Frame):
    def __init__(self, parent, app):
        super().__init__(parent, bg=BG)

        tk.Label(self, text="MEMOLED", font=("Arial", 24, "bold"), bg=BG, fg=TEXTO).pack(pady=(8, 18))

        botones = tk.Frame(self, bg=BG)
        botones.pack(fill="both", expand=True)
        botones.grid_rowconfigure(0, weight=1)
        botones.grid_columnconfigure(0, weight=1, uniform="b")
        botones.grid_columnconfigure(1, weight=1, uniform="b")

        tk.Button(
            botones,
            text="MODO DE JUEGO",
            font=("Arial", 18, "bold"),
            bg=BTN_JUEGO,
            fg=TEXTO,
            relief="groove",
            bd=4,
            cursor="hand2",
            command=lambda: app.ir_a("ModoJuego"),
        ).grid(row=0, column=0, sticky="nsew", padx=(0, 10))

        tk.Button(
            botones,
            text="PUNTAJE",
            font=("Arial", 18, "bold"),
            bg=BTN_PUNTAJE,
            fg=TEXTO,
            relief="groove",
            bd=4,
            cursor="hand2",
            command=lambda: app.ir_a("Puntaje"),
        ).grid(row=0, column=1, sticky="nsew", padx=(10, 0))


class ModoJuego(tk.Frame):
    def __init__(self, parent, app):
        super().__init__(parent, bg=BG)
        self.app = app

        tk.Button(
            self,
            text="← Volver",
            font=("Arial", 11, "bold"),
            bg=BTN_JUEGO,
            fg=TEXTO,
            relief="groove",
            bd=3,
            cursor="hand2",
            command=lambda: app.ir_a("Inicio"),
        ).pack(anchor="w")

        tk.Label(self, text="Modo de Juego", font=("Arial", 22, "bold"), bg=BG, fg=TEXTO).pack(pady=(6, 10))
        tk.Label(self, text="Elegí un modo:", font=("Arial", 13, "bold"), bg=BG, fg=TEXTO).pack(pady=(2, 6))

        fila_modos = tk.Frame(self, bg=BG)
        fila_modos.pack(fill="x", pady=(0, 12))

        self.botones_modo = {}
        for idx, modo in enumerate(("Infinito", "Campal", "Niveles")):
            fila_modos.grid_columnconfigure(idx, weight=1, uniform="modos")
            btn = tk.Button(
                fila_modos,
                text=modo.upper(),
                font=("Arial", 14, "bold"),
                bg=BTN_JUEGO,
                fg=TEXTO,
                relief="groove",
                bd=4,
                pady=14,
                cursor="hand2",
                command=lambda m=modo: self.seleccionar_modo(m),
            )
            btn.grid(row=0, column=idx, sticky="nsew", padx=6)
            self.botones_modo[modo] = btn

        # Niveles visibles solo para el modo "Niveles"
        self.seccion_niveles = tk.Frame(self, bg=BG)
        tk.Label(self.seccion_niveles, text="Elegí un nivel:", font=("Arial", 13, "bold"), bg=BG, fg=TEXTO).pack(
            pady=(2, 6)
        )

        fila_niveles = tk.Frame(self.seccion_niveles, bg=BG)
        fila_niveles.pack(fill="x", pady=(0, 8))

        self.botones_nivel = {}
        for idx, nivel in enumerate(("Fácil", "Medio", "Difícil", "God")):
            fila_niveles.grid_columnconfigure(idx, weight=1, uniform="niveles")
            btn = tk.Button(
                fila_niveles,
                text=nivel.upper(),
                font=("Arial", 13, "bold"),
                bg=BTN_NIVEL,
                fg=TEXTO,
                relief="groove",
                bd=3,
                pady=12,
                cursor="hand2",
                command=lambda n=nivel: self.seleccionar_nivel(n),
            )
            btn.grid(row=0, column=idx, sticky="nsew", padx=5)
            self.botones_nivel[nivel] = btn

        # Barra inferior con selección y botón para iniciar/enviar al programa
        caja_info = tk.Frame(self, bg=CARD, relief="groove", bd=3, padx=14, pady=10)
        caja_info.pack(fill="x", padx=6, pady=(8, 0))

        tk.Label(caja_info, text="Seleccionado:", font=("Arial", 11, "bold"), bg=CARD, fg=TEXTO).pack(side="left")
        tk.Label(
            caja_info, textvariable=app.modo_actual, font=("Arial", 11, "bold"), bg=BTN_JUEGO, fg=TEXTO, padx=8, pady=2
        ).pack(side="left", padx=(8, 4))

        self.lbl_nivel_sel = tk.Label(
            caja_info, textvariable=app.nivel_actual, font=("Arial", 11, "bold"), bg=BTN_PUNTAJE, fg=TEXTO, padx=8, pady=2
        )

        tk.Button(
            caja_info,
            text="ENVIAR / INICIAR",
            font=("Arial", 11, "bold"),
            bg=BTN_ACCION,
            fg=TEXTO,
            relief="groove",
            bd=3,
            padx=12,
            pady=4,
            cursor="hand2",
            command=self.enviar_configuracion,
        ).pack(side="right")

        self._refrescar_vista()

    def seleccionar_modo(self, modo):
        self.app.modo_actual.set(modo)
        self._refrescar_vista()
        self.app.enviar_comando(MAPA_MODO_CMD[modo])

    def seleccionar_nivel(self, nivel):
        self.app.nivel_actual.set(nivel)
        self._refrescar_vista()
        self.app.enviar_comando(MAPA_NIVEL_CMD[nivel])

    def enviar_configuracion(self):
        modo = self.app.modo_actual.get()
        self.app.enviar_comando(MAPA_MODO_CMD[modo])
        if modo == "Niveles":
            self.app.enviar_comando(MAPA_NIVEL_CMD[self.app.nivel_actual.get()])
        self.app.enviar_comando("START")

    def _refrescar_vista(self):
        modo_sel = self.app.modo_actual.get()
        for modo, btn in self.botones_modo.items():
            btn.config(bg=BTN_ACTIVO if modo == modo_sel else BTN_JUEGO)

        if modo_sel == "Niveles":
            self.seccion_niveles.pack(fill="x", pady=(0, 4))
            self.lbl_nivel_sel.pack(side="left", padx=4)
        else:
            self.seccion_niveles.pack_forget()
            self.lbl_nivel_sel.pack_forget()

        nivel_sel = self.app.nivel_actual.get()
        for nivel, btn in self.botones_nivel.items():
            btn.config(bg=BTN_ACTIVO if nivel == nivel_sel else BTN_NIVEL)


class Puntaje(tk.Frame):
    def __init__(self, parent, app):
        super().__init__(parent, bg=BG)
        self.app = app

        top = tk.Frame(self, bg=BG)
        top.pack(fill="x")

        tk.Button(
            top,
            text="← Volver",
            font=("Arial", 11, "bold"),
            bg=BTN_JUEGO,
            fg=TEXTO,
            relief="groove",
            bd=3,
            cursor="hand2",
            command=lambda: app.ir_a("Inicio"),
        ).pack(side="left")

        tk.Button(
            top,
            text="Actualizar desde ESP32",
            font=("Arial", 10, "bold"),
            bg=BTN_PUNTAJE,
            fg=TEXTO,
            relief="groove",
            bd=3,
            cursor="hand2",
            command=lambda: app.enviar_comando("GET_SCORE"),
        ).pack(side="right")

        tk.Label(self, text="Puntaje", font=("Arial", 22, "bold"), bg=BG, fg=TEXTO).pack(pady=(8, 16))

        cajas = tk.Frame(self, bg=BG)
        cajas.pack(fill="both", expand=True)
        cajas.grid_rowconfigure(0, weight=1)
        cajas.grid_columnconfigure(0, weight=1, uniform="p")
        cajas.grid_columnconfigure(1, weight=1, uniform="p")

        caja_ultimo = tk.Frame(cajas, bg=CARD, relief="groove", bd=3)
        caja_ultimo.grid(row=0, column=0, sticky="nsew", padx=(0, 10))
        tk.Label(caja_ultimo, text="ÚLTIMO PUNTAJE", font=("Arial", 13, "bold"), bg=CARD, fg=TEXTO).pack(pady=(25, 10))
        tk.Label(caja_ultimo, textvariable=app.ultimo_puntaje, font=("Arial", 30, "bold"), bg=CARD, fg=TEXTO).pack(
            expand=True
        )

        caja_global = tk.Frame(cajas, bg=CARD, relief="groove", bd=3)
        caja_global.grid(row=0, column=1, sticky="nsew", padx=(10, 0))
        tk.Label(caja_global, text="PUNTAJE GLOBAL", font=("Arial", 13, "bold"), bg=CARD, fg=TEXTO).pack(pady=(25, 10))
        tk.Label(caja_global, textvariable=app.puntaje_global, font=("Arial", 30, "bold"), bg=CARD, fg=TEXTO).pack(
            expand=True
        )


if __name__ == "__main__":
    app = App()
    app.mainloop()
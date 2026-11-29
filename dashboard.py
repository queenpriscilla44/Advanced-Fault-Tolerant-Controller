
import streamlit as st
import pandas as pd
import plotly.express as px
import subprocess
from pathlib import Path

# ==========================================
# CONFIGURATION
# ==========================================

st.set_page_config(
    page_title="Advanced Fault-Tolerant Controller",
    page_icon="FTC",
    layout="wide"
)

BASE_DIR = Path(__file__).resolve().parent

TELEMETRY_FILE = BASE_DIR / "telemetry.csv"
FAULT_FILE = BASE_DIR / "fault_log.csv"

C_DEMO = BASE_DIR / "build" / "fault_tolerant_system_demo.exe"

st.title("ADVANCED FAULT-TOLERANT CONTROLLER")

st.caption(
    "Embedded C Controller | ESP32 Virtual Hardware | Python Dashboard"
)


# ==========================================
# RUN ORIGINAL C CONTROLLER
# ==========================================

st.subheader("C Controller Integration")

if st.button("Run C Controller and Refresh Dashboard"):

    if not C_DEMO.exists():

        st.error("C controller executable not found.")

    else:

        try:

            with st.spinner("Running C controller..."):

                result = subprocess.run(
                    [str(C_DEMO)],
                    cwd=str(BASE_DIR),
                    capture_output=True,
                    text=True,
                    timeout=30,
                    check=False
                )

            st.session_state["c_output"] = result.stdout
            st.session_state["c_error"] = result.stderr
            st.session_state["c_returncode"] = result.returncode

            st.rerun()

        except subprocess.TimeoutExpired:

            st.error("C controller execution timed out.")

        except Exception as error:

            st.error(f"Execution error: {error}")


if "c_returncode" in st.session_state:

    if st.session_state["c_returncode"] == 0:

        st.success("C controller executed successfully.")

    else:

        st.error(
            f"C controller failed with exit code "
            f"{st.session_state['c_returncode']}"
        )

    with st.expander("View C Controller Output"):

        st.code(
            st.session_state.get("c_output", ""),
            language="text"
        )

        if st.session_state.get("c_error"):

            st.error(st.session_state["c_error"])


# ==========================================
# CSV LOADING
# ==========================================

def load_csv(file_path):

    if not file_path.exists():

        return pd.DataFrame()

    try:

        return pd.read_csv(file_path)

    except (pd.errors.EmptyDataError, pd.errors.ParserError):

        return pd.DataFrame()

    except Exception:

        return pd.DataFrame()


# ==========================================
# LIVE DASHBOARD
# ==========================================

@st.fragment(run_every="2s")
def render_live_dashboard():

    telemetry = load_csv(TELEMETRY_FILE)

    faults = load_csv(FAULT_FILE)

    st.divider()

    st.subheader("LIVE HARDWARE MONITORING")

    st.caption(
        "Automatic refresh every 2 seconds. "
        "Keep the ESP32-to-C Python bridge running separately."
    )

    if telemetry.empty:

        st.warning("No telemetry data available.")

        return

    required_columns = [
        "timestamp",
        "temperature",
        "voltage",
        "current",
        "controller_state",
        "active_controller",
        "watchdog_status",
        "communication_status"
    ]

    missing = [
        column
        for column in required_columns
        if column not in telemetry.columns
    ]

    if missing:

        st.error(f"Missing telemetry columns: {missing}")

        return

    telemetry["temperature"] = pd.to_numeric(
        telemetry["temperature"],
        errors="coerce"
    )

    telemetry["timestamp"] = pd.to_numeric(
        telemetry["timestamp"],
        errors="coerce"
    )

    telemetry = telemetry.dropna(
        subset=["timestamp", "temperature"]
    )

    if telemetry.empty:

        st.warning("Waiting for valid telemetry records.")

        return

    latest = telemetry.iloc[-1]

    # ======================================
    # SYSTEM OVERVIEW
    # ======================================

    st.subheader("SYSTEM OVERVIEW")

    col1, col2, col3, col4 = st.columns(4)

    col1.metric(
        "ESP32 Sensor Value",
        f"{latest['temperature']:.2f}%"
    )

    col2.metric(
        "Controller State",
        str(latest["controller_state"])
    )

    col3.metric(
        "Active Controller",
        str(latest["active_controller"])
    )

    col4.metric(
        "Watchdog Status",
        str(latest["watchdog_status"])
    )

    # ======================================
    # COMPONENT HEALTH
    # ======================================

    st.subheader("COMPONENT HEALTH")

    status1, status2, status3 = st.columns(3)

    with status1:

        st.write("Controller Status")

        state = str(latest["controller_state"])

        if state == "NORMAL":

            st.success(state)

        elif state == "DEGRADED":

            st.warning(state)

        else:

            st.error(state)

    with status2:

        st.write("Watchdog Status")

        watchdog = str(latest["watchdog_status"])

        if watchdog == "HEALTHY":

            st.success(watchdog)

        else:

            st.error(watchdog)

    with status3:

        st.write("Communication Status")

        communication = str(latest["communication_status"])

        if communication == "OK":

            st.success("CONNECTED")

        else:

            st.error(communication)

    # ======================================
    # SENSOR MONITORING
    # ======================================

    st.divider()

    st.subheader("ESP32 SENSOR MONITORING")

    fig_sensor = px.line(
        telemetry,
        x="timestamp",
        y="temperature",
        markers=True,
        title="Live Sensor Value (%)"
    )

    fig_sensor.add_hline(
        y=20,
        line_dash="dash",
        annotation_text="Lower Operating Limit: 20%"
    )

    fig_sensor.add_hline(
        y=80,
        line_dash="dash",
        annotation_text="Upper Operating Limit: 80%"
    )

    fig_sensor.update_layout(
        xaxis_title="Telemetry Record",
        yaxis_title="Sensor Value (%)",
        yaxis=dict(range=[0, 100])
    )

    st.plotly_chart(
        fig_sensor,
        use_container_width=True
    )

    # ======================================
    # TELEMETRY HISTORY
    # ======================================

    st.divider()

    st.subheader("TELEMETRY HISTORY")

    display_telemetry = telemetry.rename(
        columns={
            "temperature": "sensor_value_percent"
        }
    )

    st.dataframe(
        display_telemetry.tail(100),
        use_container_width=True,
        hide_index=True
    )

    # ======================================
    # FAULT HISTORY
    # ======================================

    st.divider()

    st.subheader("FAULT EVENT HISTORY")

    if faults.empty:

        st.success("No fault events recorded.")

    else:

        st.dataframe(
            faults.tail(100),
            use_container_width=True,
            hide_index=True
        )

        if "severity" in faults.columns:

            st.subheader("FAULT SEVERITY DISTRIBUTION")

            severity_counts = (
                faults["severity"]
                .value_counts()
                .reset_index()
            )

            severity_counts.columns = [
                "Severity",
                "Count"
            ]

            fig_faults = px.bar(
                severity_counts,
                x="Severity",
                y="Count",
                color="Severity",
                title="Fault Events by Severity"
            )

            st.plotly_chart(
                fig_faults,
                use_container_width=True
            )

    # ======================================
    # FOOTER
    # ======================================

    st.divider()

    st.caption(
        f"Latest telemetry record: {latest['timestamp']} | "
        f"Displayed records: {len(telemetry)}"
    )

    st.caption(
        "Advanced Fault-Tolerant Controller | "
        "C + ESP32 + Python Integration"
    )


render_live_dashboard()

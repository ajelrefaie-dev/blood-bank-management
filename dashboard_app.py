import streamlit as st, json
from pathlib import Path
DATA=Path(__file__).with_name("dashboard_data.json")
TYPES=["A+","A-","B+","B-","AB+","AB-","O+","O-"]
def load():
    if DATA.exists():
        try: return json.loads(DATA.read_text())
        except (OSError,json.JSONDecodeError): pass
    return {"stock":{t:0 for t in TYPES},"requests":[]}
def save(): DATA.write_text(json.dumps(st.session_state.bank,indent=2),encoding="utf-8")
st.set_page_config(page_title="Blood Bank Operations",page_icon="🩸",layout="wide")
from ui_theme import apply_theme
apply_theme()
if "bank" not in st.session_state: st.session_state.bank=load()
bank=st.session_state.bank
st.title("Blood Bank Operations")
st.caption("Local demonstration dashboard for inventory visibility and request tracking.")
total=sum(bank["stock"].values()); low=sum(v<5 for v in bank["stock"].values()); approved=len(bank["requests"])
a,b,c=st.columns(3); a.metric("Available units",total); b.metric("Blood groups to review",low); c.metric("Recorded requests",approved)
left,right=st.columns(2)
with left:
    st.subheader("Inventory")
    for t in TYPES:
        col1,col2=st.columns([3,1]); col1.write(t); col2.metric("Units",bank["stock"].get(t,0))
    with st.expander("Update inventory"):
        with st.form("stock"):
            typ=st.selectbox("Blood group",TYPES); units=st.number_input("Units to add",1,100,1)
            if st.form_submit_button("Add stock",type="primary"):
                bank["stock"][typ]=bank["stock"].get(typ,0)+units; save(); st.rerun()
with right:
    st.subheader("Record a request")
    with st.form("request"):
        patient=st.text_input("Patient reference",placeholder="Use a non-identifying reference")
        typ2=st.selectbox("Required blood group",TYPES,key="req_type")
        units2=st.number_input("Units required",1,20,1)
        if st.form_submit_button("Check and record request"):
            if not patient.strip(): st.error("Enter a non-identifying patient reference.")
            elif bank["stock"].get(typ2,0)<units2: st.error("Insufficient stock. Request was not approved.")
            else:
                bank["stock"][typ2]-=units2; bank["requests"].append({"reference":patient.strip(),"blood_type":typ2,"units":units2,"status":"Approved"}); save(); st.success("Request recorded."); st.rerun()
st.subheader("Request history")
if bank["requests"]: st.dataframe(bank["requests"],use_container_width=True,hide_index=True)
else: st.info("No requests recorded in this local demo.")
st.warning("Demonstration only. Not connected to a hospital, donor registry or live blood inventory. Do not enter real patient or donor information. Real blood allocation requires qualified clinical and blood-bank staff.")

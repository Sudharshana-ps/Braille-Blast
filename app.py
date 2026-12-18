

import streamlit as st
from compressor import compress_message
from bluetooth import send_bluetooth

# Page configuration
st.set_page_config(
    page_title="Braille Blast",
    page_icon="⠿",
    layout="centered"
)


# Initialize session state
if "compressed_message" not in st.session_state:
    st.session_state.compressed_message = ""

if "original_message" not in st.session_state:
    st.session_state.original_message = ""


# Title
st.title("⠿ Braille Blast")
st.header("AI-Powered Tactile Notification Compression")

st.write(
    "Enter a long notification below. "
    "The system extracts only the important information."
)


# Input
message = st.text_area(
    "Enter your notification:",
    placeholder="Paste a long message here...",
    height=200
)


# PROCESS BUTTON
if st.button("Process Message", use_container_width=True):

    if message.strip():

        try:
            with st.spinner("Compressing message..."):

                compressed_message = compress_message(message)

            # Save results
            st.session_state.compressed_message = compressed_message
            st.session_state.original_message = message

        except Exception as e:
            st.error(f"Error: {e}")

    else:
        st.warning("Please enter a message first.")


# DISPLAY RESULT
if st.session_state.compressed_message:

    compressed_message = st.session_state.compressed_message
    original_message = st.session_state.original_message

    st.success("Message processed successfully!")

    st.subheader("Compressed Message")
    st.info(compressed_message)


    # Statistics
    original_length = len(original_message)
    compressed_length = len(compressed_message)

    compression_percent = (
        (1 - compressed_length / original_length) * 100
    )

    col1, col2, col3 = st.columns(3)

    col1.metric("Original", f"{original_length} chars")
    col2.metric("Compressed", f"{compressed_length} chars")
    col3.metric("Reduction", f"{compression_percent:.1f}%")


    # SEND BUTTON
    if st.button("📡 Send to Braille Device", use_container_width=True):

        try:
            with st.spinner("Sending via Bluetooth..."):

                success = send_bluetooth(compressed_message)

            if success:
                st.success("Message sent to Braille Blast device!")

            else:
                st.error("Bluetooth transmission failed.")

        except Exception as e:
            st.error(f"Bluetooth Error: {e}")
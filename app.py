import streamlit as st
import re
from PyPDF2 import PdfReader

st.set_page_config(page_title="Plagiarism Checker Pro", layout="wide")

st.title("Plagiarism Detection System")
st.caption("Hybrid Detection: Exact Match (KMP) + Smart Token Similarity")

# ---------- TEXT EXTRACTION ----------
def extract_text(file):
    if file.name.endswith(".txt"):
        return file.read().decode("utf-8", errors="ignore")

    elif file.name.endswith(".pdf"):
        reader = PdfReader(file)
        text = ""
        for page in reader.pages:
            text += page.extract_text() or ""
        return text

    return ""

# ---------- NORMALIZE TEXT ----------
def normalize_text(text):
    text = text.lower()
    text = re.sub(r'\s+', ' ', text)
    text = re.sub(r'[^a-z0-9\s]', '', text)
    return text.strip()

# ---------- TOKENIZE ----------
def tokenize(text):
    text = normalize_text(text)
    words = text.split()

    stopwords = {
        "the","and","is","are","in","on","of","to","for","a","an",
        "public","class","static","void","main","string","args",
        "scanner","system","out","println","int","boolean","new"
    }

    clean_words = []

    for w in words:
        if len(w) <= 2:
            continue
        if w in stopwords:
            continue
        if len(set(w)) <= 2:
            continue
        clean_words.append(w)

    return clean_words

# ---------- SENTENCE SPLIT ----------
def split_sentences(text):
    return re.split(r'(?<=[.!?]) +', text)

# ---------- KMP ----------
def compute_lps(pattern):
    lps = [0] * len(pattern)
    length = 0
    i = 1

    while i < len(pattern):
        if pattern[i] == pattern[length]:
            length += 1
            lps[i] = length
            i += 1
        else:
            if length != 0:
                length = lps[length - 1]
            else:
                lps[i] = 0
                i += 1
    return lps

def kmp_search(text, pattern):
    if not pattern:
        return False

    lps = compute_lps(pattern)
    i = j = 0

    while i < len(text):
        if text[i] == pattern[j]:
            i += 1
            j += 1

        if j == len(pattern):
            return True
        elif i < len(text) and text[i] != pattern[j]:
            if j != 0:
                j = lps[j - 1]
            else:
                i += 1

    return False

# ---------- COMPARISON ----------
def compare(source_tokens, suspect_tokens, source_text, suspect_text):

    # -------- TOKEN MATCH --------
    source_set = set(source_tokens)
    suspect_set = set(suspect_tokens)

    matched_words = source_set & suspect_set

    token_total = len(source_set)
    token_matched = len(matched_words)
    token_percent = (token_matched / token_total) * 100 if token_total else 0

    # -------- IMPROVED EXACT MATCH --------
    source_sentences = split_sentences(source_text)

    suspect_clean = normalize_text(suspect_text)

    exact_matches = 0
    valid_sentences = 0

    for sentence in source_sentences:
        clean_sentence = normalize_text(sentence)

        if len(clean_sentence) < 20:
            continue

        valid_sentences += 1

        # -------- SLIDING WINDOW MATCH --------
        words = clean_sentence.split()

        found = False

        # check chunks of sentence instead of full sentence
        for i in range(len(words)):
            chunk = " ".join(words[i:i+6])  # 6-word chunk

            if len(chunk) < 20:
                continue

            if chunk in suspect_clean:
                found = True
                break

        if found:
            exact_matches += 1

    exact_percent = (exact_matches / valid_sentences) * 100 if valid_sentences else 0

    # -------- FINAL SCORE --------
    final_percent = max(token_percent, exact_percent)

    return token_total, token_matched, matched_words, final_percent, token_percent, exact_percent
# ---------- LABEL ----------
def get_label(percent):
    if percent >= 70:
        return "HIGH PLAGIARISM", "error"
    elif percent >= 30:
        return "MODERATE", "warning"
    else:
        return "LOW / NO PLAGIARISM", "success"

# ---------- HIGHLIGHT ----------
def highlight_text(text, matched_words):
    words = re.findall(r'\w+|\W+', text)

    highlighted = ""
    for w in words:
        if w.strip().lower() in matched_words:
            highlighted += f"<span style='background-color: yellow'>{w}</span>"
        else:
            highlighted += w

    return highlighted

# ---------- UI ----------
main_file = st.file_uploader("📘 Upload SOURCE file", type=["txt", "pdf"])
compare_files = st.file_uploader(
    "📂 Upload SUSPECT files",
    type=["txt", "pdf"],
    accept_multiple_files=True
)

# ---------- PROCESS ----------
if st.button("🔍 Analyze"):

    if not main_file or not compare_files:
        st.warning("Upload files first")
        st.stop()

    source_text = extract_text(main_file)
    source_tokens = tokenize(source_text)

    st.subheader("📘 Source Tokens Preview")
    st.write(", ".join(source_tokens[:40]))

    st.divider()
    st.subheader("📊 Results")

    for file in compare_files:

        suspect_text = extract_text(file)
        suspect_tokens = tokenize(suspect_text)

        total, matched_count, matched_words, percent, token_p, exact_p = compare(
            source_tokens, suspect_tokens, source_text, suspect_text
        )

        label, color = get_label(percent)

        st.markdown(f"## 🔍 {file.name}")

        col1, col2, col3 = st.columns(3)
        col1.metric("Token Matches", matched_count)
        col2.metric("Token %", f"{token_p:.2f}%")
        col3.metric("Exact Match %", f"{exact_p:.2f}%")

        st.metric("Final Similarity", f"{percent:.2f}%")

        st.progress(percent / 100)

        if color == "error":
            st.error(f"🚨 {label}")
        elif color == "warning":
            st.warning(f"⚠️ {label}")
        else:
            st.success(f"✅ {label}")

        if matched_words:
            st.markdown("**Top Matched Words:**")
            st.write(", ".join(sorted(list(matched_words))[:15]))

        st.divider()

        st.subheader("🔍 Side-by-Side Comparison")

        col1, col2 = st.columns(2)

        with col1:
            st.markdown("### 📘 Source")
            st.markdown(highlight_text(source_text[:1500], matched_words), unsafe_allow_html=True)

        with col2:
            st.markdown("### 📄 Suspect")
            st.markdown(highlight_text(suspect_text[:1500], matched_words), unsafe_allow_html=True)

        st.divider()
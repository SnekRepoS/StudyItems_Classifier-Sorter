from sentence_transformers import SentenceTransformer
Transformer = SentenceTransformer("Sranformer")

def encodedText(texts):
    return Transformer.encode(list(texts))
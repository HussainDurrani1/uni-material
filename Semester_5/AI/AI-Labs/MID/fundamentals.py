def remove_duplicates(numbers):
    # return list(dict.fromkeys(numbers))
    return list(set(numbers))

print(remove_duplicates([1, 2, 2, 3, 5, 1, 3, 4, 4, 5, 1]))



def word_frequency(text):
    freq = {}
    for word in text.split():
        freq[word] = freq.get(word, 0) + 1
    return freq

print(word_frequency("AI is easy AI is useful"))




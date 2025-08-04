document.addEventListener("DOMContentLoaded", () => {
    const playBtn = document.getElementById("play-btn"),
        exitBtn = document.getElementById("exit-btn"),
        page1 = document.getElementById("page-1"),
        page2 = document.getElementById("page-2"),
        board = document.getElementById("game-board"),
        matched = document.getElementById("matched-cards");

    // full 15 pairs → 30 cards
    const phrases = [
        { id: 1, text: "Not all those who wander" }, { id: 1, text: "are lost" },
        { id: 2, text: "I solemnly swear" }, { id: 2, text: "I am up to no good" },
        { id: 3, text: "To be" }, { id: 3, text: "or not to be" },
        { id: 4, text: "Winter is coming" }, { id: 4, text: "brace yourself" },
        { id: 5, text: "May the Force" }, { id: 5, text: "be with you" },
        { id: 6, text: "Elementary" }, { id: 6, text: "my dear Watson" },
        { id: 7, text: "A rose by any other name" }, { id: 7, text: "would smell as sweet" },
        { id: 8, text: "It was the best of times" }, { id: 8, text: "it was the worst of times" },
        { id: 9, text: "All men must die" }, { id: 9, text: "Valar Morghulis" },
        { id: 10, text: "Call me" }, { id: 10, text: "Ishmael" },
        { id: 11, text: "I think" }, { id: 11, text: "therefore I am" },
        { id: 12, text: "In the beginning" }, { id: 12, text: "God created the heavens" },
        { id: 13, text: "Houston" }, { id: 13, text: "we have a problem" },
        { id: 14, text: "The pen is mightier" }, { id: 14, text: "than the sword" },
        { id: 15, text: "Fear is the mind-killer" }, { id: 15, text: "from Dune" }
    ];

    const colors = [
        { bg: "var(--tea-green)", txt: "var(--tea-green-text)" },
        { bg: "var(--ebony)", txt: "var(--ebony-text)" },
        { bg: "var(--chestnut)", txt: "var(--chestnut-text)" },
        { bg: "var(--aztec-gold)", txt: "var(--aztec-gold-text)" },
        { bg: "var(--khaki)", txt: "var(--khaki-text)" }
    ];

    let first = null, lock = false, matchedCount = 0;

    function shuffle(a) { return a.sort(() => Math.random() - 0.5); }

    function buildBoard() {
        board.innerHTML = "";
        matched.innerHTML = "";
        first = null; lock = false; matchedCount = 0;

        shuffle(phrases).slice(0, 30).forEach((p, i) => {
            const card = document.createElement("div");
            card.className = "card";
            card.dataset.id = p.id;

            const inner = document.createElement("div");
            inner.className = "card-inner";

            const front = document.createElement("div");
            front.className = "card-front";
            const col = colors[Math.floor(Math.random() * colors.length)];
            front.style.background = col.bg;
            front.style.color = col.txt;
            front.textContent = i + 1;

            const back = document.createElement("div");
            back.className = "card-back";
            back.textContent = p.text;

            inner.append(front, back);
            card.append(inner);
            board.append(card);

            card.addEventListener("click", () => flip(card));
        });
    }

    function flip(card) {
        if (lock || card.classList.contains("flipped")) return;
        card.classList.add("flipped");
        if (!first) {
            first = card;
        } else {
            lock = true;
            setTimeout(() => check(card), ); // 10s reveal
        }
    }

    function check(second) {
        if (first.dataset.id === second.dataset.id) {
            [first, second].forEach(c => {
                const m = document.createElement("div");
                m.className = "matched-card";
                m.textContent = c.querySelector(".card-front").textContent;
                matched.append(m);
                c.remove();
            });
            matchedCount++;
        } else {
            first.classList.remove("flipped");
            second.classList.remove("flipped");
        }
        first = null;
        lock = false;
    }

    playBtn.onclick = () => {
        // Fade out page 1
        page1.classList.add("fade-out");

        setTimeout(() => {
            page1.classList.add("hidden");
            page1.classList.remove("fade-out");

            // Show page 2 with fade-in
            page2.classList.add("fade-in");
            page2.classList.remove("hidden");

            // Smooth scroll to page 2
            page2.scrollIntoView({ behavior: "smooth" });

            // Build board
            buildBoard();

            // Remove fade-in after animation
            setTimeout(() => page2.classList.remove("fade-in"), 3000);
        }, 800);
    };

    exitBtn.onclick = () => {
        // Fade out page 2
        page2.classList.add("fade-out");

        setTimeout(() => {
            page2.classList.add("hidden");
            page2.classList.remove("fade-out");

            // Show page 1 with fade-in
            page1.classList.add("fade-in");
            page1.classList.remove("hidden");

            // Smooth scroll back to page 1
            page1.scrollIntoView({ behavior: "smooth" });

            setTimeout(() => page1.classList.remove("fade-in"), 3000);
        }, 800);
    };
});
